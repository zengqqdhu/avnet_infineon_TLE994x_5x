########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

from enum import IntEnum

from component_config.cxml import cxml_dataclass
from component_config_util.qformat import convert_to_q15_and_upshift
from pydantic import Field, computed_field


class CsaGain(IntEnum):
    """Current sense amplifier gain."""

    G11_3 = 0
    G14_65 = 1
    G20_65 = 2
    G25_1 = 3
    G35_1 = 4
    G50_1 = 5

    @property
    def gain(self) -> float:
        """Get the gain value of the current sense amplifier."""
        match self:
            case CsaGain.G11_3:
                return 11.3
            case CsaGain.G14_65:
                return 14.65
            case CsaGain.G20_65:
                return 20.65
            case CsaGain.G25_1:
                return 25.1
            case CsaGain.G35_1:
                return 35.1
            case CsaGain.G50_1:
                return 50.1


class StatusState(IntEnum):
    """State machine state of the Measurement ADC."""

    Init = 0
    Off = 1
    On = 2
    Calibration = 3
    Fault = 4
    Bist = 5


def _adc_result_shift(up_shift: int) -> int:
    """Calculate the right shift factor for the adc result for the Q15 conversion.

    Below is given an example of the calculation of the shift factor for the Vdc adc input:
    adc result register: 14 bits
    attenuator_range = 42 / 512 (for VS, AN0) and 309 / 512 (for CSO output, AN11)
    base_voltage = 24V
    adc_voltage_ref = 2.44V
    scaling_gain_q15 = (scaling_gain / 2 ^ upshift) * 2 ^ 15, (the "convert_to_q15_and_upshift" function returns the scaling_gain in Q15)

    Based on the following analogy: adc input [0, 2.44V * attenuator_range] --> adc output [0, 2 ^ 14], we have:

    adc_output       adc_max_output
    -------------- = --------------  => adc_input = (adc_output * adc_max_input) / adc_max_output =>
    adc_input        adc_max_input

    adc_input_normalized = adc_input / base_voltage = (adc_output * 2.44 ) / (2 ^ 14 * 24) =>
    adc_input_normalized = (adc_output * scaling_gain) / 2 ^ 14, where scaling_gain = (2.44 * 512) / (24 * 42) =>
    adc_input_q15 = adc_input_normalized * 2 ^ 15 = adc_output * scaling_gain * (2 ^ (15-upshift) / 2 ^ (15-upshift)) * 2 ^ 15 / 2 ^ 14 =>
    adc_input_q15 = adc_output * scaling_gain_q15 * 2 ^ 15 / (2 ^ (15-upshift) * 2 ^ 14) =>
    therefore, it is shift_factor = (15 - upshift) - (15 - 14)
    adc_input_q15 = (adc_output * scaling_gain_q15) / (2 ^ (shift_factor))

    Args:
    ----
        up_shift (int): up_shift of the scaling_gain, calculated from the "convert_to_q15_and_upshift" function

    Returns:
    -------
        int: final right shift factor

    """
    return (15 - up_shift) - (15 - 14)


