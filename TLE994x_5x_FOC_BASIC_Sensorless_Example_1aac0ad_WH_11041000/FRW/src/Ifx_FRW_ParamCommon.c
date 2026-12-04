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
#include "Ifx_FRW_ParamCommon.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
Ifx_ParamTable_Result Ifx_FRW_ParamCommon_calculateAddressFromSubIndex(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint16_t                      subIndex,
    void                        **address)
{
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;

    if (subIndex == 0)
    {
        /* According to CIA subIndex 0 shall return the array size.
         * Requesting the address of subIndex 0 is therefore not allowed.
         */
        responseCode = Ifx_ParamTable_Result_UnsupportedAccess;
    }
    else
    {
        subIndex -= 1;

        /* Calculate the address of the requested array element. */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                *address = (void *)((uint8_t *)paramEntry.address + subIndex);
                break;

            case 1:
                *address = (void *)((uint16_t *)paramEntry.address + subIndex);
                break;

            case 3:
                *address = (void *)((uint32_t *)paramEntry.address + subIndex);
                break;

            default:
                responseCode = Ifx_ParamTable_Result_InvalidAttribute;
                break;
        }
    }

    return responseCode;
}
