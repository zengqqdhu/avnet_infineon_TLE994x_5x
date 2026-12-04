"""PowerLimitation module."""

from __future__ import annotations

from component_config.cxml import cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


@cxml_dataclass
class PowerLimitation:
    """Power Limitation configuration."""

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

    # Supply current limit
    supply_current_limit: float = Field(
        alias="supplyCurrentLimit",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="supplyCurrentLimit_DU")  # type: ignore[misc]
    @property
    def supply_current_limit_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.supply_current_limit / self.base_current).stored_integer

    # Recuperation current limit
    rec_current_limit: float = Field(
        alias="recCurrentLimit",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="recCurrentLimit_DU")  # type: ignore[misc]
    @property
    def rec_current_limit_DU(self) -> int:
        return Q15(Q15_MAX_FLOAT * self.rec_current_limit / self.base_current).stored_integer

    # Base current
    base_current: float = Field(
        alias="baseCurrent",
        ge=0.0,
        le=10000,
    )  # in A

    # Base resistance
    base_resistance: float = Field(
        alias="baseResistance",
        ge=0.0,
        le=100.0,
    )  # in Ohm
