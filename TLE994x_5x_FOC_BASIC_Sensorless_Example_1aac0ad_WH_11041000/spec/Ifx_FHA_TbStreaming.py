########################################################################################################################
##
## Copyright (c) Infineon Technologies AG
## All rights reserved.
##
########################################################################################################################

from __future__ import annotations

from component_config.cxml import PDO, PDOField, cxml_dataclass


@cxml_dataclass
class Ifx_FHA_TbStreaming:  # noqa: N801
    """Ifx_FHA_TbStreaming component configuration."""

    # Array of pointers that can be changed to send selected SPI data
    tx_pointers: PDO[list[int]] = PDOField(
        alias="txPointers",
    )
