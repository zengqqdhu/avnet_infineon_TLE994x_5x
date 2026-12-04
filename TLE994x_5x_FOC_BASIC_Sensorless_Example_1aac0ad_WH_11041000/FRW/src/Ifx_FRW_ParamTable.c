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

#include <string.h> /* for memcpy */
#include "Ifx_FRW_ParamTable.h"
#include "Ifx_FRW_ParamFloat.h"
#include "Ifx_FRW_ParamInt.h"
#include "Ifx_FRW_ParamTable_Cfg.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Macros to define the component ID */
#define IFX_FRW_PARAMTABLE_COMPONENTID_SOURCEID     ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_FRW_PARAMTABLE_COMPONENTID_LIBRARYID    ((uint16_t) Ifx_ComponentID_LibraryID_framework)
#define IFX_FRW_PARAMTABLE_COMPONENTID_MODULEID     (0U)
#define IFX_FRW_PARAMTABLE_COMPONENTID_COMPONENTID1 (0U)
#define IFX_FRW_PARAMTABLE_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_FRW_PARAMTABLE_COMPONENTVERSION_MAJOR   (1U)
#define IFX_FRW_PARAMTABLE_COMPONENTVERSION_MINOR   (2U)
#define IFX_FRW_PARAMTABLE_COMPONENTVERSION_PATCH   (0U)
#define IFX_FRW_PARAMTABLE_COMPONENTVERSION_T       (4U)
#define IFX_FRW_PARAMTABLE_COMPONENTVERSION_REV     (0U)

/* Component ID */
const Ifx_ComponentID      Ifx_FRW_paramTable_componentID = {
    .sourceID     = IFX_FRW_PARAMTABLE_COMPONENTID_SOURCEID,
    .libraryID    = IFX_FRW_PARAMTABLE_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_FRW_PARAMTABLE_COMPONENTID_MODULEID,
    .componentID1 = IFX_FRW_PARAMTABLE_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_FRW_PARAMTABLE_COMPONENTID_COMPONENTID2,
};

/* Component Version */
const Ifx_ComponentVersion Ifx_FRW_paramTable_componentVersion = {
    .major = IFX_FRW_PARAMTABLE_COMPONENTVERSION_MAJOR,
    .minor = IFX_FRW_PARAMTABLE_COMPONENTVERSION_MINOR,
    .patch = IFX_FRW_PARAMTABLE_COMPONENTVERSION_PATCH,
    .t     = IFX_FRW_PARAMTABLE_COMPONENTVERSION_T,
    .rev   = IFX_FRW_PARAMTABLE_COMPONENTVERSION_REV
};
/* *INDENT-ON* */
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/

/**
 * \brief Extracts the 16bit parameter index from the 24bit target index
 **/
static uint16_t Ifx_FRW_ParamTable_paramIndex(uint32_t const targetIdx);

/**
 * \brief Extracts the 8bit subindex from the 24bit target index
 **/
static uint8_t Ifx_FRW_ParamTable_getSubIndex(uint32_t const targetIdx);

/**
 * \brief Searches the paramEntry pointer with the target index  and stores it in paramEntry pointer.
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamTable_searchParamTable(
    int16_t                        lowLimit,
    int16_t                        highLimit,
    uint16_t                       targetIndex,
    Ifx_FRW_ParamTable_paramEntry *pEntry);

/**
 * \brief Check if the subIndex exceeds maxSubIndex of paramEntry
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamTable_checkSubIndex(uint8_t subIndex, uint8_t maxSubIndex);

/**
 * \brief Get the parameter table entry which is addressed by the target index.
 */
static Ifx_ParamTable_Result Ifx_FRW_ParamTable_getTableEntry(
    uint32_t                       targetIndex,
    Ifx_FRW_ParamTable_paramEntry *pEntry);

/**
 * \brief Check write access to the parameter table entry.
 */
static Ifx_ParamTable_Result Ifx_FRW_ParamTable_checkWriteAccess(
    Ifx_ParamTable_Result          actResponseCode,
    bool                           motorRunning,
    Ifx_FRW_ParamTable_paramEntry *pEntry);

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
Ifx_ParamTable_Result Ifx_FRW_ParamTable_readParam(uint32_t targetIndex, uint8_t *outputBuffer)
{
    Ifx_ParamTable_Result         responseCode = Ifx_ParamTable_Result_NoError;
    Ifx_FRW_ParamTable_paramEntry paramEntry;
    int64_t                       valueTU;
    uint8_t                       subIndex = Ifx_FRW_ParamTable_getSubIndex(targetIndex);

    /* Set outputBuffer to zero */
    memset(outputBuffer, 0, IFX_FRW_PARAMTABLE_MAX_NUMBYTES * sizeof(outputBuffer[0]));

    /* Get the parameter table entry at the named target index */
    responseCode = Ifx_FRW_ParamTable_getTableEntry(targetIndex, &paramEntry);

    if (paramEntry.bits.isFloat == true)
    {
        if (responseCode == Ifx_ParamTable_Result_NoError)
        {
            uint32_t floatResult;
            responseCode = Ifx_FRW_ParamFloat_read(paramEntry, subIndex, &floatResult);
            valueTU      = (int64_t)floatResult;
        }
    }
    else
    {
        if (responseCode == Ifx_ParamTable_Result_NoError)
        {
            responseCode = Ifx_FRW_ParamInt_read(paramEntry, subIndex, &valueTU);
        }
    }

    /* Store valueTU in outputBuffer. Use byte wise copy cause outputBuffer might not be DWord aligned. */
    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        if ((paramEntry.bits.sizeTU == 2)
            || (paramEntry.bits.sizeTU > 3))
        {
            responseCode = Ifx_ParamTable_Result_InvalidAttribute;
        }
        else
        {
            uint8_t bytes = paramEntry.bits.sizeTU + 1U;
            memcpy((void *)outputBuffer, (void *)&valueTU, bytes);
        }
    }

    return responseCode;
}


