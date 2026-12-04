########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

import math
from enum import IntEnum

import numpy as np
from component_config.cxml import cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


class PiDiscretizationMethod(IntEnum):
    """PI controllers discretization method."""

    Trapezoidal = 0
    BackwardEuler = 1
    ForwardEuler = 2


class PiAntiwindupMethod(IntEnum):
    """PI controllers anti-windup method."""

    NoAntiwindup = 0
    Clamp = 1
    BackCalculation = 2


@cxml_dataclass
class Ifx_Math_AdvancedMath_F16:  # noqa: N801
    """Ifx_Math_AdvancedMath_F16 class."""

    # PI controllers discretization method
    pi_discretization_method: PiDiscretizationMethod = Field(
        alias="piDisc",
    )

    @computed_field(alias="piDisc_DU")  # type: ignore[misc]
    @property
    def pi_discretization_method_DU(self) -> PiDiscretizationMethod:
        return self.pi_discretization_method

    # PI controllers anti-windup method
    pi_antiwindup_method: PiAntiwindupMethod = Field(
        alias="piAntiWind",
    )

    @computed_field(alias="piAntiWind_DU")  # type: ignore[misc]
    @property
    def pi_antiwindup_method_DU(self) -> PiAntiwindupMethod:
        return self.pi_antiwindup_method

    @computed_field(alias="pllDelayLength")  # type: ignore[misc]
    @property
    def pll_delay_length(self) -> int:
        # At maximum speed, the difference between the new angle input and the delayed angle must be
        # less than 180 degrees. Thus, the electric period at base speed must be at least twice the
        # current loop period. An additional buffer is not implemented since using the base speed
        # for the calculation already acts as a buffer. This limitation is essential to ensure the
        # PLL's stability and prevents it from suddenly switching the sign of the estimated speed
        # during operation.
        elec_period_at_base_speed = 2 * math.pi / (self.base_elec_speed)
        pll_delay_length = elec_period_at_base_speed / (2 * self.current_loop_period * 1e-6)

        # Round logarithmically as the PLL delay is implemented as a shift
        return int(2 ** np.floor(np.log2(pll_delay_length)))

    @computed_field(alias="pllDelayLength_DU")  # type: ignore[misc]
    @property
    def pll_delay_length_DU(self) -> int:
        return self.pll_delay_length

    anti_windup_gain_sampling_time: int = Field(
        alias="antiWindupGainSamplingTime",
        ge=0,
        le=32767,
    )

    integ_gain_sampling_time: int = Field(
        alias="integGainSamplingTime",
        ge=0,
        le=32767,
    )

    lower_limit: int = Field(
        alias="lowerLimit",
        ge=-32767,
        le=32767,
    )

    upper_limit: int = Field(
        alias="upperLimit",
        ge=-32767,
        le=32767,
    )

    prop_gain: int = Field(
        alias="propGain",
        ge=-32767,
        le=32767,
    )

    sampling_time: int = Field(
        alias="samplingTime",
        ge=-32767,
        le=32767,
    )

    down_rate: int = Field(
        alias="downRate",
        ge=0,
        le=32767,
    )

    up_rate: int = Field(
        alias="upRate",
        ge=0,
        le=32767,
    )

    max_count: int = Field(
        alias="maxCount",
        ge=0,
        le=4294967295,
    )

    gain: int = Field(
        alias="gain",
        ge=-32767,
        le=32767,
    )

    time_constant: int = Field(
        alias="timeConstant",
        ge=1,
        le=4294967295,
    )

    speed_step_down_limit: int = Field(
        alias="speedStepDownLimit",
        ge=1,
        le=2147483647,
    )

    speed_step_up_limit: int = Field(
        alias="speedStepUpLimit",
        ge=1,
        le=2147483647,
    )

    alpha: float = Field(
        alias="alpha",
        ge=0,
        le=1,
    )

    # Base electrical speed
    base_elec_speed: float = Field(
        alias="baseElecSpeed",
        ge=0.0,
        le=10000.0,
    )  # in rad/s

    # Current loop period
    current_loop_period: float = Field(
        alias="currentLoopPeriod",
        ge=0.0,
        le=32767.0,
    )  # in us

    # Square root table size
    sqrt_table_size: int = Field(
        alias="sqrtTableSize",
        ge=8,
        le=15,
    )

    @computed_field(alias="sqrtTableSize_DU")  # type: ignore[misc]
    @property
    def sqrt_table_size_DU(self) -> int:
        return self.sqrt_table_size

    @property
    def _radicand_values(self) -> list[float]:
        return np.linspace(0, 1, num=2**self.sqrt_table_size + 1)

    @computed_field(alias="sqrtTable_DU")  # type: ignore[misc]
    @property
    def sqrt_table_DU(self) -> list[int]:
        """Calculate the square root table values."""
        # Note: The final value of the table should be 32768 but does not fit in the Q15 format.
        # Therefore, it is capped at 32767.
        return [
            Q15(min(np.sqrt(radicand), Q15_MAX_FLOAT)).stored_integer
            for radicand in self._radicand_values
        ]
