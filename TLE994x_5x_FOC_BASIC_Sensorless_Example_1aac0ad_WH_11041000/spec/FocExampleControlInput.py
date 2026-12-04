########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################


from component_config.cxml import cxml_dataclass
from pydantic import Field, computed_field


@cxml_dataclass
class FocExampleControlInput:
    """FocExampleControlInput component configuration."""

    enable: bool = Field(
        alias="enable",
    )

    @computed_field(alias="enable_DU")  # type: ignore[misc]
    @property
    def enable_DU(self) -> bool:
        return self.enable

    reference_speed: int = Field(
        alias="referenceSpeed",
        # ge_dyn=lambda p: -p["base_mech_speed"],
        # le_dyn=lambda p: p["base_mech_speed"],
        ge=-7000,
        le=6999,
    )  # in rpm

    @computed_field(alias="referenceSpeed_DU")  # type: ignore[misc]
    @property
    def reference_speed_DU(self) -> int:
        return self.reference_speed

    reset_errors: bool = Field(
        alias="resetErrors",
    )

    @computed_field(alias="resetErrors_DU")  # type: ignore[misc]
    @property
    def reset_errors_DU(self) -> bool:
        return self.reset_errors
