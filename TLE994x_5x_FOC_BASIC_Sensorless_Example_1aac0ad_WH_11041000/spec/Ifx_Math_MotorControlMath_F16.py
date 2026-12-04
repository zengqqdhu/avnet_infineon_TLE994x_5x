########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

from enum import IntEnum

from component_config.cxml import cxml_dataclass
from pydantic import Field, computed_field


@cxml_dataclass
class Ifx_Math_MotorControlMath_F16:  # noqa: N801
    """Ifx_Math_MotorControlMath_F16 class."""

    inductance_d: int = Field(
        alias="inductanceD",
        ge=1,
        le=32767,
    )

    inductance_q: int = Field(
        alias="inductanceQ",
        ge=1,
        le=32767,
    )

    friction_constant: float = Field(
        alias="frictionConstant",
        ge=0,
        le=32767,
    )

    rotor_inertia_over_sampling_time: float = Field(
        alias="rotorInertiaOverSamplingTime",
        ge=0,
        le=214748,
    )
