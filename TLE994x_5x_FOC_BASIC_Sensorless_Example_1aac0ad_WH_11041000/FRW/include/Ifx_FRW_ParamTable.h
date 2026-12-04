/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/**
 * \file Ifx_FRW_ParamTable.h
 * \brief Handles read and write access to data objects (parameters, PDOs, ...)
 */

#ifndef IFX_FRW_PARAMTABLE_H
#define IFX_FRW_PARAMTABLE_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "Ifx_MCLTypes.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define IFX_FRW_PARAMTABLE_MAX_NUMBYTES 4u

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/* Generic function pointer type */
typedef void (*functionPointer)(void);

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
typedef enum Ifx_FRW_ParamTable_ParamType
{
    ParamType_Number = 0, ParamType_Bitfield = 1, ParamType_Enum = 2,
} Ifx_FRW_ParamTable_ParamType;

/* *INDENT-OFF* */
/** Result codes used by parameter handling functions. They provide information why
 * a dynamic parameter read or write request was aborted.
 * Notes:
   1. Parameter handling result codes map to CiA301 SDO abort codes (see DTI sdoService.h)
   2. The set function result codes (enum Ifx_Result) can be directly converted in 
   this longer result code enum.
 */
typedef enum Ifx_ParamTable_Result
{
    Ifx_ParamTable_Result_NoError            = 0,  /**< 0x00000000, No abort */
    Ifx_ParamTable_Result_InvalidValue       = 1,  /**< 0x06090030 Value of written parameter is invalid. */
    Ifx_ParamTable_Result_ValueHigh          = 2,  /**< 0x06090031 Value of written parameter too high. */
    Ifx_ParamTable_Result_ValueLow           = 3,  /**< 0x06090032 Value of written parameter too low. */
    Ifx_ParamTable_Result_UnsupportedAccess  = 4,  /**< 0x06010000 Access to parameter is not supported in current 
                                                    * state. e.g. cause motor is running. */
    Ifx_ParamTable_Result_General            = 5,  /**< 0x08000000 general error e.g. option not implemented. */
    Ifx_ParamTable_Result_ReadOnly           = 6,  /**< 0x06010002 Attempt to write a read only object. */
    Ifx_ParamTable_Result_NotExist           = 7,  /**< 0x06020000 Object does not exist in the object dictionary. */
    Ifx_ParamTable_Result_SubUnknown         = 8,  /**< 0x06090011 Sub-index does not exist. */
    Ifx_ParamTable_Result_InvalidAttribute   = 9,  /**< 0x08000000 MCL specific: An attribute (e.g. sizeDU) in the 
                                                    * paramEntry has an invalid value. */
    Ifx_ParamTable_Result_DenominatorZero    = 10, /**< 0x08000000 MCL specific: Limits in param table lead to division
                                                    * by zero when scaling. */
    Ifx_ParamTable_Result_NumeratorsOverflow = 11, /**< 0x08000000 MCL specific: Limits in param table lead to overflow 
                                                    * when scaling. */
} Ifx_ParamTable_Result;
/* *INDENT-ON* */
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Parameter Entry struct for each parameter in the Application table */
typedef struct Ifx_FRW_ParamTable_paramEntry {
    uint16_t index; /* Index of paramEntry */

    union {
        /* 
         * Bit 0:    readAccess 
         * Bit 1:     writeAccess
         * Bit 2:     isFloat (0: transferred as int, scaling on target
         *                     1: transferred as float, no scaling on target, normalization is done in com server)
         * Bit 3:     isSignedDU (to be decided wether this is needed)
         * Bit 4-5    sizeDU in Bytes (0: 1byte, ... , 3: 4Byte) (size 2 not supported)
         * Bit 6-7:   sizeTU in Bytes (0: 1byte, ... , 3: 4Byte) (size 2 not supported)
         * Bit 8-9:   parameterType (0: number, 1: bitfield, 2: enum)
         * Bit 10:    changeWhileMotorRunning
         * Bit 11:    multiInstance
         * Bit 12:    isSingedTU
         * Bit 12-15:  reserved 
         * 
         * Conditional bit rules:
         * if isFloat == 1                : Float is converted to Ifx_Math_Fract16Q(variable Q format) or 
         *                                  Ifx_Math_Fract16(Q15) fixed bits isSignedDU=1, isSignedTU=1, sizeTU=3 (bits
         *                                  are not used)
         *                                  reduced bit range sizeDU =[1,3] (0,2 are just mapped to 3 as default)
         * if isFloat == 1 && sizeDU == 1 : Convert float to Ifx_Math_Fract16. So float is limited to [0..1.0[
         *                                  fMin_DU and fMax_DU are used to further limit the range
         * if isFloat == 1 && sizeDU == 3 : Convert float to Ifx_Math_Fract16Q(variable Q format) So float is limited to
         *                                  [0..32767.0]
         *                                  fMin_DU and fMax_DU are used to further limit the range
         * 
         * if isFloat == 0 && parameterType == number: only in this case TU to DU Scaling with min max values is active
         */
        uint16_t properties;

        struct
        {
            bool     readAccess :1;
            bool     writeAccess :1;
            bool     isFloat :1;
            bool     isSignedDU :1;
            uint32_t sizeDU :2;
            uint32_t sizeTU :2;
            uint32_t parameterType :2;
            bool     changeWhileMotorRunning :1;
            bool     multiInstance: 1;
            bool     isSignedTU: 1;
            uint32_t reserved :3;
        } bits;
    };

    union
    {
        /* 
         * If TU value is float there is no scaling on target and limiting is done after convert to Fract16Q.
         * So uMin_TU, uMax_TU is used and set to 0. No float field is added to avoid including float library.
         * min max DU unions get a Fract16Q field that are set to the parameter limits.
         * If TU value is an integer number the min max are used for scaling and limit checking.
         */
        int32_t           sMin_DU; /* min digital unit (internal) */
        uint32_t          uMin_DU;
        Ifx_Math_Fract16Q fMin_DU;
    };

    union
    {
        int32_t           sMax_DU; /* max digital unit (internal)*/
        uint32_t          uMax_DU;
        Ifx_Math_Fract16Q fMax_DU;
    };

    union
    {

        int32_t  sMin_TU; /* min transfer unit (external). */
        uint32_t uMin_TU;
    };

    union
    {
        int32_t  sMax_TU; /* max transfer unit (external)*/
        uint32_t uMax_TU;
    };

    void*           address; /* address used for access patterns by (array (8 bit subindex)) address */
    uint8_t         maxSubIndex; /* maximum subindex to prevent wrong access */
    functionPointer getParam; /* pointer to the get function of the parameter */
    functionPointer setParam; /* pointer to the set function of the parameter */
    void*           instance; /* pointer to self struct of instance */
} Ifx_FRW_ParamTable_paramEntry;
/* *INDENT-ON* */
typedef struct Ifx_FRW_ParamTable_paramRanges
{
    int64_t min_TU; /* min transfer unit (external) */
    int64_t max_TU; /* max transfer unit (external) */
    int64_t min_DU; /* min digital unit (internal) */
    int64_t max_DU; /* max digital unit (internal) */
} Ifx_FRW_ParamTable_paramRanges;
typedef struct Ifx_FRW_ParamTable_fractionParts
{
    int64_t numerator1;
    int64_t numerator2;
    int64_t denominator;
} Ifx_FRW_ParamTable_fractionParts;

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/
extern const Ifx_ComponentID      Ifx_FRW_paramTable_componentID;
extern const Ifx_ComponentVersion Ifx_FRW_paramTable_componentVersion;

