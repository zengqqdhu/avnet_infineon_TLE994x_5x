########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################


from component_config.cxml import PDO, PDOField, cxml_dataclass
from pydantic import computed_field


@cxml_dataclass
class ErrorCollect:
    """ErrorCollect component configuration."""

    error_bdrv_fault_over_current: PDO[bool] = PDOField(
        alias="error_bdrv_faultOverCurrent",
    )
    error_bdrv_fault_over_voltage: PDO[bool] = PDOField(
        alias="error_bdrv_faultOverVoltage",
    )
    error_bdrv_fault_under_voltage: PDO[bool] = PDOField(
        alias="error_bdrv_faultUnderVoltage",
    )
    error_ccu7_fault_trap: PDO[bool] = PDOField(
        alias="error_ccu7_faultTrap",
    )
    error_csa_fault_bist: PDO[bool] = PDOField(
        alias="error_csa_faultBist",
    )
    error_csa_fault_over_current: PDO[bool] = PDOField(
        alias="error_csa_faultOverCurrent",
    )
    error_error_active: PDO[bool] = PDOField(
        alias="error_errorActive",
    )

    @computed_field
    def error_bdrv_fault_over_current_DU(self) -> bool:
        return self.error_bdrv_fault_over_current

    @computed_field
    def error_bdrv_fault_over_voltage_DU(self) -> bool:
        return self.error_bdrv_fault_over_voltage

    @computed_field
    def error_bdrv_fault_under_voltage_DU(self) -> bool:
        return self.error_bdrv_fault_under_voltage

    @computed_field
    def error_ccu7_fault_trap_DU(self) -> bool:
        return self.error_ccu7_fault_trap

    @computed_field
    def error_csa_fault_bist_DU(self) -> bool:
        return self.error_csa_fault_bist

    @computed_field
    def error_csa_fault_over_current_DU(self) -> bool:
        return self.error_csa_fault_over_current

    @computed_field
    def error_error_active_DU(self) -> bool:
        return self.error_error_active
