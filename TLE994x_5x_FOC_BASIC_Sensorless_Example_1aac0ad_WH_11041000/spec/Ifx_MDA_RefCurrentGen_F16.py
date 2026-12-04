"""Ifx_MDA_RefCurrentGen_F16 module."""

from __future__ import annotations

from enum import IntEnum
from functools import cache
from typing import TYPE_CHECKING

import numpy as np
from component_config import LOG
from component_config.cxml import PDO, PDOField, cxml_dataclass
from component_config_util.qformat import FRACT16Q_MAX, Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field, model_validator

if TYPE_CHECKING:
    from numpy.typing import NDArray

RAISE_WARNING = True


class TableSizeBits(IntEnum):
    """Table size bits enum."""

    ThreeBits = 3
    FourBits = 4


class CalcMode(IntEnum):
    """Calculation mode enum."""

    ZeroDCurrent = 0
    MTPA = 1
    FieldWeakening = 2
    FieldWeakeningWithFeedbackPI = 3


class TurnOffBehavior(IntEnum):
    """Turn-off behavior enum."""

    Safe = 0
    PotentialOvervoltage = 1


def _current_tables(
    ld: float,
    lq: float,
    psi_pm: float,
    pole_pairs: int,
    torque_limit_values: list[float],
    flux_values: list[float],
) -> tuple[list[float], list[float]]:
    number_of_lut_elements = len(flux_values)
    current_values = []
    for flux_index in range(number_of_lut_elements):
        torque_values = np.linspace(0, torque_limit_values[flux_index], num=number_of_lut_elements)
        for torque_value in torque_values:
            currents_fw = _solve_fw_polynomial(
                ld, lq, psi_pm, pole_pairs, torque_value, flux_values[flux_index]
            )
            currents_mtpa = _solve_mtpa_polynomial(ld, lq, psi_pm, pole_pairs, torque_value)
            # The reference currents for field weakening are the currents at the
            # intersection of the torque hyperbola and the flux linkage ellipse.
            # For some combinations of torque and flux linkage, these currents are
            # located to the right of the MTPA. Since they are less efficient than the
            # MTPA currents, the MTPA currents are used instead.
            if currents_fw[0] < currents_mtpa[0]:
                current_values.append(currents_fw)
            else:
                current_values.append(currents_mtpa)
    d, q = zip(*current_values)
    return d, q


@cache
def _solve_mtpa_polynomial(
    ld: float, lq: float, psi_pm: float, pole_pairs: int, torque: float
) -> tuple[float, float]:
    if ld == lq:
        # Non-salient PMSM
        d_current = 0
    else:
        # Salient PMSM
        norm_torque = torque * (lq - ld) / ((3 / 2) * pole_pairs * psi_pm**2)
        polynomial_roots = np.roots([1, -3, 3, -1, -(norm_torque**2)])

        for root in polynomial_roots:
            if root <= 0 and (not np.iscomplex(root)):
                norm_d_current = root.real
                break
            else:
                norm_d_current = 0

        d_current = norm_d_current * psi_pm / (lq - ld)

    q_current = torque / ((3 / 2) * pole_pairs * (psi_pm + (ld - lq) * d_current))

    return (d_current, q_current)


@cache
def _solve_fw_polynomial(
    ld: float, lq: float, psi_pm: float, pole_pairs: int, torque: float, flux: float
) -> tuple[float, float]:
    if ld == lq:
        # Non-salient PMSM
        d_current = -psi_pm / lq + np.sqrt(
            np.max([flux**2 / lq**2 - (torque / ((3 / 2) * pole_pairs * psi_pm)) ** 2, 0])
        )
    else:
        # Salient PMSM
        polynomial_coefficients = [
            1,
            (4 * ld - 2 * lq) * psi_pm / (ld * (ld - lq)),
            ((6 * ld**2 - 6 * ld * lq + lq**2) * psi_pm**2 - (ld - lq) ** 2 * flux**2)
            / (ld**2 * (ld - lq) ** 2),
            ((4 * ld - 2 * lq) * psi_pm**3 - 2 * (ld - lq) * psi_pm * flux**2)
            / (ld**2 * (ld - lq) ** 2),
            (4 * lq**2 * torque**2 + 9 * pole_pairs**2 * psi_pm**2 * (psi_pm**2 - flux**2))
            / (9 * pole_pairs**2 * ld**2 * (ld - lq) ** 2),
        ]
        polynomial_roots = np.roots(polynomial_coefficients)
        d_current = polynomial_roots[3]

    q_current = torque / ((3 / 2) * pole_pairs * (psi_pm + (ld - lq) * d_current))

    return (d_current, q_current)


