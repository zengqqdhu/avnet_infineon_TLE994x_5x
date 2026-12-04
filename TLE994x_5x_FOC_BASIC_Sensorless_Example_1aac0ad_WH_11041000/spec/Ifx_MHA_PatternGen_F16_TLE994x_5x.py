########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

from __future__ import annotations

from enum import IntEnum

from component_config.cxml import cxml_dataclass
from pydantic import Field, computed_field


class FaultReactionTrap(IntEnum):
    """Fault reaction of the Pattern Generator."""

    Disable = 0
    Enable = 1
    ReportOnly = 2
    ReportAndReact = 3


class StatusState(IntEnum):
    """State machine state of the Pattern Generator."""

    Init = 0
    Off = 1
    On = 2
    Fault = 3
    Brake = 4


@cxml_dataclass
class Ifx_MHA_PatternGen_F16_TLE994x_5x:  # noqa: N801
    """Ifx_MHA_PatternGen_F16_TLE994x_5x component configuration."""

    # This configures the value of the HighSide-LowSide switching dead-time
    dead_time: float = Field(
        alias="deadTime",
        ge=0.05,
        le=5.0,
    )  # in us

    @computed_field(alias="deadTime_DU")  # type: ignore[misc]
    @property
    def dead_time_DU(self) -> int:
        """Dead time.

        Returns
        -------
            int: Dead time in ns

        """
        return round(self.dead_time * 1000)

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

    # Minimum dead time in us
    min_dead_time: float = Field(
        alias="minDeadTime",
        ge=0,
        le=5.0,
    )  # in us

    @computed_field(alias="minDeadTime_DU")  # type: ignore[misc]
    @property
    def min_dead_time_DU(self) -> int:
        """Min dead time.

        Returns
        -------
            int: Min dead time in ns

        """
        return round(self.min_dead_time * 1000)

    # This defines the current loop factor in counts of multiples of the PWM-
    # cycle to define the cyclic call of current control loop.
    current_loop_factor: int = Field(
        alias="currentLoopFactor",
        ge=1,
        le=25,
    )

    @computed_field(alias="currentLoopFactor_DU")  # type: ignore[misc]
    @property
    def current_loop_factor_DU(self) -> int:
        return self.current_loop_factor

    # Fault reaction on trap condition
    fault_reaction_trap: FaultReactionTrap = Field(
        alias="faultReactionTrap",
    )

    @computed_field(alias="faultReactionTrap_DU")  # type: ignore[misc]
    @property
    def fault_reaction_trap_DU(self) -> FaultReactionTrap:
        return self.fault_reaction_trap

    # Enable fault user callback
    enable_fault_out: bool = Field(
        alias="enableFaultOut",
    )

    @computed_field(alias="enableFaultOut_DU")  # type: ignore[misc]
    @property
    def enable_fault_out_DU(self) -> bool:
        return self.enable_fault_out

    # Inverse rotation direction
    invert_rotation: bool = Field(
        alias="invertRotation",
    )

    @computed_field(alias="invertRotation_DU")  # type: ignore[misc]
    @property
    def invert_rotation_DU(self) -> bool:
        return self.invert_rotation

    # Status of the Pattern Generator, containing the bit
    # coded errors and the state machine state
    # state: PDO[StatusState] = PDOField(
    #     alias="state",
    # )

    # # TRAP status flag of the Pattern Generator. In case of a TRAP it is true, otherwise false.
    # trap: PDO[bool] = PDOField(
    #     alias="trap",
    # )

    # # This monitoring output returns true, when the pattern generator is in on state, otherwise it returns false.
    # is_in_state_on: PDO[bool] = PDOField(
    #     alias="isInStateOn",
    # )

    # # This monitoring output returns true, when the pattern generator idle mode is active, otherwise it returns false.
    # is_idle: PDO[bool] = PDOField(
    #     alias="isIdle",
    # )

    # Fault out callback string
    fault_out: str = Field(
        alias="faultOut",
        default="patternGenTrapFaultCallback",
        component_config_meta={  # remove if fixed
            "generate_pattern": "configDefine",
            "symbol_name": "CFG_FAULT_OUT",
        },
    )  # fault out user callback

    @computed_field(alias="faultOut_DU")  # type: ignore[misc]
    @property
    def fault_out_DU(self) -> str:
        return self.fault_out

    # # This monitoring output returns whether a clear fault is still pending (true) or was processed (false).
    # clear_fault_is_pending: PDO[bool] = PDOField(
    #     alias="clearFaultIsPending",
    # )

    # TODO(MBR): clarify use of callback strings in CXML
    # https://jirard.intra.infineon.com/browse/ATVMCES-3090
