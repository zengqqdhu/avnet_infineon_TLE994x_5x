"""Module defining application base values."""

import math

from component_config.cxml import cxml_dataclass
from pydantic import Field, computed_field


@cxml_dataclass
class BaseValues:
    """Application base values."""

    # System base voltage
    base_voltage: float = Field(
        alias="baseVoltage",
        ge=0.001,
        le=1000.0,
    )  # in V

    @computed_field(alias="baseVoltage_DU")  # type: ignore[misc]
    @property
    def base_voltage_du(self) -> float:
        return self.base_voltage

    # System base current
    base_current: float = Field(
        alias="baseCurrent",
        ge=0.001,
        le=1000.0,
    )  # in A

    @computed_field(alias="baseCurrent_DU")  # type: ignore[misc]
    @property
    def base_current_du(self) -> float:
        return self.base_current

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

    # This configures the pole pairs.
    pole_pairs: int = Field(
        alias="polePairs",
        ge=1,
        le=50,
    )

    @computed_field(alias="polePairs_DU")  # type: ignore[misc]
    @property
    def pole_pairs_du(self) -> int:
        return self.pole_pairs

    # This configures the motor phase resistance value. Calculated:
    @computed_field(alias="baseResistance")  # type: ignore[misc]
    @property
    def base_resistance(self) -> float:
        """System base resistance in Ohm.

        Returns
        -------
            float: base resistance in Ohm

        """
        return self.base_voltage / self.base_current

    @computed_field(alias="baseResistance_DU")  # type: ignore[misc]
    @property
    def base_resistance_du(self) -> float:
        return self.base_resistance

    # Calculated:
    @computed_field(alias="baseInductance")  # type: ignore[misc]
    @property
    def base_inductance(self) -> float:
        """Base inductance in mH.

        Returns
        -------
            float: base inductance in mH

        """
        return self.base_voltage * self.base_time / self.base_current

    @computed_field(alias="baseInductance_DU")  # type: ignore[misc]
    @property
    def base_inductance_du(self) -> float:
        return self.base_inductance

    @computed_field(alias="baseFlux")  # type: ignore[misc]
    @property
    def base_flux(self) -> float:
        """Base flux in mWb.

        Returns
        -------
            float: base flux in mWb

        """
        return self.base_voltage * self.base_time

    @computed_field(alias="baseFlux_DU")  # type: ignore[misc]
    @property
    def base_flux_du(self) -> float:
        return self.base_flux

    @computed_field(alias="baseMechTorque")  # type: ignore[misc]
    @property
    def base_mech_torque(self) -> float:
        """Base mechanical torque in Nm.

        Returns
        -------
            float: base mechanical torque in Nm

        """
        return self.base_power / (self.base_mech_speed * math.pi / 30)

    @computed_field(alias="baseMechTorque_DU")  # type: ignore[misc]
    @property
    def base_mech_torque_du(self) -> float:
        return self.base_mech_torque

    @computed_field(alias="baseElecSpeed")  # type: ignore[misc]
    @property
    def base_elec_speed(self) -> int:
        """Base electrical speed in rad/s.

        Returns
        -------
            int: base electrical speed in rad/s

        """
        return math.floor(self.base_mech_speed * self.pole_pairs * math.pi / 30)

    @computed_field(alias="baseElecSpeed_DU")  # type: ignore[misc]
    @property
    def base_elec_speed_du(self) -> int:
        return self.base_elec_speed

    @computed_field(alias="baseTime")  # type: ignore[misc]
    @property
    def base_time(self) -> float:
        """Base time in ms.

        Returns
        -------
            float: base time in ms

        """
        return 1.0 / self.base_elec_speed * 1000.0

    @computed_field(alias="baseTime_DU")  # type: ignore[misc]
    @property
    def base_time_du(self) -> float:
        return self.base_time

    @computed_field(alias="basePower")  # type: ignore[misc]
    @property
    def base_power(self) -> float:
        """Base power in W.

        Returns
        -------
            float: base power in W

        """
        return 3 / 2 * self.base_current * self.base_voltage

    @computed_field(alias="basePower_DU")  # type: ignore[misc]
    @property
    def base_power_du(self) -> float:
        return self.base_power

    @computed_field(alias="baseInertia")  # type: ignore[misc]
    @property
    def base_inertia(self) -> float:
        """Base inertia in kgmm^2.

        Returns
        -------
            float: base inertia in kgmm^2

        """
        return (
            1e6
            * self.base_mech_torque
            * (self.base_time / 1000)
            / (self.base_mech_speed * math.pi / 30)
        )

    @computed_field(alias="baseInertia_DU")  # type: ignore[misc]
    @property
    def base_inertia_du(self) -> float:
        return self.base_inertia

    @computed_field(alias="baseFrictionConstant")  # type: ignore[misc]
    @property
    def base_friction_constant(self) -> float:
        """Base friction constant in Nms.

        Returns
        -------
            float: base friction constant in Nms

        """
        return self.base_mech_torque / (self.base_mech_speed * math.pi / 30)

    @computed_field(alias="baseFrictionConstant_DU")  # type: ignore[misc]
    @property
    def base_friction_constant_du(self) -> float:
        return self.base_friction_constant
