########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

import math
from enum import IntEnum

from component_config.cxml import cxml_dataclass
from component_config_util.qformat import Q15
from pydantic import Field, computed_field


class StatusState(IntEnum):
    """State machine state of the BEMF ADC."""

    Init = 0
    Off = 1
    InitMeasureDeltaAngleOverTime = 2
    MeasureDeltaAngleOverTime = 3
    ContinuousEstimation = 4


MICROSEC2SEC = 1000000.0


@cxml_dataclass
class Ifx_Math_BEMFADC_F16:  # noqa: N801
    """Ifx_Math_BEMFADC_F16 class."""

    # Base voltage for Q15 normalization of voltage related parameters.
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.0,
        le=10000.0,
    )  # in V

    @computed_field(alias="baseVoltage_DU")  # type: ignore[misc]
    @property
    def base_voltage_DU(self) -> int:
        return math.ceil(self.base_voltage * 1000)

    # Base electrical speed for Q15 normalization of electrical speed related
    # parameters.
    base_elec_speed: int = Field(
        alias="baseElecSpeed",
        ge=0,
        le=65535,
    )  # in rad/s

    @computed_field(alias="baseElecSpeed_DU")  # type: ignore[misc]
    @property
    def base_elec_speed_DU(self) -> int:
        return self.base_elec_speed

    # System base mechanical rotational speed unit for normalization of
    # mechanical speed signals.
    base_mech_speed: int = Field(
        alias="baseMechSpeed",
        ge=1,
        le=65535,
    )  # in rpm

    @computed_field(alias="baseMechSpeed_DU")  # type: ignore[misc]
    @property
    def base_mech_speed_du(self) -> int:
        return self.base_mech_speed

    delta_time_for_init_speed_calc: int = Field(
        alias="deltaTimeForInitSpeedCalc",
        ge=0,
        le=32767,
    )  # in microseconds

    @computed_field(alias="deltaTimeForInitSpeedCalc_DU")  # type: ignore[misc]
    @property
    def delta_time_for_init_speed_calc_DU(self) -> int:
        return (
            # Ensures that only multiple of sample time can be chosen for delta time
            math.ceil(self.delta_time_for_init_speed_calc / self.sampling_time)
        )

    @computed_field(alias="reciprocalOfDeltaTimeForInitSpeedCalc_TU")
    @property
    def reciprocal_delta_time_TU(self) -> float:
        return 1.0 / (
            self.delta_time_for_init_speed_calc * self.base_elec_speed / (2 * math.pi * 1e6)
        )

    @computed_field(alias="bemfDelayToBeCompensated_DU")
    @property
    def bemf_delay_to_be_compensated_DU(self) -> int:
        # The voltage vector, when fed into the flux estimator is delayed by 2 currentLoopCycles in
        # FocSolution plus the delay between BEMF sampling point to current sampling point. */
        time_delay_s = (self.bemf_sample_lag_time + (2 * self.sampling_time)) * 1e-6
        base_time_s = 2 * math.pi / self.base_elec_speed
        return Q15(time_delay_s / base_time_s).stored_integer

    # PWM frequency in kHz
    frequency: int = Field(
        alias="frequency",
        ge=0,
        le=20,
    )  # in kHz

    @computed_field(alias="frequency_DU")  # type: ignore[misc]
    @property
    def frequency_DU(self) -> int:
        return self.frequency

    bemf_amplitude_stall: float = Field(
        alias="bemfAmplitudeStall",
        ge=0,
        le_dyn=lambda p: p["base_voltage"] - 1e-6,
    )  # in Volt

    @computed_field(alias="bemfAmplitudeStall_DU")
    @property
    def bemf_amplitude_stall_DU(self) -> int:
        return Q15(self.bemf_amplitude_stall / self.base_voltage).stored_integer

    sampling_time: int = Field(
        alias="samplingTime",
        ge=0,
        le=32767,
    )  # in us

    @computed_field(alias="samplingTime_DU")  # type: ignore[misc]
    @property
    def sampling_time_DU(self) -> int:
        """Period in which the BEMFADC is executed."""
        return self.sampling_time

    bemf_sample_lag_time: int = Field(
        alias="bemfSampleLagTime",
        ge=0,
        le_dyn=lambda p: math.trunc(1e3 / p["frequency"]),
    )  # in microseconds

    @computed_field(alias="bemfSampleLagTime_DU")  # type: ignore[misc]
    @property
    def bemf_sample_lag_time_DU(self) -> int:
        # It is expected that bemf is sampled about half pwm period before current sampling
        return math.trunc(1e3 / 2.0 / self.frequency)

    ############################

    # # State machine state of the BEMFADC
    # state: PDO[StatusState] = PDOField(
    #     alias="state",
    # )