/******************************************************************************/
/*-------------------------Inline Function Prototypes-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Global Function Prototypes-------------------------*/
/******************************************************************************/

/**
 *  \brief Accesses a parameter from the parameter table and reads the value to the output buffer
 *
 *  \param [in] targetIdx variable that contains the 24bit index of the targeted parameter
 *  \param [out] *outputBuffer Variable to store the value of the parameter that is read
 *
 */
Ifx_ParamTable_Result Ifx_FRW_ParamTable_readParam(uint32_t targetIndex, uint8_t *outputBuffer);

/**
 *  \brief Accesses a parameter from the parameter table and writes the input buffer into the parameter value
 *
 *
 *  \param [in] targetIdx variable that contains the 24bit index of the targeted parameter
 *  \param [out] *inputBuffer Variable that contains the value that is written to the parameter value
 *  \param [in] motorRunning flag that indicates if the motor is running
 *
 */
Ifx_ParamTable_Result Ifx_FRW_ParamTable_writeParam(uint32_t targetIndex, uint8_t *inputBuffer, bool motorRunning);

/**
 *  \brief Returns the size of the target parameter in byte
 *
 *
 *  \param [in] targetIdx variable that contains the 24bit index of the targeted parameter
 *
 */
uint8_t Ifx_FRW_ParamTable_getParamSize(uint32_t targetIndex);

/**
 *  \brief Returns the component ID
 *
 *
 *  \param [out] *componentID Variable to store the address of the component ID
 *
 */
void Ifx_FRW_paramTable_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Returns the component version
 *
 *
 *  \param [out] *componentVersion Variable to store the address of the component version
 *
 */
void Ifx_FRW_paramTable_getVersion(const Ifx_ComponentVersion **componentVersion);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/
#endif /* IFX_FRW_PARAMTABLE_H */
