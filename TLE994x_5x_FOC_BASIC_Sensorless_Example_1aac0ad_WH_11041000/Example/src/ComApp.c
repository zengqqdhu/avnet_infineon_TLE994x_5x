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
#include "ComApp.h"
#include "Ifx_FRW_ParamTable.h"
#include "Ifx_FRW_ParamTable_Cfg.h"
#include "Ifx_MS_SimpleAsFOC.h"
#include "Ifx_MS_SimpleAsFOC_Cfg.h"
// #include "Ifx_MS_FocSolution_F16_Cfg.h"
#include <stdint.h>
#include "Ifx_CHA_DTI_TLE994x_5x.h"
#include "ident.h"
// #include "MctrlExample.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
extern Ifx_MS_SimpleAsFOC g_foc;

/**
 * \brief Function to reset timeout counter
 */
static void ComApp_resetTimeout(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
static uint32_t   g_timeoutCounter           = 0;
static uint32_t   g_comTimeout               = 10000000UL; /*10 secondns in us */
static bool       g_firstPackageReceived     = false;
volatile uint32_t main_fastProcessTimer_50us = 0;

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
typedef union _Updesc_BitConvertBuffer
{
    bool     boolValue;
    uint8_t  uint8Value;
    uint16_t uint16Value;
    int16_t  int16Value;
    uint32_t uint32Value;
    int32_t  int32Value;
    int32_t  fractQ32_15Value;
} pdesc_BitConvertBuffer;

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void ComApp_init(void)
{
    Ifx_CHA_DTI_init();
}


void ComApp_executeTaskSlow(void)
{
    Ifx_CHA_DTI_process();
}


/* get function called by DTI sdoservice for parameter requests */
PARH_Errors PARH_get(uint32_t index, uint16_t num_bytes, void *result)
{
    (void)num_bytes;
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;

    switch (index)
    {
        /* catch imageID request */
        case 0x000000u:
            *(uint32_t *)result = id_imageID;
            responseCode        = Ifx_ParamTable_Result_NoError;
            break;

        /* catch major version request */
        case 0x000100u:
            *(uint16_t *)result = id_exampleProjectVersion.major;
            responseCode        = Ifx_ParamTable_Result_NoError;
            break;

        /* catch minor version request */
        case 0x000200u:
            *(uint16_t *)result = id_exampleProjectVersion.minor;
            responseCode        = Ifx_ParamTable_Result_NoError;
            break;

        default:
            responseCode = Ifx_FRW_ParamTable_readParam(index, result);
            break;
    }

    ComApp_resetTimeout();
    g_firstPackageReceived = true;

    return (PARH_Errors)responseCode;
}


static void ComApp_resetTimeout(void)
{
    g_timeoutCounter = 0;
}


/* set function called by DTI sdoservice for parameter requests */
PARH_Errors PARH_set(uint32_t index, uint16_t num_bytes, void *value)
{
    (void)num_bytes;
    ComApp_resetTimeout();
    g_firstPackageReceived = true;
    const bool motorIsRunning = Ifx_MS_SimpleAsFOC_isMotorRunning(&g_foc);

    return (PARH_Errors)Ifx_FRW_ParamTable_writeParam(index, value, motorIsRunning);
}


/* Function dummy since only expedited transfer is supported */
PARH_Errors PARH_paramAddress(uint32_t index, void **pointer)
{
    (void)index;
    (void)pointer;

    return PARH_Errors_No_Error;
}


uint32_t PARH_paramMaxNumberBytes(uint32_t index)
{
    uint8_t retVal;

    switch (index)
    {
        case 0x000000:
            retVal = 4u;
            break;

        case 0x000100:
            retVal = 2u;
            break;

        case 0x000200:
            retVal = 2u;
            break;

        default:
            retVal = Ifx_FRW_ParamTable_getParamSize(index);
            break;
    }

    return retVal;
}


void ComApp_executeTaskPwm(void)
{
    main_fastProcessTimer_50us++;

    /*For Baudrate 115200Baud. Polling UART for next byte. Safe polling rate 50us should be used to poll two times in
     * one UART frame time of 86.8us. */
    Ifx_CHA_DTI_TLE994x_5x_getByteFromUART();
}


void ComApp_executeTaskFast(void)
{
    Ifx_CHA_DTI_TLE994x_5x_sendByteToUART();
}


uint32_t getRuntimeCounter()
{
    return main_fastProcessTimer_50us;
}


void ComApp_executeTaskMid(void)
{
    /* Check if the communication has been lost for 1 second */
    if (g_timeoutCounter < g_comTimeout)
    {
        if (g_firstPackageReceived == true)
        {
            g_timeoutCounter += IFX_MS_SIMPLEASFOC_CFG_SPEED_LOOP_PERIOD_US;
        }
    }
    else
    {}
}


bool ComApp_getComTimeout(void)
{
    if ((g_comTimeout > 0)
        && (g_timeoutCounter >= g_comTimeout))
    {
        return true;
    }
    else
    {
        return false;
    }
}