@cxml_dataclass
class Ifx_MDA_RefCurrentGen_F16:
    """Reference current generation configuration."""

    @model_validator(mode="after")
    def _validate_inductances(self) -> Ifx_MDA_RefCurrentGen_F16:
        if self.quadrature_phase_ind < self.direct_phase_ind:
            msg = f"""Quadrature phase inductance must be greater than or equal to direct phase inductance.
                Quadrature phase inductance: {self.quadrature_phase_ind}, Direct phase inductance: {self.direct_phase_ind}.
                Quadrature phase inductance will be set to direct phase inductance."""

            if RAISE_WARNING:
                raise ValueError(msg)

            LOG.warning(msg)
            self.quadrature_phase_ind = self.direct_phase_ind

        return self

    # Size of torque and current lookup tables
    lut_size: TableSizeBits = Field(
        alias="lutSize",
    )

    @computed_field(alias="lutSize_DU")  # type: ignore[misc]
    @property
    def lut_size_DU(self) -> TableSizeBits:
        return self.lut_size

    # Sampling time of the component (used for flux linkage filter)
    sampling_time: float = Field(
        alias="samplingTime",
        ge=0.0,
        le=32767.0,
    )  # in us

    @computed_field(alias="samplingTime_DU")  # type: ignore[misc]
    @property
    def sampling_time_DU(self) -> int:
        return int(self.sampling_time)

    # Calculation mode used for reference current generation
    calc_mode: CalcMode = Field(
        alias="calcMode",
    )

    @computed_field(alias="calcMode_DU")  # type: ignore[misc]
    @property
    def calc_mode_DU(self) -> CalcMode:
        return self.calc_mode

    # Phase resistance
    phase_res: float = Field(
        alias="phaseRes",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_resistance"],
    )  # in Ohm

    @computed_field(alias="phaseRes_DU")  # type: ignore[misc]
    @property
    def phase_res_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.phase_res / self.base_resistance).stored_integer

    # Motor D-Axis Inductance / Direct phase inductance
    direct_phase_ind: float = Field(
        alias="directPhaseInd",
        ge=0.0,
        le_dyn=lambda p: p["quadrature_phase_ind"],
    )  # in mH

    @computed_field(alias="directPhaseInd_DU")  # type: ignore[misc]
    @property
    def direct_phase_ind_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.direct_phase_ind / self.base_inductance).stored_integer

    # Motor Q-Axis inductance / Quadrature phase inductance
    quadrature_phase_ind: float = Field(
        alias="quadraturePhaseInd",
        ge_dyn=lambda p: p["direct_phase_ind"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_inductance"],
    )  # in mH

    @computed_field(alias="quadraturePhaseInd_DU")  # type: ignore[misc]
    @property
    def quadrature_phase_ind_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.quadrature_phase_ind / self.base_inductance).stored_integer

    # Motor permanent magnet flux
    permanent_magnet_flux: float = Field(
        alias="permanentMagnetFlux",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_flux"],
    )  # in mWb

    @computed_field(alias="permanentMagnetFlux_DU")  # type: ignore[misc]
    @property
    def permanent_magnet_flux_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.permanent_magnet_flux / self.base_flux).stored_integer

    # Minimum flux linkage for MTPA
    @computed_field(alias="minFluxMtpa")  # type: ignore[misc]
    @property
    def min_flux_mtpa(self) -> float:
        return self.calc_min_flux(0)

    @computed_field(alias="minFluxMtpa_DU")  # type: ignore[misc]
    @property
    def min_flux_mtpa_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.min_flux_mtpa / self.base_flux).stored_integer

    # Minimum flux linkage for field weakening
    @computed_field(alias="minFluxFieldWeakening")  # type: ignore[misc]
    @property
    def min_flux_fw(self) -> float:
        return self.calc_min_flux(self._max_current)

    @computed_field(alias="minFluxFieldWeakening_DU")  # type: ignore[misc]
    @property
    def min_flux_fw_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.min_flux_fw / self.base_flux).stored_integer

    def calc_min_flux(self, current_amplitude: float):
        # Calculate flux linkage directly (i_max = -i_d)
        # Note: The minimum flux linkage is 0 if a MTPV exists
        return np.max([(self._psi_pm - (self._ld * current_amplitude)) * 1e3, 0])

    @computed_field(alias="maxFluxTable_DU")  # type: ignore[misc]
    @property
    def max_flux_table_DU(self) -> list[int]:
        return [
            Q15(Q15_MAX_FLOAT * self.calc_max_flux(current_value) / self.base_flux).stored_integer
            for current_value in self._current_amplitude_values_fw
        ]

    def calc_max_flux(self, current_amplitude: float):
        if self._ld == self._lq:
            # Calculate flux linkage directly (i_max = i_q)
            max_flux = np.sqrt(self._psi_pm**2 + (self._lq * current_amplitude) ** 2) * 1e3
        else:
            # Calculate intersection between MTPA hyperbola and current limitation circle
            #   i_max^2 = i_d^2 + i_q^2 (current limitation circle)
            #   i_q^2 = i_d^2 + Psi_PM / (L_d - L_q) * i_d (solution to MTPA optimization problem)
            #   --> 0 = i_d^2 + Psi_PM / (2 * (L_d - L_q)) * i_d - 1/2 * i_max^2
            #   --> Solve quadratic equation to obtain the d current

            p = self._psi_pm / (2 * (self._ld - self._lq))
            q = -1 / 2 * current_amplitude**2

            d_current = -p / 2 - np.sqrt((p / 2) ** 2 - q)

            # Determine q current through current limitation circle
            q_current = np.sqrt(current_amplitude**2 - d_current**2)

            # Calculate resulting flux linkage
            max_flux = (
                np.sqrt((self._ld * d_current + self._psi_pm) ** 2 + (self._lq * q_current) ** 2)
                * 1e3
            )

        if max_flux > self.base_flux:
            # TODO: this should be fixed in the future (maybe adapt the base_flux calculation)
            LOG.warning(
                "Max flux is out of range for Q15 normalization and will be limited to base_flux."
            )
        return min(max_flux, self.base_flux)

    # Maximum current amplitude
    max_current_amplitude: float = Field(
        alias="maxCurrentAmplitude",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="maxCurrentAmplitude_DU")  # type: ignore[misc]
    @property
    def max_current_amplitude_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.max_current_amplitude / self.base_current).stored_integer

    # Time constant of the flux linkage filter
    flux_filter_time_constant: float = Field(
        alias="fluxFilterTimeConstant",
        ge=0.0,
        le=32767.0,
    )  # in us

    @computed_field(alias="fluxFilterTimeConstant_DU")  # type: ignore[misc]
    @property
    def flux_filter_time_constant_DU(self) -> int:
        return int(self.flux_filter_time_constant)

    # feedback pi proportional gain
    feedback_pi_prop_gain: float = Field(
        alias="feedbackPiPropGain",
        ge=0.0,
        le_dyn=lambda p: FRACT16Q_MAX * p["base_current"] / p["base_voltage"],
    )  # in s

    @computed_field(alias="feedbackPiPropGain_TU")  # type: ignore[misc]
    @property
    def feedback_pi_prop_gain_TU(self) -> float:
        return (self.feedback_pi_prop_gain * self.base_voltage) / self.base_current

    # feedback pi integral gain
    feedback_pi_integ_gain: float = Field(
        alias="feedbackPiIntegGain",
        ge=0.0,
        le_dyn=lambda p: FRACT16Q_MAX * p["sampling_time"] * p["base_current"] / p["base_voltage"],
    )  # in 1

    @computed_field(alias="feedbackPiIntegGain_TU")  # type: ignore[misc]
    @property
    def feedback_pi_integ_gain_TU(self) -> float:
        return (self.feedback_pi_integ_gain * self.base_voltage) / (
            self.sampling_time * self.base_current
        )

    # Determine the maximum current amplitude to design the lookup tables for
    @property
    def _max_current(self) -> float:
        max_current_amplitude_at_base_flux = self._calc_max_current_amplitude_at_flux_mtpa(
            self.base_flux * 1e-3
        )
        max_current_amplitude_at_base_torque = self._calc_max_current_amplitude_at_torque(
            self.base_mech_torque
        )
        return np.min(
            [
                max_current_amplitude_at_base_flux,
                max_current_amplitude_at_base_torque,
                self.base_current,
            ]
        )

    def _calc_max_current_amplitude_at_flux_mtpa(self, flux: float) -> float:
        if self._ld == self._lq:
            # For non-salient PMSM, id is always equal to zero along the MTPA. Thus, the
            # flux linkage equation can be easily solved for iq:
            #
            #     Psi^2 = (Lq * iq)^2 + PsiPM^2
            # <-> iq = (Psi^2 - PsiPM^2) / Lq

            max_current_amplitude = np.sqrt(flux**2 - self._psi_pm**2) / self._lq
        else:
            # For salient PMSM, follow these steps:
            #
            # 1. Express iq as a function of id according to MTPA
            # --> iq^2 = id^2 + PsiPM / (Ld - Lq) * id
            #
            # 2. Substitute iq^2 in flux linkage equation and solve for id
            # --> 0 = id^2 + PsiPM * (Lq^2 / (Ld - Lq) + 2 * Ld) / (Ld^2 + Lq^2) * id
            #              + (PsiPM^2 - Psi^2) / (Ld^2 + Lq^2)
            #
            # 3. Calculate iq from id using the equation from step 1
            #
            # 4. Insert id and iq into the equation for the maximum current amplitude:
            # --> imax^2 = id^2 + iq^2

            # Step 1 and 2
            p = (
                self._psi_pm
                * (self._lq**2 / (self._ld - self._lq) + 2 * self._ld)
                / (self._ld**2 + self._lq**2)
            )
            q = (self._psi_pm**2 - flux**2) / (self._ld**2 + self._lq**2)
            d_current = -p / 2 - np.sqrt((p**2) / 4 - q)

            # Step 3
            q_current = np.sqrt(d_current**2 + self._psi_pm / (self._ld - self._lq) * d_current)

            # Step 4
            max_current_amplitude = np.sqrt(d_current**2 + q_current**2)
        return max_current_amplitude

    def _calc_max_current_amplitude_at_torque(self, torque: float) -> float:
        # Calculate maximum current amplitude for a torque along the MTPA
        currents = self._solve_mtpa_polynomial(torque)
        return np.sqrt(currents[0] ** 2 + currents[1] ** 2)

    # Maximum flux linkage for MTPA and field weakening (intersection of MTPA and current limit circle)
    @property
    def _max_flux(self) -> float:
        return self.calc_max_flux(self._max_current)

    @property
    def _flux_values_mtpa(self) -> NDArray[np.float64]:
        return np.linspace(
            self.min_flux_mtpa * 1e-3,
            self._max_flux * 1e-3,
            num=2**self.lut_size + 1,
        )

    @property
    def _flux_values_fw(self) -> NDArray[np.float64]:
        return np.linspace(
            self.min_flux_fw * 1e-3,
            self._max_flux * 1e-3,
            num=2**self.lut_size + 1,
        )

    @property
    def _psi_pm(self) -> float:
        return self.permanent_magnet_flux * 1e-3

    @property
    def _ld(self) -> float:
        return self.direct_phase_ind * 1e-3

    @property
    def _lq(self) -> float:
        return self.quadrature_phase_ind * 1e-3

    @computed_field(alias="torqueTableMtpa_DU")  # type: ignore[misc]
    @property
    def torque_table_mtpa_DU(self) -> list[int]:
        return [
            Q15(
                Q15_MAX_FLOAT * self._calc_max_torque_at_flux_mtpa(flux) / self.base_mech_torque
            ).stored_integer
            for flux in self._flux_values_mtpa
        ]

    @property
    def _torque_values(self) -> NDArray[np.float64]:
        # TODO: Change output Type
        return [
            self._calc_max_torque_at_flux_fw(flux, self._max_current)
            for flux in self._flux_values_fw
        ]

    @property
    def _current_amplitude_values_fw(self) -> NDArray[np.float64]:
        return np.linspace(
            0,
            self._max_current,
            num=2**self.lut_size + 1,
        )

    @property
    def _torque_table_fw(self) -> list[float]:
        torque_limit_values = []
        for current_amplitude in self._current_amplitude_values_fw:
            flux_values = np.linspace(
                self.calc_min_flux(current_amplitude) * 1e-3,
                self.calc_max_flux(current_amplitude) * 1e-3,
                num=2**self.lut_size + 1,
            )
            for flux_value in flux_values:
                torque_limit = self._calc_max_torque_at_flux_fw(flux_value, current_amplitude)
                torque_limit_values.append(torque_limit)

        return torque_limit_values

    @computed_field(alias="torqueTableFieldWeakening_DU")  # type: ignore[misc]
    @property
    def torque_table_fw_DU(self) -> list[int]:
        return [
            Q15(Q15_MAX_FLOAT * torque_value / self.base_mech_torque).stored_integer
            for torque_value in self._torque_table_fw
        ]

    def _calc_max_torque_at_flux_mtpa(self, flux: float) -> float:
        if self._ld == self._lq:
            # For non-salient PMSM, id is always equal to zero along the MTPA. To
            # determine the torque, follow these steps:
            #
            # 1. Solve flux linkage equation for iq:
            #     Psi^2 = (Lq * iq)^2 + PsiPM^2
            # <-> iq = (Psi^2 - PsiPM^2) / Lq
            #
            # 2. Insert iq into the torque equation:
            # --> tau = 3 / 2 * p * PsiPM * iq

            torque = (
                (3 / 2)
                * self.pole_pairs
                * self._psi_pm
                * np.sqrt(flux**2 - self._psi_pm**2)
                / self._lq
            )
        else:
            # For salient PMSM, follow these steps:
            #
            # 1. Express iq as a function of id according to MTPA
            # --> iq^2 = id^2 + PsiPM / (Ld - Lq) * id
            #
            # 2. Substitute iq^2 in flux linkage equation and solve for id
            # --> 0 = id^2 + PsiPM * (Lq^2 / (Ld - Lq) + 2 * Ld) / (Ld^2 + Lq^2) * id
            #              + (PsiPM^2 - Psi^2) / (Ld^2 + Lq^2)
            #
            # 3. Calculate iq from id using the equation from step 1
            #
            # 4. Insert id and iq into the torque equation:
            # --> tau = 3 / 2 * p * (PsiPM + (Ld - Lq) * id) * iq

            # Step 1 and 2
            p = (
                self._psi_pm
                * (self._lq**2 / (self._ld - self._lq) + 2 * self._ld)
                / (self._ld**2 + self._lq**2)
            )
            q = (self._psi_pm**2 - flux**2) / (self._ld**2 + self._lq**2)
            d_current = -p / 2 - np.sqrt((p**2) / 4 - q)

            # Step 3
            q_current = np.sqrt(d_current**2 + self._psi_pm / (self._ld - self._lq) * d_current)

            # Step 4
            torque = (
                3
                / 2
                * self.pole_pairs
                * (self._psi_pm + (self._ld - self._lq) * d_current)
                * q_current
            )
        return torque

    def _calc_max_torque_at_flux_fw(self, flux: float, max_current: float) -> float:
        # Check if a MTPV exists
        if self.permanent_magnet_flux < self.direct_phase_ind * max_current:
            # Decide whether the maximum torque along the current limitation circle
            # or along the MTPV is used. It is checked if the current amplitude
            # resulting from the MTPV at a given flux is less than the maximum current
            if self._calc_current_amplitude_at_flux_mtpv(flux) < max_current:
                torque = self._calc_max_torque_at_flux_mtpv(flux)
            else:
                torque = self._calc_max_torque_at_flux_mtvcl(flux, max_current)
        else:
            torque = self._calc_max_torque_at_flux_mtvcl(flux, max_current)
        return torque

    def _calc_max_torque_at_flux_mtvcl(self, flux: float, max_current: float) -> float:
        # Determine maximum torque along current limitation circle
        if self._ld == self._lq:
            torque = (
                (3 / 2)
                * self.pole_pairs
                * np.sqrt(
                    np.max(
                        [
                            2 * (flux**2 + self._psi_pm**2) * self._lq**2 * max_current**2
                            - (flux**2 - self._psi_pm**2) ** 2
                            - self._lq**4 * max_current**4,
                            0,
                        ]
                    )
                )
                / (2 * self._lq)
            )
        else:
            d_current = (
                -self._ld * self._psi_pm
                + np.sqrt(
                    np.max(
                        [
                            (self._ld**2 - self._lq**2) * flux**2
                            + self._lq**2 * self._psi_pm**2
                            - (self._ld**2 - self._lq**2) * self._lq**2 * max_current**2,
                            0,
                        ]
                    )
                )
            ) / (self._ld**2 - self._lq**2)
            q_current = np.sqrt(np.max([max_current**2 - d_current**2, 0]))
            torque = (
                3
                / 2
                * self.pole_pairs
                * (self._psi_pm + (self._ld - self._lq) * d_current)
                * q_current
            )
        return torque

    def _calc_current_amplitude_at_flux_mtpv(self, flux: float) -> float:
        if self._ld == self._lq:
            d_current = -self._psi_pm / self._lq
            q_current = flux / self._lq
        else:
            temporary_term = (
                self._lq * self._psi_pm
                - np.sqrt(self._lq**2 * self._psi_pm**2 + 8 * (self._ld - self._lq) ** 2 * flux**2)
            ) / (4 * (self._ld - self._lq))
            d_current = -(self._psi_pm + temporary_term) / self._ld
            q_current = np.sqrt(flux**2 - temporary_term**2) / self._lq
        return np.sqrt(d_current**2 + q_current**2)

    def _calc_max_torque_at_flux_mtpv(self, flux: float) -> float:
        # Determine maximum torque along MTPV
        if self._ld == self._lq:
            torque = (3 / 2) * self.pole_pairs * self._psi_pm * flux / self._lq
        else:
            temporary_term = (
                self._lq * self._psi_pm
                - np.sqrt(self._lq**2 * self._psi_pm**2 + 8 * (self._ld - self._lq) ** 2 * flux**2)
            ) / (4 * (self._ld - self._lq))
            d_current = -(self._psi_pm + temporary_term) / self._ld
            q_current = np.sqrt(flux**2 - temporary_term**2) / self._lq
            torque = (
                3
                / 2
                * self.pole_pairs
                * (self._psi_pm + (self._ld - self._lq) * d_current)
                * q_current
            )
        return torque

    @property
    def _current_tables(self) -> tuple[list[float], list[float]]:
        return _current_tables(
            self._ld,
            self._lq,
            self._psi_pm,
            self.pole_pairs,
            self._torque_values,
            self._flux_values_fw,
        )

    def _solve_mtpa_polynomial(self, torque: float) -> tuple[float, float]:
        return _solve_mtpa_polynomial(self._ld, self._lq, self._psi_pm, self.pole_pairs, torque)

    def _solve_fw_polynomial(self, torque: float, flux: float) -> tuple[float, float]:
        return _solve_fw_polynomial(self._ld, self._lq, self._psi_pm, self.pole_pairs, torque, flux)

    @computed_field(alias="dCurrentTable_DU")  # type: ignore[misc]
    @property
    def d_current_table_DU(self) -> list[int]:
        return [
            Q15(
                Q15_MAX_FLOAT * np.max([current_value, -self.base_current]) / self.base_current
            ).stored_integer
            for current_value in self._current_tables[0]
        ]

    @computed_field(alias="qCurrentTable_DU")  # type: ignore[misc]
    @property
    def q_current_table_DU(self) -> list[int]:
        return [
            Q15(
                Q15_MAX_FLOAT * np.min([current_value, self.base_current]) / self.base_current
            ).stored_integer
            for current_value in self._current_tables[1]
        ]

    # Base resistance for Q15 normalization of resistance related parameters.
    base_resistance: float = Field(
        alias="baseResistance",
        ge=0.0,
        le=100.0,
    )  # in Ohm

    # Base flux linkage for Q15 normalization of flux linkage related parameters. Is
    #          calculated =  self.base_voltage * (self.base_time / 1000)
    base_flux: float = Field(
        alias="baseFlux",
        ge=0.0,
        le=100.0,
    )  # in mWb

    # Base mechanical torque
    base_mech_torque: float = Field(
        alias="baseMechTorque",
        ge=0.0,
        le=100.0,
    )  # in Nm

    # Base voltage
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.001,
        le=10000.0,
    )  # in V

    # Base current
    base_current: float = Field(
        alias="baseCurrent",
        ge=0.0,
        le=10000,
    )  # in A

    # Base inductance
    base_inductance: float = Field(
        alias="baseInductance",
        ge=0.0,
        le=100,
    )  # in mH

    # This configures the pole pairs.
    pole_pairs: int = Field(
        alias="polePairs",
        ge=1,
        le=50,
    )

    # This output represents the reference direct current.
    ref_current_d: PDO[float] = PDOField(
        alias="refCurrentD",
        ge_dyn=lambda p: -p["base_current"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="refCurrentD_DU")  # type: ignore[misc]
    @property
    def ref_current_d_DU(self) -> int | None:
        if self.ref_current_d is None:
            return None
        else:
            return Q15(self.ref_current_d / self.base_current).stored_integer

    # This output represents the reference quadrature current.
    ref_current_q: PDO[float] = PDOField(
        alias="refCurrentQ",
        ge_dyn=lambda p: -p["base_current"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="refCurrentQ_DU")  # type: ignore[misc]
    @property
    def ref_current_q_DU(self) -> int | None:
        if self.ref_current_q is None:
            return None
        else:
            return Q15(self.ref_current_q / self.base_current).stored_integer

    # Limited reference torque
    limited_ref_torque: PDO[float] = PDOField(
        alias="limitedRefTorque",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_mech_torque"] * 1e3,
    )  # in mNm

    @computed_field(alias="limitedRefTorque_DU")  # type: ignore[misc]
    @property
    def limited_ref_torque_DU(self) -> int | None:
        if self.limited_ref_torque is None:
            return None
        else:
            return Q15(self.limited_ref_torque / (self.base_mech_torque * 1e3)).stored_integer

    # Turn-off behavior
    turn_off_behavior: PDO[TurnOffBehavior] = PDOField(
        alias="turnOffBehavior",
    )

    @computed_field(alias="turnOffBehavior_DU")  # type: ignore[misc]
    @property
    def turn_off_behavior_DU(self) -> TurnOffBehavior | None:
        if self.turn_off_behavior is None:
            return None
        else:
            return self.turn_off_behavior

    # TODO: Add sanity check for lookup tables
    # def __post_init__(self):
    #     # Check if the generated current lookup tables contain reasonable values
    #     for torque_index in range(2**self.lut_size + 1):
    #         for flux_index in range(2**self.lut_size + 1):
    #             table_index = torque_index * 9 + flux_index
    #             if flux_index == 0:
    #                 # Check, for a given flux, if:
    #                 #  - the first d current value is less than or equal to 0
    #                 #  - the first q current value is greater than or equal to 0
    #                 if self.d_current_table_DU[table_index] > 0:
    #                     raise ValueError("Value in the d current LUT is greater than 0")
    #                 if self.q_current_table_DU[table_index] < 0:
    #                     raise ValueError("Value in the q current LUT is less than 0")
    #             else:
    #                 # Check, for a given flux, if:
    #                 #  - the d current decreases monotonically with increasing torque
    #                 #    (implicitly it must also be less than or equal to 0)
    #                 #  - the q current increases monotonically with increasing torque
    #                 #    (implicitly it must also be greater than or equal to 0)
    #                 if (
    #                     self.d_current_table_DU[table_index]
    #                     > self.d_current_table_DU[table_index - 1]
    #                 ):
    #                     raise ValueError(
    #                         "Values in the d current LUT do not decrease monotonically"
    #                     )
    #                 if (
    #                     self.q_current_table_DU[table_index]
    #                     < self.q_current_table_DU[table_index - 1]
    #                 ):
    #                     raise ValueError(
    #                         "Values in the q current LUT do not increase monotonically"
    #                     )
    #             # Check if the amplitude calculated from matching d and q currents does
    #             # not exceed the base current
    #             if np.floor(
    #                 np.sqrt(
    #                     self.d_current_table_DU[table_index] ** 2
    #                     + self.q_current_table_DU[table_index] ** 2
    #                 )
    #             ) > (2**15 - 1):
    #                 raise ValueError("Entries in the current LUTs exceed base current")
