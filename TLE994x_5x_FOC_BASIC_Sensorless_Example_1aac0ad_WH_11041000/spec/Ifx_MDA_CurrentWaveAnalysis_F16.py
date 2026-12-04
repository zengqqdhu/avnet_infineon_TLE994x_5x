"""Ifx_MDA_RefCurrentGen_F16 module."""

from __future__ import annotations

import math
from enum import IntEnum

from component_config.cxml import PDO, PDOField, cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


class State(IntEnum):
    Init = 0
    WaitForFirstCrossingEvent = 1
    WaitForSecondCrossingEvent = 2


class SyncStatus(IntEnum):
    Undefined = 0
    InSync = 1
    OutOfSync = 2


MIN_PER_SEC = 60
NUM_SECTORS_PER_CYCLE = 6


@cxml_dataclass
class Ifx_MDA_CurrentWaveAnalysis_F16:
    """CurrentWaveAnalysis configuration."""

    # configDefine parameters

    sampling_time: int = Field(
        alias="samplingTime",
        ge=1,
        le=65535,
    )  # in us

    @computed_field(alias="samplingTime_DU")  # type: ignore[misc]
    @property
    def sampling_time_DU(self) -> int:
        """Period in which the Current Wave Analysis is executed."""
        return self.sampling_time

    # paramInStruct parameters

    crossing_event_debounce_threshold: int = Field(
        alias="crossingEventDebounceThreshold",
        ge=0,
        le_dyn=lambda p: 1000 * (p["samplingTime"]),
    )

    @computed_field(alias="crossingEventDebounceThreshold_DU")  # type: ignore[misc]
    @property
    def crossing_event_debounce_threshold_DU(self) -> int:
        return int(math.trunc(self.crossing_event_debounce_threshold / self.sampling_time))

    sync_status_debounce_threshold: int = Field(
        alias="syncStatusDebounceThreshold",
        ge=0,
        le_dyn=lambda p: 1000 * (p["samplingTime"]),
    )

    @computed_field(alias="syncStatusDebounceThreshold_DU")  # type: ignore[misc]
    @property
    def sync_status_debounce_threshold_DU(self) -> int:
        return int(math.trunc(self.sync_status_debounce_threshold / self.sampling_time))

    minimum_speed: int = Field(
        alias="minimumSpeed",
        ge=1,
        le_dyn=lambda p: math.floor(Q15_MAX_FLOAT * (p["base_mech_speed"])),
    )

    @computed_field(alias="minimumSpeed_DU")  # type: ignore[misc]
    @property
    def minimum_speed_DU(self) -> int:
        return Q15(self.minimum_speed / self.base_mech_speed).stored_integer

    @computed_field(alias="timeoutCycles")  # type: ignore[misc]
    @property
    def timeout_cycles(self) -> int:
        return round(
            MIN_PER_SEC
            / (
                NUM_SECTORS_PER_CYCLE
                * self.minimum_speed
                * self.pole_pairs
                * self.sampling_time
                * 1e-6
            )
        )

    @computed_field(alias="timeoutCycles_DU")  # type: ignore[misc]
    @property
    def timeout_cycles_DU(self) -> int:
        return self.timeout_cycles

    minimum_current_change: float = Field(
        alias="minimumCurrentChange",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_current"]) / (p["sampling_time"] * 1e-6),
    )  # in A (The parameter's unit is converted from 'A/s' to 'A' when the sample time is taken into account)

    @computed_field(alias="minimumCurrentChange_DU")  # type: ignore[misc]
    @property
    def minimum_current_change_DU(self) -> int:
        return Q15(
            self.minimum_current_change * (self.sampling_time * 1e-6) / self.base_current
        ).stored_integer

    speed_smoothing_factor: float = Field(
        alias="speedSmoothingFactor",
        ge=0,
        le=Q15_MAX_FLOAT,
    )

    @computed_field(alias="speedSmoothingFactor_DU")  # type: ignore[misc]
    @property
    def speed_smoothing_factor_DU(self) -> int:
        return Q15(self.speed_smoothing_factor).stored_integer

    current_amplitude_pi_lower_limit: float = Field(
        alias="currentAmplitudePiLowerLimit",
        ge=0.0,
        le=100.0,
    )  # in %

    @computed_field(alias="currentAmplitudePiLowerLimit_DU")  # type: ignore[misc]
    @property
    def current_amplitude_pi_lower_limit_DU(self) -> int:
        return Q15.from_percent_symmetric(self.current_amplitude_pi_lower_limit).stored_integer

    current_amplitude_pi_upper_limit: float = Field(
        alias="currentAmplitudePiUpperLimit",
        ge=0.0,
        le=100.0,
    )  # in %

    @computed_field(alias="currentAmplitudePiUpperLimit_DU")  # type: ignore[misc]
    @property
    def current_amplitude_pi_upper_limit_DU(self) -> int:
        return Q15.from_percent_symmetric(self.current_amplitude_pi_upper_limit).stored_integer

    current_amplitude_pi_prop_gain: float = Field(
        alias="currentAmplitudePiPropGain",
        ge=0.0,
        le_dyn=lambda p: p["base_voltage"] / p["base_current"],
    )  # in V/A

    @computed_field(alias="currentAmplitudePiPropGain_TU")  # type: ignore[misc]
    @property
    def current_amplitude_pi_prop_gain_TU(self) -> float:
        return self.current_amplitude_pi_prop_gain * self.base_current / self.base_voltage

    current_amplitude_pi_integ_gain: float = Field(
        alias="currentAmplitudePiIntegGain",
        ge=0.0,
        le_dyn=lambda p: p["base_voltage"] / (p["sampling_time"] * 1e-6 * p["base_current"]),
    )  # in V/As

    @computed_field(alias="currentAmplitudePiIntegGain_TU")  # type: ignore[misc]
    @property
    def current_amplitude_pi_integ_gain_TU(self) -> float:
        return (
            self.current_amplitude_pi_integ_gain
            * (self.sampling_time * 1e-6 * self.base_current)
            / self.base_voltage
        )

    current_amplitude_pi_anti_windup_gain: float = Field(
        alias="currentAmplitudePiAntiWindupGain",
        ge=0.0,
        le_dyn=lambda p: 1 / (p["sampling_time"] * 1e-6 * p["base_current"]),
    )  # in 1/As

    @computed_field(alias="currentAmplitudePiAntiWindupGain_TU")  # type: ignore[misc]
    @property
    def current_amplitude_pi_anti_windup_gain_TU(self) -> float:
        return (
            self.current_amplitude_pi_anti_windup_gain
            * self.sampling_time
            * 1e-6
            * self.base_current
        )

    # base values

    # Base electrical speed
    base_elec_speed: int = Field(
        alias="baseElecSpeed",
        ge=0,
        le=65535,
    )  # in rad/s

    @computed_field(alias="baseElecSpeed_DU")  # type: ignore[misc]
    @property
    def base_elec_speed_DU(self) -> int:
        return self.base_elec_speed

    # System base current
    base_current: float = Field(
        alias="baseCurrent",
        ge=0.0,
        le=10000,
    )  # in A

    @computed_field(alias="baseCurrent_DU")  # type: ignore[misc]
    @property
    def base_current_du(self) -> float:
        return self.base_current

    # System base mechanical speed
    base_mech_speed: int = Field(
        alias="baseMechSpeed",
        ge=1,
        le=65535,
    )  # in rpm

    @computed_field(alias="baseMechSpeed_DU")  # type: ignore[misc]
    @property
    def base_mech_speed_du(self) -> int:
        return self.base_mech_speed

    # System base voltage
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.001,
        le=10000.0,
    )  # in V

    @computed_field(alias="baseVoltage_DU")  # type: ignore[misc]
    @property
    def base_voltage_du(self) -> float:
        return self.base_voltage

    # motor parameters

    pole_pairs: int = Field(
        alias="polePairs",
        ge=1,
        le=50,
    )

    @computed_field(alias="polePairs_DU")  # type: ignore[misc]
    @property
    def pole_pairs_DU(self) -> int:
        return self.pole_pairs

    # memberInSelfStruct parameters

    state: PDO[State] = PDOField(
        alias="state",
    )

    sync_status: PDO[SyncStatus] = PDOField(
        alias="syncStatus",
    )

    current_amplitude_pi_integ_previous_value: PDO[float] = PDOField(
        alias="currentAmplitudePiIntegPreviousValue",
        ge_dyn=lambda p: -p["base_voltage"],
        le_dyn=lambda p: p["base_voltage"],
    )
