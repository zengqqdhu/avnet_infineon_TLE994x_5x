########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

import math
from enum import IntEnum

from component_config.cxml import PDO, PDOField, cxml_dataclass
from component_config_util.qformat import Q15, Q15_MAX_FLOAT
from pydantic import Field, computed_field


class CartesianToPolarTableSize(IntEnum):
    """Cartesian to Polar table size."""

    EightBits = 8
    TenBits = 10
    TwelveBits = 12


class StatusState(IntEnum):
    """State machine state of the BEMF signal converter."""

    Init = 0
    Off = 1
    WaitUntilOneRotation = 2
    InitializeAngleEstimation = 3
    ContinuousEstimation = 4


MICROSEC2SEC = 1000000.0


@cxml_dataclass
class Ifx_Math_BEMFSigConverter_F16:  # noqa: N801
    """Ifx_Math_BEMFSigConverter_F16 class."""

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

    @computed_field(alias="baseElecSpeedRotPerUs")
    @property
    def base_elec_speed_rpus(self) -> float:
        return self.base_elec_speed / (2 * math.pi * MICROSEC2SEC)

    @computed_field(alias="baseElecSpeedRotPerUs_TU")
    @property
    def base_elec_speed_rpus_TU(self) -> float:
        return self.base_elec_speed_rpus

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

    # Lower limit for the speed which is used to calculate the
    # BEMFVoltageAmplitude. This is a protection to have a minimum voltage
    # amplitude which stabilizes the flux estimator output angle at very low
    # speed. Otherwise the flux estimator speed could drift away.
    standstill_threshold_speed: int = Field(
        alias="standstillThresholdSpeed",
        ge=0,
        le_dyn=lambda p: math.floor(Q15_MAX_FLOAT * (p["base_mech_speed"])),
    )  # in rpm

    @computed_field(alias="standstillThresholdSpeed_DU")  # type: ignore[misc]
    @property
    def standstill_threshold_speed_DU(self) -> int:
        return Q15(self.standstill_threshold_speed / self.base_mech_speed).stored_integer

    bemf_sig_converter_sampling_time: int = Field(
        alias="bemfSigConverterSamplingTime",
        ge=0,
        le=32767,
    )  # in us

    @computed_field(alias="bemfSigConverterSamplingTime_DU")  # type: ignore[misc]
    @property
    def bemf_sig_converter_sampling_time_DU(self) -> int:
        """Period in which the BEMF Signal Converter is executed."""
        return self.bemf_sig_converter_sampling_time

    ############################

    stabilization_sector_changes: int = Field(
        alias="stabilizationSectorChanges",
        ge=0,
        le=255,
    )

    @computed_field(alias="stabilizationSectorChanges_DU")  # type: ignore[misc]
    @property
    def stabilization_sector_changes_DU(self) -> int:
        return self.stabilization_sector_changes

    # State machine state of the BEMF signal converter
    state: PDO[StatusState] = PDOField(
        alias="state",
    )