static uint16_t Ifx_FRW_ParamTable_paramIndex(uint32_t const targetIdx)
{
    return (uint16_t)(((targetIdx) >> 8u) & 0xFFFFu);
}


static uint8_t Ifx_FRW_ParamTable_getSubIndex(uint32_t const targetIdx)
{
    return (uint8_t)(targetIdx & 0xFFu);
}


static Ifx_ParamTable_Result Ifx_FRW_ParamTable_searchParamTable(
    int16_t                        lowLimit,
    int16_t                        highLimit,
    uint16_t                       targetIndex,
    Ifx_FRW_ParamTable_paramEntry *pEntry)
{
    int16_t               mid          = 0;
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NotExist;

    while (lowLimit <= highLimit)
    {
        mid = lowLimit + (highLimit - lowLimit) / 2;

        if (Ifx_FRW_ParamTable_Table[mid].index == targetIndex)
        {
            responseCode = Ifx_ParamTable_Result_NoError;
            *pEntry      = Ifx_FRW_ParamTable_Table[mid];
            break;
        }
        else
        {
            if (Ifx_FRW_ParamTable_Table[mid].index < targetIndex)
            {
                lowLimit = mid + 1;
            }
            else
            {
                highLimit = mid - 1;
            }
        }
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamTable_checkSubIndex(uint8_t subIndex, uint8_t maxSubIndex)
{
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;

    if (subIndex > maxSubIndex)
    {
        responseCode = Ifx_ParamTable_Result_SubUnknown;
    }
    else
    {
        /* nothing todo */
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamTable_getTableEntry(
    uint32_t                       targetIndex,
    Ifx_FRW_ParamTable_paramEntry *pEntry)
{
    Ifx_ParamTable_Result responseCode;
    uint16_t              paramIndex = Ifx_FRW_ParamTable_paramIndex(targetIndex);
    uint8_t               subIndex   = Ifx_FRW_ParamTable_getSubIndex(targetIndex);

    /* Get entry from paramTable by binary search */
    responseCode = Ifx_FRW_ParamTable_searchParamTable(0, IFX_FRW_PARAMTABLE_NUMPARAM - 1, paramIndex, pEntry);

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        responseCode = Ifx_FRW_ParamTable_checkSubIndex(subIndex, pEntry->maxSubIndex);
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamTable_checkWriteAccess(
    Ifx_ParamTable_Result          actResponseCode,
    bool                           motorRunning,
    Ifx_FRW_ParamTable_paramEntry *pEntry)
{
    Ifx_ParamTable_Result responseCode = actResponseCode;

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        if (pEntry->bits.writeAccess == false)
        {
            responseCode = Ifx_ParamTable_Result_ReadOnly;
        }
        else if ((motorRunning == true)
                 && (pEntry->bits.changeWhileMotorRunning == false))
        {
            responseCode = Ifx_ParamTable_Result_UnsupportedAccess;
        }
        else
        {
            /* access ok */
        }
    }
    else
    {
        /* we keep potential errors from before */
    }

    return responseCode;
}


Ifx_ParamTable_Result Ifx_FRW_ParamTable_writeParam(uint32_t targetIndex, uint8_t *inputBuffer, bool motorRunning)
{
    Ifx_ParamTable_Result         responseCode;
    Ifx_FRW_ParamTable_paramEntry paramEntry;
    uint8_t                       subIndex = Ifx_FRW_ParamTable_getSubIndex(targetIndex);

    /* Get the parameter table entry at the named target index */
    responseCode = Ifx_FRW_ParamTable_getTableEntry(targetIndex, &paramEntry);

    /* Check write access */
    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        responseCode = Ifx_FRW_ParamTable_checkWriteAccess(responseCode, motorRunning, &paramEntry);
    }

    /* Perform write operation */
    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        if (paramEntry.bits.isFloat == true)
        {
            responseCode = Ifx_FRW_ParamFloat_write(paramEntry, subIndex, inputBuffer);
        }
        else
        {
            responseCode = Ifx_FRW_ParamInt_write(paramEntry, subIndex, inputBuffer);
        }
    }
    else
    {
        /* keep error from before */
    }

    return responseCode;
}


uint8_t Ifx_FRW_ParamTable_getParamSize(uint32_t targetIndex)
{
    uint8_t                       retVal;
    uint16_t                      paramIndex = Ifx_FRW_ParamTable_paramIndex(targetIndex);
    Ifx_FRW_ParamTable_paramEntry paramEntry;
    Ifx_ParamTable_Result         responseCode;

    /* Get entry from paramTable by binary search */
    responseCode = Ifx_FRW_ParamTable_searchParamTable(0, IFX_FRW_PARAMTABLE_NUMPARAM - 1, paramIndex, &paramEntry);

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        retVal = paramEntry.bits.sizeTU + 1u;
    }
    else
    {
        retVal = 1u;
    }

    return retVal;
}
