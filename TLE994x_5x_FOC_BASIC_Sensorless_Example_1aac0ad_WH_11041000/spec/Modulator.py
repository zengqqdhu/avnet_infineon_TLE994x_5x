import math
from enum import IntEnum

from component_config.cxml import cxml_dataclass
from pydantic import Field, computed_field


class ModulationMethod(IntEnum):
    SVM = 0
    TopFlat = 1
    BottomFlat = 2


@cxml_dataclass
class Modulator:
    """Modulator configuration parameters."""

    modulation_method: ModulationMethod = Field(
        alias="modulationMethod",
    )
    measurement_window: float = Field(
        alias="measurementWindow",
        ge=0,
        le_dyn=lambda p: (1 - math.sqrt(3) / 2) * p["pwm_period"],
    )  # in us
    distance_first_measurement: float = Field(
        alias="distanceFirstMeasurement",
        ge=0,
        le_dyn=lambda p: p["measurement_window"],
    )  # in us
    distance_second_measurement: float = Field(
        alias="distanceSecondMeasurement",
        ge=0,
        le_dyn=lambda p: p["measurement_window"],
    )  # in us
    pwm_frequency: float = Field(
        alias="pwmFrequency",
        ge=5,
        le=40,
    )  # in kHz

    @computed_field
    @property
    def pwm_period(self) -> float:
        return 1e3 / self.pwm_frequency

    @computed_field(alias="modulationMethod_DU")
    @property
    def modulation_method_DU(self) -> ModulationMethod:
        return self.modulation_method

    @computed_field(alias="measurementWindow_DU")
    @property
    def measurement_window_DU(self) -> int:
        return math.floor((self.measurement_window / self.pwm_period) * (2**16 - 1))

    @computed_field(alias="distanceFirstMeasurement_DU")
    @property
    def distance_first_measurement_DU(self) -> int:
        return math.floor((self.distance_first_measurement / self.pwm_period) * (2**16 - 1))

    @computed_field(alias="distanceSecondMeasurement_DU")
    @property
    def distance_second_measurement_DU(self) -> int:
        return math.floor((self.distance_second_measurement / self.pwm_period) * (2**16 - 1))
