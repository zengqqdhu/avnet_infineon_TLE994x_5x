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
#include "mha_app_tle994x_5x_csa.h"
#include "stdint.h"

/* SDK */
#include "ifx_csa.h"
#include "ifx_pdl_extension.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
bool mha_app_tle994x_5x_csa_isOcErrorActive(void)
{
    bool csaOcErrorActive;

    /* Only check or clear faults if CSA overcurrent handling is enabled. Otherwise, return false. */
    if (ifx_fsu_csa_oc_impact_get(FSU) == FSU_CTRL_CSAOCEN_DISABLED)
    {
        csaOcErrorActive = false;
    }
    else
    {
        /* Local copy of the CSA status register */
        uint32_t statusRegister = CSA->STS.reg;

        if ((statusRegister & IFX_CSA_STS_OC_MSK) > 0)
        {
            csaOcErrorActive = true;
        }
        else
        {
            csaOcErrorActive = false;
        }
    }

    return csaOcErrorActive;
}


void mha_app_tle994x_5x_csa_resetOcError(void)
{
    /* Clear the overcurrent event status bit  */
    ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_OVER_CURR);
}


void mha_app_tle994x_5x_csa_resetOcErrorAfterBist(void)
{
    //TODO: Is it necessary to reset the CSA interrupt status after BIST? Maybe one function for OC reset is enough.

    /* During the BIST an artificial overcurrent event is generated which sets the flag
     * CSA.STS. This flag must be cleared by software. (Safety Manual, Rev. 0.01, 2024-12-09, Section 2.5) */
    ifx_csa_intr_status_clr(CSA, IFX_CSA_INTR_OVER_CURR);
    ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_OVER_CURR);
}


bool mha_app_tle994x_5x_csa_isBistErrorActive(void)
{
    bool csaBistErrorActive;

    if (ifx_csa_event_status_get(CSA, IFX_CSA_EVENT_BIST_FAIL) == IFX_CSA_EVENT_STATUS_OCCURRED)
    {
        csaBistErrorActive = true;
    }
    else
    {
        csaBistErrorActive = false;
    }

    return csaBistErrorActive;
}


bool mha_app_tle994x_5x_csa_executeBist(void)
{
    bool successfulBist = true;

    /* Clear the BIST failure flag */
    ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_BIST_FAIL);

    /* Disable the CSA module */
    ifx_csa_dis(CSA);

    /* Enable the CSA module (this way the BIST starts automatically) */
    ifx_csa_en(CSA);

    /* Wait for the BIST to finish */
    while (ifx_csa_bist_is_done(CSA) == false)
    {
        /* If the BIST fails, exit the while loop */
        if (ifx_csa_event_status_get(CSA, IFX_CSA_EVENT_BIST_FAIL) == IFX_CSA_EVENT_STATUS_OCCURRED)
        {
            successfulBist = false;
            break;
        }
    }

    return successfulBist;
}
