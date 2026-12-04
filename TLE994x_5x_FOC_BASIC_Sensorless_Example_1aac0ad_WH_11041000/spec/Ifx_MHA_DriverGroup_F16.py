########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

import math
from component_config.cxml import PDO, PDOField, cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


@cxml_dataclass
class Ifx_MHA_DriverGroup_F16:  # noqa: N801
    """Ifx_MHA_DriverGroup_F16 component configuration."""

    # Base voltage for Q15 normalization of voltage related parameters.
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.0,
        le=10000.0,
    )  # in V

    # Base current for Q15 normalization of current related parameters.
    base_current: float = Field(
        alias="baseCurrent",
        ge=0.0,
        le=10000.0,
    )  # in A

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

    # Base flux for Q15 normalization of flux related parameters. Is
    #          calculated =  self.base_voltage * (self.base_time / 1000)
    base_flux: float = Field(
        alias="baseFlux",
        ge=0.0,
        le=100.0,
    )  # in mWb

    @computed_field(alias="baseFlux_DU")  # type: ignore[misc]
    @property
    def base_flux_DU(self) -> float:
        return self.base_flux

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

    # Motor permanent magnet flux
    permanent_magnet_flux: float = Field(
        alias="permanentMagnetFlux",
        ge=0.0,
        le_dyn=lambda p: Q15_MAX_FLOAT * p["base_flux"],
    )  # in mWb

    @computed_field(alias="permanentMagnetFlux_DU")  # type: ignore[misc]
    @property
    def permanent_magnet_flux_DU(self) -> int:
        return Q15(self.permanent_magnet_flux / self.base_flux).stored_integer

    # PWM frequency
    frequency: int = Field(
        ge=0,
        le=100,
    )  # in kHz

    # This defines the current loop factor in counts of multiples of the PWM-
    # cycle to define the cyclic call of current control loop.
    current_loop_factor: int = Field(
        alias="currentLoopFactor",
        ge=1,
        le=25,
    )  # in counts

    @computed_field(alias="currentLoopFactor_DU")  # type: ignore[misc]
    @property
    def current_loop_factor_DU(self) -> int:
        return self.current_loop_factor

    @computed_field(alias="currentLoopPeriod")  # type: ignore[misc]
    @property
    def current_loop_period_DU(self) -> int:
        """Current loop period in us."""
        return math.floor((1e3 * self.current_loop_factor) / self.frequency)

    # Time in which the component is executed. This is the speed loop period /
    # mid timebase.
    speed_loop_period: int = Field(
        alias="speedLoopPeriod",
        ge=0,
        le=65535,
    )  # in us

    @computed_field(alias="speedLoopPeriod_DU")  # type: ignore[misc]
    @property
    def speed_loop_period_DU(self) -> int:
        return self.speed_loop_period

    # This configures the value of the HighSide-LowSide switching dead-time
    dead_time: float = Field(
        alias="deadTime",
        ge=0.05,
        le=5.0,
    )  # in us

    # This monitoring output returns true, when the BEMF speed estimation is stable, otherwise it returns false.
    BEMF_Speed_Estimation_Is_Stable: PDO[bool] = PDOField(
        alias="BEMFSpeedEstimationIsStable",
    )

    # This monitoring output returns true, when the initial speed and angle is available, otherwise it returns false.
    initial_speed_angle_available: PDO[bool] = PDOField(
        alias="initialSpeedAngleAvailable",
    )

    # This monitoring output returns the initial measured speed using the BEMF signals.
    initial_speed: PDO[int] = PDOField(
        alias="initialSpeed",
    )

    # This monitoring output returns true, when a clear fault request is pending in any underlying drivers, otherwise it returns false.
    any_clear_fault_is_pending: PDO[bool] = PDOField(
        alias="anyClearFaultIsPending",
    )

    # This monitoring output returns true, when a fault is detected in any of the underlying drivers, otherwise it returns false.
    check_faults: PDO[bool] = PDOField(
        alias="checkFaults",
    )

    # This monitoring output returns true, when the underlying drivers are in on state and not idle on, otherwise it returns false.
    check_state_on: PDO[bool] = PDOField(
        alias="checkStateOn",
    )

    # This monitoring output returns true, when the underlying drivers are in off state, otherwise it returns false.
    check_state_off: PDO[bool] = PDOField(
        alias="checkStateOff",
    )

    # This monitoring output returns true, when the underlying drivers are in correct state for BEMF sensing, otherwise it returns false.
    check_states_correct_for_bemf_sensing: PDO[bool] = PDOField(
        alias="checkStatesCorrectForBemfSensing",
    )
