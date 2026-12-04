"""Ifx_MS_SimpleAsFOC module."""

from __future__ import annotations

import math
from typing import Any

from component_config.cxml import PDO, PDOField, cxml_dataclass
from component_config_util.qformat import FRACT16Q_MAX, Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field

from .base_values import BaseValues

MAX_INT32 = (2**31) - 1
MIN_INT32 = -(2**31)

Q30_MAX_FLOAT = MAX_INT32 / 2**30


def _to_q30(value: float) -> int:
    q_value = math.floor(value * 2**30)

    if not MIN_INT32 <= q_value <= MAX_INT32:
        msg = f"Value {q_value} is not in Q30 range"
        raise ValueError(msg)

    return q_value


def _speed_ramp_rate_max(p: dict[str, Any]) -> int:
    return math.floor(Q30_MAX_FLOAT * p["base_speed_ramp_rate"])


@cxml_dataclass
class Ifx_MS_SimpleAsFOC(BaseValues):  # noqa: N801
    """Ifx_MS_SimpleAsFOC component configuration."""

    # Start-up current.
    start_up_current: float = Field(
        alias="startUpCurrent",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_current"]),
    )  # in A

    @computed_field(alias="startUpCurrent_DU")  # type: ignore[misc]
    @property
    def start_up_current_DU(self) -> int:
        return Q15(self.start_up_current / self.base_current).stored_integer

    # TODO: implement in itof
    # This configures the ramp up rate of the start-up current.
    start_up_current_ramp_up_rate: int = Field(
        alias="startUpCurrentRampUpRate",
        ge=0,
        le_dyn=lambda p: math.floor(
            Q15_MAX_FLOAT * (p["base_current"] * 1e6) / p["speed_loop_period_float"]
        ),
    )  # in A/s

    @computed_field(alias="startUpCurrentRampUpRate_DU")  # type: ignore[misc]
    @property
    def start_up_current_ramp_up_rate_DU(self) -> int:
        return Q15(
            self.start_up_current_ramp_up_rate
            / ((self.base_current * 1e6) / self.speed_loop_period_float)
        ).stored_integer

    # Speed pi proportional gain
    speed_pi_prop_gain: float = Field(
        alias="speedPiPropGain",
        ge=0.0,
        le_dyn=lambda p: FRACT16Q_MAX * p["base_mech_torque"] / p["base_mech_speed"],
    )  # in Nm/rpm

    @computed_field(alias="speedPiPropGain_TU")  # type: ignore[misc]
    @property
    def speed_pi_prop_gain_TU(self) -> float:
        return (self.speed_pi_prop_gain / self.base_mech_torque) * self.base_mech_speed

    # Speed pi integral gain
    speed_pi_integ_gain: float = Field(
        alias="speedPiIntegGain",
        ge=0.0,
        le_dyn=lambda p: p["speed_loop_frequency_float"]
        * p["base_mech_torque"]
        / p["base_mech_speed"],
    )  # in Nm/rpms

    @computed_field(alias="speedPiIntegGain_TU")  # type: ignore[misc]
    @property
    def speed_pi_integ_gain_TU(self) -> float:
        return (
            self.speed_pi_integ_gain / (self.speed_loop_frequency_float * self.base_mech_torque)
        ) * self.base_mech_speed

    # Sets the output upper limit of speedPi and the refCurrent limiter
    ref_torque_upper_limit: float = Field(
        alias="refTorqueUpperLimit",
        ge_dyn=lambda p: -(p["base_mech_torque"]),
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_mech_torque"]),
    )  # in Nm

    @computed_field(alias="refTorqueUpperLimit_DU")  # type: ignore[misc]
    @property
    def ref_torque_upper_limit_DU(self) -> int:
        return Q15(self.ref_torque_upper_limit / self.base_mech_torque).stored_integer

    # Sets the output lower limit of speedPi and the refCurrent limiter
    ref_torque_lower_limit: float = Field(
        alias="refTorqueLowerLimit",
        ge_dyn=lambda p: -(p["base_mech_torque"]),
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_mech_torque"]),
    )  # in Nm

    @computed_field(alias="refTorqueLowerLimit_DU")  # type: ignore[misc]
    @property
    def ref_torque_lower_limit_DU(self) -> int:
        return Q15(self.ref_torque_lower_limit / self.base_mech_torque).stored_integer

    # Reference speed upper limitation
    ref_speed_upper_limit: float = Field(
        alias="refSpeedUpperLimit",
        # ge_dyn=lambda p: p["ref_speed_lower_limit"],
        ge_dyn=lambda p: -(p["base_mech_speed"]),
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_mech_speed"]),
    )  # in rpm

    @computed_field(alias="refSpeedUpperLimit_DU")  # type: ignore[misc]
    @property
    def ref_speed_upper_limit_DU(self) -> int:
        return Q15(self.ref_speed_upper_limit / self.base_mech_speed).stored_integer

    # Reference speed lower limitation
    ref_speed_lower_limit: float = Field(
        alias="refSpeedLowerLimit",
        ge_dyn=lambda p: -(p["base_mech_speed"]),
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_mech_speed"]),
    )  # in rpm

    @computed_field(alias="refSpeedLowerLimit_DU")  # type: ignore[misc]
    @property
    def ref_speed_lower_limit_DU(self) -> int:
        return Q15(self.ref_speed_lower_limit / self.base_mech_speed).stored_integer

    # Speed threshold for transition from ramp down to standby
    minimum_speed_threshold: int = Field(
        alias="minimumSpeedThreshold",
        ge=0,
        le_dyn=lambda p: math.floor(Q15_MAX_FLOAT * (p["base_mech_speed"])),
    )  # in rpm

    @computed_field(alias="minimumSpeedThreshold_DU")  # type: ignore[misc]
    @property
    def minimum_speed_threshold_DU(self) -> int:
        return Q15(self.minimum_speed_threshold / self.base_mech_speed).stored_integer

    @computed_field  # type: ignore[misc]
    @property
    def base_speed_ramp_rate(self) -> float:
        return self.base_mech_speed / (self.speed_loop_period_float * 1e-6)

    # This configures the ramp up rate of the acceleration limiter when the
    # control is in open loop
    speed_ramp_up_rate_open_loop: int = Field(
        alias="speedRampUpRateOpenLoop",
        ge=0,
        le_dyn=_speed_ramp_rate_max,
    )  # in rpm/s

    @computed_field(alias="speedRampUpRateOpenLoop_DU")  # type: ignore[misc]
    @property
    def speed_ramp_up_rate_open_loop_DU(self) -> int:
        return _to_q30(self.speed_ramp_up_rate_open_loop / self.base_speed_ramp_rate)

    # This configures the ramp down rate of the acceleration limiter when the
    # control is in open loop
    speed_ramp_down_rate_open_loop: int = Field(
        alias="speedRampDownRateOpenLoop",
        ge=0,
        le_dyn=_speed_ramp_rate_max,
    )  # in rpm/s

    @computed_field(alias="speedRampDownRateOpenLoop_DU")  # type: ignore[misc]
    @property
    def speed_ramp_down_rate_open_loop_DU(self) -> int:
        return _to_q30(self.speed_ramp_down_rate_open_loop / self.base_speed_ramp_rate)

    # This configures the ramp up rate of the acceleration limiter when the
    # control is in closed loop
    speed_ramp_up_rate_closed_loop: int = Field(
        alias="speedRampUpRateClosedLoop",
        ge=0,
        le_dyn=_speed_ramp_rate_max,
    )  # in rpm/s

    @computed_field(alias="speedRampUpRateClosedLoop_DU")  # type: ignore[misc]
    @property
    def speed_ramp_up_rate_closed_loop_DU(self) -> int:
        return _to_q30(self.speed_ramp_up_rate_closed_loop / self.base_speed_ramp_rate)

    # This configures the ramp down rate of the acceleration limiter when the
    # control is in closed loop
    speed_ramp_down_rate_closed_loop: int = Field(
        alias="speedRampDownRateClosedLoop",
        ge=0,
        le_dyn=_speed_ramp_rate_max,
    )  # in rpm/s

    @computed_field(alias="speedRampDownRateClosedLoop_DU")  # type: ignore[misc]
    @property
    def speed_ramp_down_rate_closed_loop_DU(self) -> int:
        return _to_q30(self.speed_ramp_down_rate_closed_loop / self.base_speed_ramp_rate)

    # This configures the Quadrature current at transition.
    # Used in direct transition mode.
    q_current_at_transition: float = Field(
        alias="qCurrentAtTransition",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_current"]),
    )  # in A

    @computed_field(alias="qCurrentAtTransition_DU")  # type: ignore[misc]
    @property
    def q_current_at_transition_DU(self) -> int:
        return Q15(self.q_current_at_transition / self.base_current).stored_integer

    # This configures the transition speed up.
    transition_speed_up: int = Field(
        alias="transitionSpeedUp",
        ge=0,
        le_dyn=lambda p: math.floor(Q15_MAX_FLOAT * p["base_mech_speed"]),
    )  # in rpm

    @computed_field(alias="transitionSpeedUp_DU")  # type: ignore[misc]
    @property
    def transition_speed_up_DU(self) -> int:
        return Q15(self.transition_speed_up / self.base_mech_speed).stored_integer

    # This configures the transition speed down.
    transition_speed_down: int = Field(
        alias="transitionSpeedDown",
        ge=0,
        le_dyn=lambda p: math.floor(Q15_MAX_FLOAT * p["base_mech_speed"]),
    )  # in rpm

    @computed_field(alias="transitionSpeedDown_DU")  # type: ignore[misc]
    @property
    def transition_speed_down_DU(self) -> int:
        return Q15(self.transition_speed_down / self.base_mech_speed).stored_integer

    # TODO: add init start-up current to iToF
    # Initial Start-up current in A. Value must be <=
    # startup_current
    init_startup_current: float = Field(
        alias="initStartupCurrent",
        ge_dyn=lambda p: -(p["base_current"]),
        le_dyn=lambda p: Q15_MAX_FLOAT * (p["base_current"]),
    )  # in A

    @computed_field(alias="initStartupCurrent_DU")  # type: ignore[misc]
    @property
    def init_startup_current_DU(self) -> int:
        return Q15(self.init_startup_current / self.base_current).stored_integer

    # This is the system clock frequency. The value is used from
    # IFX_MHA_DRIVERGROUP_F16_CFG.PWM_CLOCK_FREQ_MHZ
    f_sys: int = Field(
        alias="fSys",
        ge=1,
        le=400,
    )  # in MHz

    # Phase resistance
    phase_res: float = Field(
        alias="phaseRes",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_resistance"],
    )  # in Ohm

    # Motor D-Axis Inductance / Direct phase inductance
    direct_phase_ind: float = Field(
        alias="directPhaseInd",
        ge=0.0,
        le_dyn=lambda p: p["quadrature_phase_ind"],
    )  # in mH

    # Motor Q-Axis inductance / Quadrature phase inductance
    quadrature_phase_ind: float = Field(
        alias="quadraturePhaseInd",
        ge_dyn=lambda p: p["direct_phase_ind"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_inductance"],
    )  # in mH

    # Motor permanent magnet flux
    permanent_magnet_flux: float = Field(
        alias="permanentMagnetFlux",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_flux"],
    )  # in mWb

    @computed_field(alias="averageInductance")  # type: ignore[misc]
    @property
    def average_inductance(self) -> float:
        """Average inductance in mH."""
        return (self.direct_phase_ind + self.quadrature_phase_ind) / 2

    frequency: int = Field(
        alias="frequency",
        ge=0,
        le=400,
    )  # in kHz

    # Factor between PWM timebase and fast timebase. Current control loop is
    # executed in fast timebase.
    current_loop_factor: int = Field(
        alias="currentLoopFactor",
        ge=1,
    )

    @property
    def pwm_period_float(self) -> float:
        """PWM period float value in us."""
        return 1e3 / self.frequency

    @computed_field(alias="currentLoopFactor_DU")  # type: ignore[misc]
    @property
    def current_loop_factor_DU(self) -> int:
        return self.current_loop_factor

    @computed_field
    @property
    def current_loop_frequency_float(self) -> float:
        """Current loop frequency float value in Hz."""
        return self.frequency * 1e3 / self.current_loop_factor

    @computed_field(alias="currentLoopFrequency")  # type: ignore[misc]
    @property
    def current_loop_frequency(self) -> int:
        """Current loop frequency integer value in Hz."""
        return round(self.current_loop_frequency_float)

    @computed_field
    @property
    def current_loop_period_float(self) -> float:
        """Current loop period float value in us."""
        return 1e6 / self.current_loop_frequency_float

    @computed_field(alias="currentLoopPeriod")  # type: ignore[misc]
    @property
    def current_loop_period(self) -> int:
        """Current loop period integer value in us."""
        return round(self.current_loop_period_float)

    # Factor between fast timebase and mid timebase. Speed control loop is
    # executed in mid timebase.
    speed_loop_factor: int = Field(
        alias="speedLoopFactor",
        ge=1,
    )

    @computed_field
    @property
    def speed_loop_frequency_float(self) -> float:
        """Speed loop frequency float value in Hz."""
        return self.current_loop_frequency_float / self.speed_loop_factor

    @computed_field(alias="speedLoopFrequency")  # type: ignore[misc]
    @property
    def speed_loop_frequency(self) -> int:
        """Speed loop frequency integer value in Hz."""
        return round(self.speed_loop_frequency_float)

    @computed_field
    @property
    def speed_loop_period_float(self) -> float:
        """Speed loop period float value in us."""
        return 1e6 / self.speed_loop_frequency_float

    @computed_field(alias="speedLoopPeriod")  # type: ignore[misc]
    @property
    def speed_loop_period(self) -> int:
        """Speed loop period integer value in us."""
        return round(self.speed_loop_period_float)

    @computed_field(alias="speedLoopPeriod_DU")  # type: ignore[misc]
    @property
    def speed_loop_period_DU(self) -> int:
        return self.speed_loop_period

    @computed_field(alias="samplingTime")  # type: ignore[misc]
    @property
    def sampling_time(self) -> int:
        """Sampling time in us."""
        return round(1e6 / self.current_loop_frequency_float)

    # HighSide-LowSide switching dead-time in ticks.1 tick = 1 / f_sys =
    # 1/40Mhz = 0.025 us
    dead_time: float = Field(
        alias="deadTime",
        ge=0.05,
        le=5.0,
    )  # in us

    currctrl_adjustm_factor: float = Field(
        alias="currctrlAdjustmFactor",
        ge=0.01,
        le=1.0,
    )

    @computed_field(alias="currPiPropGain")  # type: ignore[misc]
    @property
    def curr_pi_prop_gain(self) -> float:
        """Current PI proportional gain."""
        return (
            self.currctrl_adjustm_factor
            * (self.average_inductance / 1000)
            * self.frequency
            * 1e3
            / 4
        )

    @computed_field(alias="currPiIntegGain")  # type: ignore[misc]
    @property
    def curr_pi_integ_gain(self) -> float:
        """Current PI integral gain."""
        return self.currctrl_adjustm_factor * self.phase_res * self.frequency * 1e3 / 4

    estimated_speed: PDO[float] = PDOField(
        alias="estimatedSpeed",
        ge_dyn=lambda p: -p["base_mech_speed"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_mech_speed"],
    )  # in rpm

    @computed_field(alias="estimatedSpeed_DU")  # type: ignore[misc]
    @property
    def estimated_speed_DU(self) -> int | None:
        """Estimated speed in Q15 format."""
        if self.estimated_speed is None:
            return None
        return Q15(self.estimated_speed / self.base_mech_speed).stored_integer

    d_current: PDO[float] = PDOField(
        alias="dCurrent",
        ge_dyn=lambda p: -p["base_current"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="dCurrent_DU")  # type: ignore[misc]
    @property
    def d_current_DU(self) -> int | None:
        """D current in Q15 format."""
        if self.d_current is None:
            return None
        return Q15(self.d_current / self.base_current).stored_integer

    q_current: PDO[float] = PDOField(
        alias="qCurrent",
        ge_dyn=lambda p: -p["base_current"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )  # in A

    @computed_field(alias="qCurrent_DU")  # type: ignore[misc]
    @property
    def q_current_DU(self) -> int | None:
        """Q current in Q15 format."""
        if self.q_current is None:
            return None
        return Q15(self.q_current / self.base_current).stored_integer

    reference_torque: PDO[float] = PDOField(
        alias="referenceTorque",
        ge_dyn=lambda p: -p["base_mech_torque"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_mech_torque"],
    )  # in Nm

    @computed_field(alias="referenceTorque_DU")  # type: ignore[misc]
    @property
    def reference_torque_DU(self) -> int | None:
        """Reference torque in Q15 format."""
        if self.reference_torque is None:
            return None
        return Q15(self.reference_torque / self.base_mech_torque).stored_integer

    dc_input_voltage: PDO[float | None] = PDOField(
        alias="dcInputVoltage",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_voltage"],
    )

    @computed_field(alias="dcInputVoltage_DU")  # type: ignore[misc]
    @property
    def dc_input_voltage_DU(self) -> int | None:
        """DC input voltage in Q15 format."""
        if self.dc_input_voltage is None:
            return None
        return Q15(self.dc_input_voltage / self.base_voltage).stored_integer

    dc_input_current: PDO[float | None] = PDOField(
        alias="dcInputCurrent",
        ge_dyn=lambda p: -p["base_current"],
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_current"],
    )

    @computed_field(alias="dcInputCurrent_DU")  # type: ignore[misc]
    @property
    def dc_input_current_DU(self) -> int | None:
        """DC input current in Q15 format."""
        if self.dc_input_current is None:
            return None
        return Q15(self.dc_input_current / self.base_current).stored_integer

    # TODO implement sync delay
    @computed_field(alias="syncDelayCompensationFactor_DU")  # type: ignore[misc]
    @property
    def sync_delay_compensation_factor_DU(self) -> int:
        return int(
            ((self.current_loop_period_float + self.pwm_period_float) / 1e6)
            / (2 * math.pi / self.base_elec_speed)
            * (2**16 - 1)
        )
