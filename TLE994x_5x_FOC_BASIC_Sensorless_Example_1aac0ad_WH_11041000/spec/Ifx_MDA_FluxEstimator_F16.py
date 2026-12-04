########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

from enum import IntEnum

from component_config.cxml import cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


class Mode(IntEnum):
    """Flux estimator mode."""

    Disable = 0
    Enable = 1


@cxml_dataclass
class Ifx_MDA_FluxEstimator_F16:  # noqa: N801
    """Ifx_MDA_FluxEstimator_F16 component configuration."""

    # Period in which the flux estimator is executed
    sampling_time: float = Field(
        alias="samplingTime",
        ge=1,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_time"],
    )  # in us

    @computed_field(alias="samplingTime_DU")  # type: ignore[misc]
    @property
    def sampling_time_DU(self) -> int:
        return Q15(self.sampling_time / self.base_time).stored_integer

    # Allow time constants for a code parameter in the range [1, 2^15-1]
    time_constant: float = Field(
        alias="timeConstant",
        ge_dyn=lambda p: p["sampling_time"] * (2**15) / (2**15 - 1),
        le_dyn=lambda p: p["sampling_time"] * (2**15) / 1,
    )  # in us

    @computed_field(alias="timeConstant_DU")  # type: ignore[misc]
    @property
    def time_constant_DU(self) -> int:
        return Q15(self.sampling_time / self.time_constant).stored_integer

    # Phase resistance
    phase_res: float = Field(
        alias="phaseRes",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_resistance"],
    )  # in Ohm

    @computed_field(alias="phaseRes_DU")  # type: ignore[misc]
    @property
    def phase_res_DU(self) -> int:
        return Q15(self.phase_res / self.base_resistance).stored_integer

    # Phase inductance
    phase_inductance: float = Field(
        alias="phaseInd",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_inductance"],
    )  # in mH

    @computed_field(alias="phaseInd_DU")  # type: ignore[misc]
    @property
    def phase_inductance_du(self) -> int:
        return Q15(self.phase_inductance / self.base_inductance).stored_integer

    # Base inductance for Q15 normalization of inductance related parameters. Is
    # calculated = base_voltage*base_time*base_current^-1
    base_inductance: float = Field(
        alias="baseInductance",
        ge=0.0,
        le=100.0,
    )  # in mH

    # Base resistance for Q15 normalization of resistance related parameters. Is
    # calculated = base_voltage*base_current^-1
    base_resistance: float = Field(
        alias="baseResistance",
        ge=0.0,
        le=100.0,
    )  # in Ohm

    base_flux: float = Field(
        alias="baseFlux",
        ge=0.0,
        le=100.0,
    )  # in mWb

    # Base voltage
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.001,
        le=10000.0,
    )  # in V

    @computed_field(alias="baseTime")  # type: ignore[misc]
    @property
    def base_time(self) -> float:
        base_time_s = (1e-3 * self.base_flux) / self.base_voltage
        return base_time_s * 1e6  # convert to us