@cxml_dataclass
class Ifx_MHA_MeasurementADC_F16_TLE994x_5x:  # noqa: N801
    """Ifx_MHA_MeasurementADC_F16_TLE994x_5x component configuration."""

    # Current sense amplifier gain
    csa_gain: CsaGain = Field(
        alias="csaGain",
    )

    @computed_field(alias="csaGain_DU")  # type: ignore[misc]
    @property
    def csa_gain_DU(self) -> int:
        return self.csa_gain

    # Base voltage for Q15 normalization of voltage related parameters.
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.001,
        le=10000.0,
    )  # in V

    # Base current for Q15 normalization of current related parameters.
    base_current: float = Field(
        alias="baseCurrent",
        ge=0.001,
        le=10000.0,
    )  # in A

    # Shunt resistance of current sense single shunt
    shunt_res: float = Field(
        alias="shuntRes",
        ge=0.0001,
        le=0.1,
    )  # in Ohm

    # Current sense amplifier offset calibration cycles
    calibration_cycles: int = Field(
        alias="calibrationCycles",
        ge=1,
        le=256,
    )  # in counts

    @computed_field(alias="calibrationCycles_DU")  # type: ignore[misc]
    @property
    def calibration_cycles_DU(self) -> int:
        return self.calibration_cycles

    @property
    def _vdc_real(self) -> float:
        adc_voltage_ref = 2.44
        attenuator_scaling = 42 / 512
        return adc_voltage_ref / (attenuator_scaling * self.base_voltage)

    @computed_field(alias="convertVdcToQ15")  # type: ignore[misc]
    @property
    def vdc_to_q15(self) -> int:
        """DC link voltage conversion factor.

         Factor and shift are used to convert the voltage into Q15 value.

        Returns
        -------
            int: dc link voltage conversion factor

        """
        return convert_to_q15_and_upshift(self._vdc_real)[0].stored_integer

    @computed_field(alias="convertVdcToQ15_DU")  # type: ignore[misc]
    @property
    def vdc_to_q15_DU(self) -> int:
        return self.vdc_to_q15

    @computed_field(alias="vdcBits")  # type: ignore[misc]
    @property
    def vdc_bits(self) -> int:
        """DC link voltage conversion shift.

        Factor and shift are used to convert the voltage into Q15 value.

        Returns
        -------
            int: vdc bits

        """
        return _adc_result_shift(convert_to_q15_and_upshift(self._vdc_real)[1])

    @computed_field(alias="vdcBits_DU")  # type: ignore[misc]
    @property
    def vdc_bits_DU(self) -> int:
        return self.vdc_bits

    @property
    def _vsh_real(self) -> float:
        adc_voltage_ref = 2.44
        attenuator_scaling = 42 / 512
        return adc_voltage_ref / (attenuator_scaling * self.base_voltage)

    @computed_field(alias="convertVshToQ15")  # type: ignore[misc]
    @property
    def vsh_to_q15(self) -> int:
        """Phase voltage conversion factor.

         Factor and shift are used to convert the voltage into Q15 value.

        Returns
        -------
            int: phase voltage conversion factor

        """
        return convert_to_q15_and_upshift(self._vsh_real)[0].stored_integer

    @computed_field(alias="convertVshToQ15_DU")  # type: ignore[misc]
    @property
    def vsh_to_q15_DU(self) -> int:
        return self.vsh_to_q15

    @computed_field(alias="vshBits")  # type: ignore[misc]
    @property
    def vsh_bits(self) -> int:
        """Phase voltage conversion shift.

        Factor and shift are used to convert the voltage into Q15 value.

        Returns
        -------
            int: vsh bits

        """
        return _adc_result_shift(convert_to_q15_and_upshift(self._vsh_real)[1])

    @computed_field(alias="vshBits_DU")  # type: ignore[misc]
    @property
    def vsh_bits_DU(self) -> int:
        return self.vsh_bits

    def _calc_current_gain(self, csa_gain: CsaGain) -> float:
        adc_voltage_ref = 2.44
        attenuator_scaling = 309 / 512
        return adc_voltage_ref / (
            attenuator_scaling * self.base_current * csa_gain.gain * self.shunt_res
        )

    @computed_field(alias="currentGainQ11_3")  # type: ignore[misc]
    @property
    def current_gain_q_11_3(self) -> int:
        return convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G11_3))[0].stored_integer

    @computed_field(alias="currentGainQ11_3_DU")  # type: ignore[misc]
    @property
    def current_gain_q_11_3_DU(self) -> int:
        return self.current_gain_q_11_3

    @computed_field(alias="currentGainQ14")  # type: ignore[misc]
    @property
    def current_gain_q_14_65(self) -> int:
        return convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G14_65))[0].stored_integer

    @computed_field(alias="currentGainQ14_65_DU")  # type: ignore[misc]
    @property
    def current_gain_q_14_65_DU(self) -> int:
        return self.current_gain_q_14_65

    @computed_field(alias="currentGainQ20_65")  # type: ignore[misc]
    @property
    def current_gain_q_20_65(self) -> int:
        return convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G20_65))[0].stored_integer

    @computed_field(alias="currentGainQ20_65_DU")  # type: ignore[misc]
    @property
    def current_gain_q_20_65_DU(self) -> int:
        return self.current_gain_q_20_65

    @computed_field(alias="currentGainQ25_1")  # type: ignore[misc]
    @property
    def current_gain_q_25_1(self) -> int:
        return convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G25_1))[0].stored_integer

    @computed_field(alias="currentGainQ25_1_DU")  # type: ignore[misc]
    @property
    def current_gain_q_25_1_DU(self) -> int:
        return self.current_gain_q_25_1

    @computed_field(alias="currentGainQ35_1")  # type: ignore[misc]
    @property
    def current_gain_q_35_1(self) -> int:
        return convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G35_1))[0].stored_integer

    @computed_field(alias="currentGainQ35_1_DU")  # type: ignore[misc]
    @property
    def current_gain_q_35_1_DU(self) -> int:
        return self.current_gain_q_35_1

    @computed_field(alias="currentGainQ50_1")  # type: ignore[misc]
    @property
    def current_gain_q_50_1(self) -> int:
        return convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G50_1))[0].stored_integer

    @computed_field(alias="currentGainQ50_1_DU")  # type: ignore[misc]
    @property
    def current_gain_q_50_1_DU(self) -> int:
        return self.current_gain_q_50_1

    @computed_field(alias="currentGainShift11_3")  # type: ignore[misc]
    @property
    def current_gain_shift_11_3(self) -> int:
        return _adc_result_shift(
            convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G11_3))[1]
        )

    @computed_field(alias="currentGainShift11_3_DU")  # type: ignore[misc]
    @property
    def current_gain_shift_11_3_DU(self) -> int:
        return self.current_gain_shift_11_3

    @computed_field(alias="currentGainShift14_65")  # type: ignore[misc]
    @property
    def current_gain_shift_14_65(self) -> int:
        return _adc_result_shift(
            convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G14_65))[1]
        )

    @computed_field(alias="currentGainShift14_65_DU")  # type: ignore[misc]
    @property
    def current_gain_shift_14_65_DU(self) -> int:
        return self.current_gain_shift_14_65

    @computed_field(alias="currentGainShift20_65")  # type: ignore[misc]
    @property
    def current_gain_shift_20_65(self) -> int:
        return _adc_result_shift(
            convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G20_65))[1]
        )

    @computed_field(alias="currentGainShift20_65_DU")  # type: ignore[misc]
    @property
    def current_gain_shift_20_65_DU(self) -> int:
        return self.current_gain_shift_20_65

    @computed_field(alias="currentGainShift25_1")  # type: ignore[misc]
    @property
    def current_gain_shift_25_1(self) -> int:
        return _adc_result_shift(
            convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G25_1))[1]
        )

    @computed_field(alias="currentGainShift25_1_DU")  # type: ignore[misc]
    @property
    def current_gain_shift_25_1_DU(self) -> int:
        return self.current_gain_shift_25_1

    @computed_field(alias="currentGainShift35_1")  # type: ignore[misc]
    @property
    def current_gain_shift_35_1(self) -> int:
        return _adc_result_shift(
            convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G35_1))[1]
        )

    @computed_field(alias="currentGainShift35_1_DU")  # type: ignore[misc]
    @property
    def current_gain_shift_35_1_DU(self) -> int:
        return self.current_gain_shift_35_1

    @computed_field(alias="currentGainShift50_1")  # type: ignore[misc]
    @property
    def current_gain_shift_50_1(self) -> int:
        return _adc_result_shift(
            convert_to_q15_and_upshift(self._calc_current_gain(CsaGain.G50_1))[1]
        )

    @computed_field(alias="currentGainShift50_1_DU")  # type: ignore[misc]
    @property
    def current_gain_shift_50_1_DU(self) -> int:
        return self.current_gain_shift_50_1

    # Current sense amplifier offset. An offset calibration is performed always
    # between states off and on (When powerstage is enabled). To measure the
    # offset again the parameter calibrateCSA can be set to 1. This will trigger
    # a calibration sequence.
    # offset: PDO[int] = PDOField(
    #     alias="offset",
    #     ge=0,
    #     le=65535,
    # )

    # # Current sense amplifier offset calibration. Setting a 1 will start a
    # # calibration sequence. Calibration end is shown on monitoring output state.
    # # It will leave state calibration and enter state on.
    # calibrate_csa: PDO[bool] = PDOField(
    #     alias="calibrateCSA",
    # )

    # # State machine state of the Measurement ADC.
    # state: PDO[StatusState] = PDOField(
    #     alias="state",
    # )

    # # This is the first of two measured shunt currents from single shunt
    # # topology.
    # shunt_currents_0: PDO[float] = PDOField(
    #     alias="shuntCurrents_0",
    #     ge_dyn=lambda p: -p["base_current"],
    #     le_dyn=lambda p: p["base_current"],
    # )  # in A

    # # This is the second of two measured shunt currents from single shunt
    # # topology.
    # shunt_currents_1: PDO[float] = PDOField(
    #     alias="shuntCurrents_1",
    #     ge_dyn=lambda p: -p["base_current"],
    #     le_dyn=lambda p: p["base_current"],
    # )  # in A

    # # The measured voltage at the DC link capacitors.
    # dc_link_voltage: PDO[float] = PDOField(
    #     alias="dcLinkVoltage",
    #     ge_dyn=lambda p: -p["base_voltage"],
    #     le_dyn=lambda p: p["base_voltage"],
    # )  # in V

    # # This monitoring output returns true, when the measurement ADC is in on state, otherwise it returns false.
    # is_in_state_on: PDO[bool] = PDOField(
    #     alias="isInStateOn",
    # )

    # # This monitoring output returns whether a clear fault is still pending (true) or was processed (false).
    # clear_fault_is_pending: PDO[bool] = PDOField(
    #     alias="clearFaultIsPending",
    # )

    # # Enable fault user callback
    # enable_fault_out: bool = Field(
    #     alias="enableFaultOut",
    # )

    # # Overcurrent status of the Measurement ADC.
    # error_overcurrent: PDO[bool] = PDOField(
    #     alias="error_overcurrent",
    # )

    # @computed_field(alias="enableFaultOut_DU")  # type: ignore[misc]
    # @property
    # def enable_fault_out_DU(self) -> bool:
    #     return self.enable_fault_out

    # Fault out callback string
    fault_out: str = Field(
        alias="faultOut",
        default="mAdcUsrFaultCallback",
        component_config_meta={  # remove if fixed
            "generate_pattern": "configDefine",
            "symbol_name": "CFG_FAULT_OUT",
        },
    )  # fault out user callback

    @computed_field(alias="faultOut_DU")  # type: ignore[misc]
    @property
    def fault_out_DU(self) -> str:
        return self.fault_out
