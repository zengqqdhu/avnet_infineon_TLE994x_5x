########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

from __future__ import annotations

from enum import IntEnum

from component_config.cxml import cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


class AntiwindupCtrl(IntEnum):
    """AntiwindupCtrl Enum."""

    No = 0
    Pos = 1
    Neg = 2


@cxml_dataclass
class Ifx_MDA_FocController_F16:  # noqa: N801
    """Ifx_MDA_FocController_F16 component configuration."""

    integ_gain: float = Field(
        alias="integGain",
        ge=0.0,
        le_dyn=lambda p: p["base_voltage"] / (p["sampling_time"] * 1e-6 * p["base_current"]),
    )  # in V/As

    @computed_field(alias="integGain_TU")  # type: ignore[misc]
    @property
    def integ_gain_TU(self) -> float:
        return self.integ_gain / (
            self.base_voltage / (self.sampling_time * 1e-6 * self.base_current)
        )

    prop_gain: float = Field(
        alias="propGain",
        ge=0.0,
        le_dyn=lambda p: p["base_voltage"] / p["base_current"],
    )  # in V/A

    @computed_field(alias="propGain_TU")  # type: ignore[misc]
    @property
    def prop_gain_TU(self) -> float:
        return self.prop_gain * self.base_current / self.base_voltage

    d_inductance: float = Field(
        alias="dInductance",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_inductance"],
    )  # in mH

    @computed_field(alias="dInductance_DU")  # type: ignore[misc]
    @property
    def d_inductance_DU(self) -> int:
        return Q15(self.d_inductance / self.base_inductance).stored_integer

    q_inductance: float = Field(
        alias="qInductance",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_inductance"],
    )  # in mH

    @computed_field(alias="qInductance_DU")  # type: ignore[misc]
    @property
    def q_inductance_DU(self) -> int:
        return Q15(self.q_inductance / self.base_inductance).stored_integer

    pm_flux: float = Field(
        alias="pmFlux",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_flux"],
    )

    @computed_field(alias="pmFlux_DU")  # type: ignore[misc]
    @property
    def pm_flux_DU(self) -> int:
        return Q15(self.pm_flux / self.base_flux).stored_integer

    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.001,
        le=10000.0,
    )  # in V

    base_current: float = Field(
        alias="baseCurrent",
        ge=0.001,
        le=10000.0,
    )  # in A

    base_flux: float = Field(
        alias="baseFlux",
        ge=0.001,
        le=10000.0,
    )  # in mWb

    base_inductance: float = Field(
        alias="baseInductance",
        ge=0.001,
        le=10000.0,
    )  # in mH

    # Foc Controller Task Cycle Time
    sampling_time: float = Field(
        alias="samplingTime",
        ge=1.0,
        le=65535.0,
    )  # in us
