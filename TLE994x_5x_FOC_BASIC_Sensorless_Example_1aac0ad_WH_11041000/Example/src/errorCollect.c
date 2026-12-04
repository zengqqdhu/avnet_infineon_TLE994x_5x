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
#include "errorCollect.h"
#include "ifx_pdl.h"
#include "mha_app_tle994x_5x_bdrv.h"
#include "mha_app_tle994x_5x_ccu7.h"
#include "mha_app_tle994x_5x_csa.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define ERROR_COLLECT_BIST_MAX_RETRIES (3U)

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/* General functions for collect and clear errors */
static bool collectBdrvErrors(ErrorCollection *self);
static void resetBdrvFaults(ErrorCollection *self);
static bool collectCcu7Errors(ErrorCollection *self);
static void resetCcu7Faults(ErrorCollection *self);
static bool collectCsaErrors(ErrorCollection *self);
static void resetCsaFaults(ErrorCollection *self);

/* Specific functions for BIST and FSU handling */
static void executeCsaBist(void);
static void releaseSafeShutdown(void);
static void clearFailSafeOvercurrentFlags(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void errorCollectInit(ErrorCollection *self)
{
    /* configure CCU7 error handling */
    //ToDo: Move to main init?
    mha_app_tle994x_5x_ccu7_init();

    /* Initialize BDRV faults */
    resetBdrvFaults(self);

    /* Initialize CCU7 faults */
    resetCcu7Faults(self);

    /* Initialize CSA faults */
    resetCsaFaults(self);
}


void errorCollectUpdate(ErrorCollection *self)
{
    bool bdrvErrorActive;
    bool ccu7ErrorActive;
    bool csaErrorActive;
    bdrvErrorActive = collectBdrvErrors(self);
    ccu7ErrorActive = collectCcu7Errors(self);
    csaErrorActive  = collectCsaErrors(self);

    if (bdrvErrorActive
        || ccu7ErrorActive
        || csaErrorActive)
    {
        self->errorActive = true;
    }
}


bool errorCollectIsErrorActive(ErrorCollection *self)
{
    return self->errorActive;
}


void errorCollectResetErrors(ErrorCollection *self)
{
    resetBdrvFaults(self);
    resetCcu7Faults(self);
    self->errorActive = false;
}


static bool collectBdrvErrors(ErrorCollection *self)
{
    bool errorActive = false;

    if (mha_app_tle994x_5x_bdrv_isOcErrorActive())
    {
        self->bdrv.faultOverCurrent = true;
        errorActive                 = true;
    }

    if (mha_app_tle994x_5x_bdrv_isOvErrorActive())
    {
        self->bdrv.faultOverVoltage = true;
        errorActive                 = true;
    }

    if (mha_app_tle994x_5x_bdrv_isUvErrorActive())
    {
        self->bdrv.faultUnderVoltage = true;
        errorActive                  = true;
    }

    return errorActive;
}


static void resetBdrvFaults(ErrorCollection *self)
{
    self->bdrv.faultOverCurrent  = false;
    self->bdrv.faultOverVoltage  = false;
    self->bdrv.faultUnderVoltage = false;
    mha_app_tle994x_5x_bdrv_resetErrors();
}


static bool collectCcu7Errors(ErrorCollection *self)
{
    bool errorActive = false;

    if (mha_app_tle994x_5x_ccu7_isTrapErrorActive())
    {
        self->ccu7.faultTrap = true;
        errorActive          = true;
    }

    return errorActive;
}


static void resetCcu7Faults(ErrorCollection *self)
{
    self->ccu7.faultTrap = false;

    /* Clear the trap flag */
    mha_app_tle994x_5x_ccu7_resetTrapError();
}


static bool collectCsaErrors(ErrorCollection *self)
{
    bool errorActive = false;

    if (mha_app_tle994x_5x_csa_isOcErrorActive())
    {
        self->csa.faultOverCurrent = true;
        errorActive                = true;
    }

    if (mha_app_tle994x_5x_csa_isBistErrorActive())
    {
        self->csa.faultBist = true;
        errorActive         = true;
    }

    return errorActive;
}


static void resetCsaFaults(ErrorCollection *self)
{
    self->csa.faultOverCurrent = false;
    mha_app_tle994x_5x_csa_resetOcError();

    if (self->csa.faultBist == true)
    {
        /* Execute CSA BIST again to clear the BIST error */
        executeCsaBist();

        /* clear local error flag after BIST is finished */
        self->csa.faultBist = false;
    }
}


static void executeCsaBist(void)
{
    bool successfulBist = false;

    for (uint16_t i = 0U; i < ERROR_COLLECT_BIST_MAX_RETRIES; i++)
    {
        successfulBist = mha_app_tle994x_5x_csa_executeBist();
        mha_app_tle994x_5x_csa_resetOcErrorAfterBist();

        if (successfulBist)
        {
            break;
        }
    }

    if (successfulBist)
    {
        releaseSafeShutdown();
    }
}


static void releaseSafeShutdown(void)
{
    clearFailSafeOvercurrentFlags();

    /* TODO proper error handling: all bits of fail safe unit should be cleared, after ensuring that all causing
     * conditions are gone. */
}


static void clearFailSafeOvercurrentFlags(void)
{
    /* According to the User Manual (section 5.5.5, Rev. 0.03 2024-11-06), for the safe release shutdown the following
     * actions are needed. */
    /* Clear the trigger event status bit of STSC register (at the moment only the overcurrent event is handled). TODO:
     * use the pdl function ifx_fsu_error_status_clr_all instead, to clear all the errors once the trigger condition has
     * disappeared. */
    mha_app_tle994x_5x_csa_resetOcError();

    /* Clear the safe shutdown status bits of SOSC register */
    //ToDo: FSU abstraction
    ifx_fsu_fail_safe_status_clr_all(FSU);
}
