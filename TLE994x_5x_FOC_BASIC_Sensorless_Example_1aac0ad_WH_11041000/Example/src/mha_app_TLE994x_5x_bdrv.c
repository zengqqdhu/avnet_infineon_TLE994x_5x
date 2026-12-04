/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "mha_app_tle994x_5x_bdrv.h"
#include "stdint.h"
#include "ifx_bdrv.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Mask for unveiling the overcurrent, overvoltage and undervoltage status-bits within the BDRV_STS register */
#define MHA_APP_TLE994X_5X_STS_UMASK_OC_OV_UV_FAULTS                                         \
        ((uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS1 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS1 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS2 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS2 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS3 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS3 | \
         (uint32_t)IFX_BDRV_EVENT_VSCP_UNDER_VOLT | (uint32_t)IFX_BDRV_EVENT_VSCP_OVER_VOLT |                  \
         (uint32_t)IFX_BDRV_EVENT_VCPH_UNDER_VOLT_VSCP)

/* Mask for unveiling the overcurrent status-bits within the BDRV_STS register */
#define MHA_APP_TLE994X_5X_STS_UMASK_OC_FAULT                                                \
        ((uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS1 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS1 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS2 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS2 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS3 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS3)

/* Mask for unveiling the overvoltage status-bit (VSCP) within the BDRV_STS register */
#define MHA_APP_TLE994X_5X_STS_UMASK_OV_FAULT (uint32_t)(IFX_BDRV_EVENT_VSCP_OVER_VOLT)

/* Mask for unveiling the undervoltage status-bits (VSCP and VCPH) within the BDRV_STS register */
#define MHA_APP_TLE994X_5X_STS_UMASK_UV_FAULT \
        ((uint32_t)IFX_BDRV_EVENT_VSCP_UNDER_VOLT |             \
         (uint32_t)IFX_BDRV_EVENT_VCPH_UNDER_VOLT_VSCP)

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
static uint32_t mha_app_tle994x_5x_bdrv_readFaults(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
bool mha_app_tle994x_5x_bdrv_isOcErrorActive(void)
{
    bool     errorActive = false;

    /* local copy of the BDRV_STS Register */
    /* read all status bits for OC, OV, UV from BDRV Interrupt Status register */
    uint32_t regBdrvSts        = mha_app_tle994x_5x_bdrv_readFaults();
    uint32_t overcurrentStatus = (regBdrvSts & MHA_APP_TLE994X_5X_STS_UMASK_OC_FAULT);

    if (overcurrentStatus != 0)
    {
        errorActive = true;
    }

    return errorActive;
}


bool mha_app_tle994x_5x_bdrv_isOvErrorActive(void)
{
    bool     errorActive = false;

    /* local copy of the BDRV_STS Register */
    /* read all status bits for OC, OV, UV from BDRV Interrupt Status register */
    uint32_t regBdrvSts        = mha_app_tle994x_5x_bdrv_readFaults();
    uint32_t overvoltageStatus = (regBdrvSts & MHA_APP_TLE994X_5X_STS_UMASK_OV_FAULT);

    if (overvoltageStatus != 0)
    {
        errorActive = true;
    }

    return errorActive;
}


bool mha_app_tle994x_5x_bdrv_isUvErrorActive(void)
{
    bool     errorActive = false;

    /* local copy of the BDRV_STS Register */
    /* read all status bits for OC, OV, UV from BDRV Interrupt Status register */
    uint32_t regBdrvSts         = mha_app_tle994x_5x_bdrv_readFaults();
    uint32_t undervoltageStatus = (regBdrvSts & MHA_APP_TLE994X_5X_STS_UMASK_UV_FAULT);

    if (undervoltageStatus != 0)
    {
        errorActive = true;
    }

    return errorActive;
}


void mha_app_tle994x_5x_bdrv_resetErrors(void)
{
    /* Clear all hardware faults */

    /* TODO: Improve this code to clear the faults
     * Direct write access to register is done instead of using PDL interface 'ifx_bdrv_event_status_clr()'
     * as several events have to be cleared at once:
     *  -> clearing more than 1 event at the same time is not supported by the PDL interface
     *  -> performing several calls of PDL interface sequentially is not efficient */
    BDRV->STSC.reg = MHA_APP_TLE994X_5X_STS_UMASK_OC_OV_UV_FAULTS;
}


static uint32_t mha_app_tle994x_5x_bdrv_readFaults(void)
{
    /* TODO: Improve this code to read the faults
     * Direct read access to register is done instead of using PDL interface 'ifx_bdrv_event_status_get()'
     * as several events have to be read at once:
     *  -> reading more than 1 event at the same time is not supported by the PDL interface
     *  -> performing several calls of PDL interface sequentially is not efficient */
    return BDRV->STS.reg & MHA_APP_TLE994X_5X_STS_UMASK_OC_OV_UV_FAULTS;
}
