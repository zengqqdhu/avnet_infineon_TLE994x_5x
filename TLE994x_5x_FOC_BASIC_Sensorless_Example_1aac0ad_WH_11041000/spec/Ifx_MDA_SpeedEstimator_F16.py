"""Ifx_MDA_SpeedEstimator_F16 module."""

from __future__ import annotations

import math

from component_config.cxml import cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


@cxml_dataclass
class Ifx_MDA_SpeedEstimator_F16:
    """Ifx_MDA_SpeedEstimator_F16 module."""

    # Sampling time in us
    sampling_time: float = Field(
        alias="samplingTime",
        ge=0.0,
        le_dyn=lambda p: 1e6 * p["base_time"],
    )

    @computed_field(alias="samplingTime_DU")  # type: ignore[misc]
    @property
    def sampling_time_DU(self) -> int:
        """Return the sampling time in digital units."""
        return Q15(Q15_MAX_FLOAT * self.sampling_time / (1e6 * self.base_time)).stored_integer

    angle_gain: float = Field(
        alias="angleGain",
        ge=0.0,
        # le=100000.0,
        le_dyn=lambda p: 2**15
        * p["base_angle_gain"]
        * p["base_time"]
        / (p["sampling_time"] * 1e-6),
    )

    @computed_field(alias="angleGain_TU")  # type: ignore[misc]
    @property
    def angle_gain_TU(self) -> float:
        """Return the angle gain in digital units."""
        return (Q15_MAX_FLOAT * self.angle_gain * self.sampling_time * 1e-6) / (
            self.base_angle_gain * self.base_time
        )

    speed_gain: float = Field(
        alias="speedGain",
        ge=0.0,
        # le=100000.0,
        le_dyn=lambda p: 2**15
        * p["base_speed_gain"]
        * p["base_time"]
        / (p["sampling_time"] * 1e-6),
    )

    @computed_field(alias="speedGain_TU")  # type: ignore[misc]
    @property
    def speed_gain_TU(self) -> float:
        """Return the speed gain in digital units."""
        return (Q15_MAX_FLOAT * self.speed_gain * self.sampling_time * 1e-6) / (
            self.base_speed_gain * self.base_time
        )

    # Base speed in rad/s
    base_speed: float = Field(
        alias="baseSpeed",
        ge=1.0,
        le=100000.0,
    )

    @property
    def base_angle(self) -> float:
        """Return the base angle in rad."""
        return 2 * math.pi

    @computed_field  # type: ignore[misc]
    @property
    def base_time(self) -> float:
        """Return the base time in s."""
        return self.base_angle / self.base_speed

    @computed_field  # type: ignore[misc]
    @property
    def base_angle_gain(self) -> float:
        """Return the base angle gain in 1/s."""
        return self.base_angle / (self.base_time * self.base_angle)

    @computed_field  # type: ignore[misc]
    @property
    def base_speed_gain(self) -> float:
        """Return the base angle gain in 1/s^2."""
        return self.base_speed / (self.base_time * self.base_angle)
