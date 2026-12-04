/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/* polyspace-begin CODE-METRIC:RETURN  [Justified:Low] "Disable metric to allow more than one return statement
 * for better readability in code that does error handling."
 * This reduces right shift of the actual function logic and thus avoids nesting of if-else statements. */

/* polyspace-begin GUIDELINE:SC16 "same as RETURN" */
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include <string.h> /* for memcpy */
#include "Ifx_FRW_ParamInt.h"
#include "Ifx_FRW_ParamCommon.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/* Cast a void pointer element back into a specific type and then convert it into int64_t so that signedness is handled
 * correctly and memory range is respected.  */
#define IFX_FRW_PARAMTABLE_CAST_TO_I64(IFX_TYPE, IFX_POINTER) ((int64_t)(*((IFX_TYPE *)IFX_POINTER)))

/* polyspace +11 MISRA-C3:11.1 [Justified:Low] "Purpose of following macros is to cast functions back into there
 * original type using a type configuration in paramEntry. Then call them to access a parameter in the system.
 * Only alternative would be generating switch structures mentioning get and set functions explicitly.
 * But this is currently not supported by paramTable generator." */
#define IFX_FRW_PARAMTABLE_GET_SELF(IFX_GETFUNC_SELF, IFX_PARAMENTRY) \
        ((int64_t)((IFX_GETFUNC_SELF)IFX_PARAMENTRY.getParam)(IFX_PARAMENTRY.instance))
#define IFX_FRW_PARAMTABLE_GET(IFX_GETFUNC, IFX_PARAMENTRY) \
        ((int64_t)((IFX_GETFUNC)IFX_PARAMENTRY.getParam)())
#define IFX_FRW_PARAMTABLE_SET_SELF(IFX_SETFUNC_SELF, IFX_PARAMENTRY, IFX_VALUE) \
        ((IFX_SETFUNC_SELF)IFX_PARAMENTRY.setParam)(IFX_PARAMENTRY.instance, IFX_VALUE)
#define IFX_FRW_PARAMTABLE_SET(IFX_SETFUNC, IFX_PARAMENTRY, IFX_VALUE) \
        ((IFX_SETFUNC)IFX_PARAMENTRY.setParam)(IFX_VALUE)

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/* Function pointer types to handle get functions of multi instance components */
typedef int8_t   (*getFunc_self_i8)(void *self);
typedef int16_t  (*getFunc_self_i16)(void *self);
typedef int32_t  (*getFunc_self_i32)(void *self);
typedef uint8_t  (*getFunc_self_u8)(void *self);
typedef uint16_t (*getFunc_self_u16)(void *self);
typedef uint32_t (*getFunc_self_u32)(void *self);

/* Function pointer types to handle simple get functions */
typedef int8_t   (*getFunc_i8)(void);
typedef int16_t  (*getFunc_i16)(void);
typedef int32_t  (*getFunc_i32)(void);
typedef uint8_t  (*getFunc_u8)(void);
typedef uint16_t (*getFunc_u16)(void);
typedef uint32_t (*getFunc_u32)(void);

/* Function pointer types to handle set functions of multi instance components  */
typedef void (*setFunc_self_u8)(void *self, uint8_t value_DU);
typedef void (*setFunc_self_u16)(void *self, uint16_t value_DU);
typedef void (*setFunc_self_u32)(void *self, uint32_t value_DU);
typedef void (*setFunc_self_i8)(void *self, int8_t value_DU);
typedef void (*setFunc_self_i16)(void *self, int16_t value_DU);
typedef void (*setFunc_self_i32)(void *self, int32_t value_DU);

/* Function pointer types to handle simple set functions  */
typedef void (*setFunc_u8)(uint8_t value_DU);
typedef void (*setFunc_u16)(uint16_t value_DU);
typedef void (*setFunc_u32)(uint32_t value_DU);
typedef void (*setFunc_i8)(int8_t value_DU);
typedef void (*setFunc_i16)(int16_t value_DU);
typedef void (*setFunc_i32)(int32_t value_DU);

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Calls the specific Get function of the parameter
 **/
static int64_t Ifx_FRW_ParamInt_get(Ifx_FRW_ParamTable_paramEntry paramEntry);

/**
 * \brief Calls the specific Get function of the parameter for multi instance components that require a self pointer.
 **/
static int64_t Ifx_FRW_ParamInt_getParamInstance(Ifx_FRW_ParamTable_paramEntry paramEntry);

/**
 * \brief Calls the specific Get function of the parameter for not instantiable components.
 **/
static int64_t Ifx_FRW_ParamInt_getParamSingleton(Ifx_FRW_ParamTable_paramEntry paramEntry);

/**
 *
 * \brief Returns scaled value in transfer unit at result pointer
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_scaleDUtoTU(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                             *pResult,
    int64_t                              inputValueDU);

/**
 * \brief Returns scaled value in digital unit at result pointer
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_scaleTUtoDU(
    void                                *inputBuffer,
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                             *pResult);

/**
 * \brief Resolve and return parameter ranges based on the paramEntry
 */
static Ifx_FRW_ParamTable_paramRanges Ifx_FRW_ParamInt_getParamRanges(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry);

/**
 * \brief Check if scaling between DU and TU is required for this parameter
 */
static inline bool Ifx_FRW_ParamInt_checkIfScalingIsRequired(Ifx_FRW_ParamTable_paramRanges paramRanges);

/**
 * \brief Calculate the fraction parts needed for scaling a parameter from TU to DU
 */
static Ifx_FRW_ParamTable_fractionParts Ifx_FRW_ParamInt_calcFractionPartsTUtoDU(
    Ifx_FRW_ParamTable_paramRanges paramRanges,
    int64_t                        inputValueTU);

/**
 * \brief Calculate the fraction parts needed for scaling a parameter from DU to TU
 */
static Ifx_FRW_ParamTable_fractionParts Ifx_FRW_ParamInt_calcFractionPartsDUtoTU(
    Ifx_FRW_ParamTable_paramRanges paramRanges,
    int64_t                        inputValueDU);

/**
 * \brief Check whether the result of the multiplication of both inputs fits into int64_t
 */
static inline bool Ifx_FRW_ParamInt_checkIfResultFitsIntoInt64(int64_t numerator1, int64_t numerator2);

/**
 * \brief Calculates the scaling of a fraction with rounding.
 *
 * \note The function only rounds if it is possible without overflowing the int64_t data type.
 */
static int64_t Ifx_FRW_ParamInt_calcScalingWithRounding(Ifx_FRW_ParamTable_fractionParts fractionParts, int64_t min);

/**
 * \brief Casts input element to int64_t according to datatype defined by signed and elementSize
 */
static int64_t Ifx_FRW_ParamInt_castToInt64(void *element, bool isSigned, uint8_t elementSize);

/**
 * \brief Casts input byte element to int64_t according to isSigned.
 */
static int64_t Ifx_FRW_ParamInt_castByteToInt64(void *element, bool isSigned);

/**
 * \brief Casts input word element to int64_t according to isSigned.
 */
static int64_t Ifx_FRW_ParamInt_castWordToInt64(void *element, bool isSigned);

/**
 * \brief Casts input double word element to int64_t according to isSigned.
 */
static int64_t Ifx_FRW_ParamInt_castDWordToInt64(void *element, bool isSigned);

/**
 * \brief Checks if inputBuffer is within min and max of transfer unit and returns specific error type
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_checkMinMaxTU(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                              inputValue);

/**
 * \brief Checks if inputBuffer is within min and max of digital unit and returns specific error type
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_checkMinMaxDU(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                              inputValue);

/**
 * \brief Calls the specific Set function of the parameter
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_set(Ifx_FRW_ParamTable_paramEntry paramEntry, int64_t valueDU);

/**
 * \brief Calls the specific Set function of the parameter for multi instance components that require a self pointer.
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_setParamInstance(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    int64_t                       valueDU);

/**
 * \brief Calls the specific Set function of the parameter for not instantiable components.
 **/
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_setParamSingleton(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    int64_t                       valueDU);

/**
 * \brief Handle subIndex read access for array parameter
 **/
Ifx_ParamTable_Result Ifx_FRW_ParamInt_readFromSubIndex(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    int64_t                      *valueDU);

/**
 * \brief Handle subIndex write access for array parameter
 **/
Ifx_ParamTable_Result Ifx_FRW_ParamInt_writeToSubIndex(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    int64_t                       writeValue);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
Ifx_ParamTable_Result Ifx_FRW_ParamInt_read(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    int64_t                      *valueTU)
{
    if ((paramEntry.bits.sizeDU == 2)
        || (paramEntry.bits.sizeDU > 3))
    {
        return Ifx_ParamTable_Result_InvalidAttribute;
    }

    /* scale value from digital units to transfer units */
    int64_t valueDU;

    /* Retrieve the value from the component */
    if (paramEntry.getParam != NULL)
    {
        /* Read the parameter value by calling the get-function in getParam. */
        valueDU = Ifx_FRW_ParamInt_get(paramEntry);
    }
    else if (paramEntry.maxSubIndex != 0)
    {
        Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;
        responseCode = Ifx_FRW_ParamInt_readFromSubIndex(paramEntry, subIndex, &valueDU);

        if (responseCode != Ifx_ParamTable_Result_NoError)
        {
            return responseCode;
        }
    }
    else
    {
        /* Copy the value at the given address for this parameter to the outputBuffer (elementSize is given 0 =
         * 1byte
         * ... 3= 4byte) */
        valueDU =
            Ifx_FRW_ParamInt_castToInt64(paramEntry.address, paramEntry.bits.isSignedDU, paramEntry.bits.sizeDU);
    }

    return Ifx_FRW_ParamInt_scaleDUtoTU(&paramEntry, valueTU, valueDU);
}


static int64_t Ifx_FRW_ParamInt_get(Ifx_FRW_ParamTable_paramEntry paramEntry)
{
    int64_t valueDU;

    if (paramEntry.bits.multiInstance == true)
    {
        /* Call get with self ptr */
        valueDU = Ifx_FRW_ParamInt_getParamInstance(paramEntry);
    }
    else
    {
        /* Call get without self ptr */
        valueDU = Ifx_FRW_ParamInt_getParamSingleton(paramEntry);
    }

    return valueDU;
}


/* polyspace-begin CODE-METRIC:VOCF  [Justified:Low] "Handling of parameter attribute options leads to large but still
 * simple and repetitive structures. Further splitting of this option handling functions would reduce readability again
 * and kill the benefit of this metric which is improved readability and maintainability." */

/* polyspace-begin GUIDELINE:SC18 "same as VOCF" */
/* polyspace-begin DEFECT:FUNC_CAST [Justified:Low] "See justification MISRA-C3:11.1" */
static int64_t Ifx_FRW_ParamInt_getParamInstance(Ifx_FRW_ParamTable_paramEntry paramEntry)
{
    int64_t valueDU = 0;

    if (paramEntry.bits.isSignedDU == true)
    {
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                valueDU = IFX_FRW_PARAMTABLE_GET_SELF(getFunc_self_i8, paramEntry);
                break;

            case 1:
                valueDU = IFX_FRW_PARAMTABLE_GET_SELF(getFunc_self_i16, paramEntry);
                break;

            case 3:
                valueDU = IFX_FRW_PARAMTABLE_GET_SELF(getFunc_self_i32, paramEntry);
                break;

            default:
                valueDU = 0;
                break;
        }
    }
    else
    {
        /* unsigned with self */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                valueDU = IFX_FRW_PARAMTABLE_GET_SELF(getFunc_self_u8, paramEntry);
                break;

            case 1:
                valueDU = IFX_FRW_PARAMTABLE_GET_SELF(getFunc_self_u16, paramEntry);
                break;

            case 3:
                valueDU = IFX_FRW_PARAMTABLE_GET_SELF(getFunc_self_u32, paramEntry);
                break;

            default:
                valueDU = 0;
                break;
        }
    }

    return valueDU;
}


/* polyspace-end CODE-METRIC:VOCF */
/* polyspace-end GUIDELINE:SC18 */

/* polyspace-begin CODE-METRIC:VOCF  [Justified:Low]  "Handling of parameter attribute options leads to large but still
 * simple and repetitive structures. Further splitting of this option handling functions would reduce readability again
 * and kill the benefit of this metric which is improved readability and maintainability." */

/* polyspace-begin GUIDELINE:SC18 "same as VOCF" */
static int64_t Ifx_FRW_ParamInt_getParamSingleton(Ifx_FRW_ParamTable_paramEntry paramEntry)
{
    int64_t valueDU;

    if (paramEntry.bits.isSignedDU == true)
    {
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                valueDU = IFX_FRW_PARAMTABLE_GET(getFunc_i8, paramEntry);
                break;

            case 1:
                valueDU = IFX_FRW_PARAMTABLE_GET(getFunc_i16, paramEntry);
                break;

            case 3:
                valueDU = IFX_FRW_PARAMTABLE_GET(getFunc_i32, paramEntry);
                break;

            default:
                valueDU = 0;
                break;
        }
    }
    else
    {
        /* unsigned without self ptr */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                valueDU = IFX_FRW_PARAMTABLE_GET(getFunc_u8, paramEntry);
                break;

            case 1:
                valueDU = IFX_FRW_PARAMTABLE_GET(getFunc_u16, paramEntry);
                break;

            case 3:
                valueDU = IFX_FRW_PARAMTABLE_GET(getFunc_u32, paramEntry);
                break;

            default:
                valueDU = 0;
                break;
        }
    }

    return valueDU;
}


/* polyspace-end CODE-METRIC:VOCF */
/* polyspace-end GUIDELINE:SC18 */
static int64_t Ifx_FRW_ParamInt_castToInt64(void *element, bool isSigned, uint8_t elementSize)
{
    int64_t result = 0;

    switch (elementSize)
    {
        case 0:
            result = Ifx_FRW_ParamInt_castByteToInt64(element, isSigned);
            break;

        case 1:
            result = Ifx_FRW_ParamInt_castWordToInt64(element, isSigned);
            break;

        /* Because of the uint32_t case, result must be int64_t*/
        case 3:
            result = Ifx_FRW_ParamInt_castDWordToInt64(element, isSigned);
            break;

        default:
            result = 0;
            break;
    }

    return result;
}


static int64_t Ifx_FRW_ParamInt_castByteToInt64(void *element, bool isSigned)
{
    return (isSigned == true) ? IFX_FRW_PARAMTABLE_CAST_TO_I64(int8_t, element) : IFX_FRW_PARAMTABLE_CAST_TO_I64(
        uint8_t,
        element);
}


static int64_t Ifx_FRW_ParamInt_castWordToInt64(void *element, bool isSigned)
{
    return (isSigned == true) ? IFX_FRW_PARAMTABLE_CAST_TO_I64(int16_t, element) : IFX_FRW_PARAMTABLE_CAST_TO_I64(
        uint16_t,
        element);
}


static int64_t Ifx_FRW_ParamInt_castDWordToInt64(void *element, bool isSigned)
{
    return (isSigned == true) ? IFX_FRW_PARAMTABLE_CAST_TO_I64(int32_t, element) : IFX_FRW_PARAMTABLE_CAST_TO_I64(
        uint32_t,
        element);
}


/* polyspace-end DEFECT:FUNC_CAST [Justified:Low] "See justification MISRA-C3:11.1" */
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_scaleDUtoTU(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                             *pResult,
    int64_t                              inputValueDU)
{
    Ifx_ParamTable_Result            responseCode = Ifx_ParamTable_Result_NoError;
    Ifx_FRW_ParamTable_fractionParts fractionParts;
    Ifx_FRW_ParamTable_paramRanges   paramRanges  = Ifx_FRW_ParamInt_getParamRanges(paramEntry);
    *pResult = inputValueDU;

    if (Ifx_FRW_ParamInt_checkIfScalingIsRequired(paramRanges))
    {
        fractionParts = Ifx_FRW_ParamInt_calcFractionPartsDUtoTU(paramRanges, inputValueDU);

        if (fractionParts.denominator == 0)
        {
            responseCode = Ifx_ParamTable_Result_DenominatorZero;
        }
        else if (Ifx_FRW_ParamInt_checkIfResultFitsIntoInt64(fractionParts.numerator1, fractionParts.numerator2))
        {
            *pResult = Ifx_FRW_ParamInt_calcScalingWithRounding(fractionParts, paramRanges.min_TU);
        }
        else
        {
            *pResult     = paramRanges.max_TU;
            responseCode = Ifx_ParamTable_Result_NumeratorsOverflow;
        }
    }

    return responseCode;
}


Ifx_ParamTable_Result Ifx_FRW_ParamInt_write(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    uint8_t                      *inputBuffer)
{
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;
    int64_t               writeValue;

    if ((paramEntry.bits.sizeDU == 2)
        || (paramEntry.bits.sizeDU > 3))
    {
        return Ifx_ParamTable_Result_InvalidAttribute;
    }

    responseCode = Ifx_FRW_ParamInt_scaleTUtoDU(inputBuffer, &paramEntry, &writeValue);

    if (responseCode != Ifx_ParamTable_Result_NoError)
    {
        return responseCode;
    }

    if (paramEntry.setParam != NULL)
    {
        /* Pass the inputBuffer to the given set-function for this parameter */
        responseCode = Ifx_FRW_ParamInt_set(paramEntry, writeValue);
    }
    else if (paramEntry.maxSubIndex != 0)
    {
        responseCode = Ifx_FRW_ParamInt_writeToSubIndex(paramEntry, subIndex, writeValue);
    }
    else
    {
        uint8_t bytes = paramEntry.bits.sizeDU + 1U;

        /* Copy inputBuffer to parameter value */
        memcpy((void *)paramEntry.address, (void *)&writeValue, bytes);
    }

    return responseCode;
}


/* polyspace-begin CODE-METRIC:CALLS  [Justified:Low] "Disable metric to allow one more sub function call. This resolves
 * conflicting quality metrics." */

/* polyspace-begin GUIDELINE:SC05 "same as CALLS" */
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_scaleTUtoDU(
    void                                *inputBuffer,
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                             *pResult)
{
    Ifx_ParamTable_Result          responseCode;
    int64_t                        resultTemp;
    int64_t                        inputValueTU;
    Ifx_FRW_ParamTable_paramRanges paramRanges = Ifx_FRW_ParamInt_getParamRanges(paramEntry);
    *pResult     = (*(int64_t *)inputBuffer);
    inputValueTU = Ifx_FRW_ParamInt_castToInt64(inputBuffer, paramEntry->bits.isSignedTU, paramEntry->bits.sizeTU);
    responseCode = Ifx_FRW_ParamInt_checkMinMaxTU(paramEntry, inputValueTU);

    if ((responseCode == Ifx_ParamTable_Result_NoError)
        && Ifx_FRW_ParamInt_checkIfScalingIsRequired(paramRanges))
    {
        Ifx_FRW_ParamTable_fractionParts fractionParts = Ifx_FRW_ParamInt_calcFractionPartsTUtoDU(paramRanges,
            inputValueTU);

        if (fractionParts.denominator == 0)
        {
            responseCode = Ifx_ParamTable_Result_DenominatorZero;
        }
        else if (Ifx_FRW_ParamInt_checkIfResultFitsIntoInt64(fractionParts.numerator1, fractionParts.numerator2))
        {
            resultTemp   = Ifx_FRW_ParamInt_calcScalingWithRounding(fractionParts, paramRanges.min_DU);
            responseCode = Ifx_FRW_ParamInt_checkMinMaxDU(paramEntry, resultTemp);
            *pResult     = resultTemp;
        }
        else
        {
            responseCode = Ifx_ParamTable_Result_NumeratorsOverflow;
        }
    }
    else
    {
        /* skip scaling */
    }

    return responseCode;
}


/* polyspace-end CODE-METRIC:CALLS*/
/* polyspace-end GUIDELINE:SC05*/
static Ifx_FRW_ParamTable_paramRanges Ifx_FRW_ParamInt_getParamRanges(const Ifx_FRW_ParamTable_paramEntry *paramEntry)
{
    Ifx_FRW_ParamTable_paramRanges paramRanges;

    /* use uint32 max value if max value is too big for int32 */
    if (paramEntry->bits.isSignedDU)
    {
        paramRanges.min_DU = paramEntry->sMin_DU;
        paramRanges.max_DU = paramEntry->sMax_DU;
    }
    else
    {
        paramRanges.min_DU = (int64_t)paramEntry->uMin_DU;
        paramRanges.max_DU = (int64_t)paramEntry->uMax_DU;
    }

    if (paramEntry->bits.isSignedTU)
    {
        paramRanges.min_TU = paramEntry->sMin_TU;
        paramRanges.max_TU = paramEntry->sMax_TU;
    }
    else
    {
        paramRanges.min_TU = (int64_t)paramEntry->uMin_TU;
        paramRanges.max_TU = (int64_t)paramEntry->uMax_TU;
    }

    return paramRanges;
}


static inline bool Ifx_FRW_ParamInt_checkIfScalingIsRequired(Ifx_FRW_ParamTable_paramRanges paramRanges)
{
    bool scalingIsRequired;

    if ((paramRanges.max_TU != paramRanges.max_DU)
        || (paramRanges.min_TU != paramRanges.min_DU))
    {
        scalingIsRequired = true;
    }
    else
    {
        scalingIsRequired = false;
    }

    return scalingIsRequired;
}


static Ifx_FRW_ParamTable_fractionParts Ifx_FRW_ParamInt_calcFractionPartsTUtoDU(
    Ifx_FRW_ParamTable_paramRanges paramRanges,
    int64_t                        inputValueTU)
{
    Ifx_FRW_ParamTable_fractionParts fractionParts;
    fractionParts.numerator1  = paramRanges.max_DU - paramRanges.min_DU;
    fractionParts.numerator2  = inputValueTU - paramRanges.min_TU;
    fractionParts.denominator = paramRanges.max_TU - paramRanges.min_TU;

    return fractionParts;
}


static Ifx_FRW_ParamTable_fractionParts Ifx_FRW_ParamInt_calcFractionPartsDUtoTU(
    Ifx_FRW_ParamTable_paramRanges paramRanges,
    int64_t                        inputValueDU)
{
    Ifx_FRW_ParamTable_fractionParts fractionParts;
    fractionParts.numerator1  = paramRanges.max_TU - paramRanges.min_TU;
    fractionParts.numerator2  = inputValueDU - paramRanges.min_DU;
    fractionParts.denominator = paramRanges.max_DU - paramRanges.min_DU;

    return fractionParts;
}


static inline bool Ifx_FRW_ParamInt_checkIfResultFitsIntoInt64(int64_t numerator1, int64_t numerator2)
{
    bool resultFitsIntoInt64;

    if ((numerator1 == 0)
        || (numerator2 == 0))
    {
        resultFitsIntoInt64 = true;
    }
    else
    {
        if (numerator1 > (INT64_MAX / numerator2))
        {
            resultFitsIntoInt64 = false;
        }
        else if (numerator1 < (INT64_MIN / numerator2))
        {
            resultFitsIntoInt64 = false;
        }
        else
        {
            resultFitsIntoInt64 = true;
        }
    }

    return resultFitsIntoInt64;
}


static int64_t Ifx_FRW_ParamInt_calcScalingWithRounding(Ifx_FRW_ParamTable_fractionParts fractionParts, int64_t min)
{
    int64_t roundingOffset = (fractionParts.denominator / 2);
    int64_t resultTemp     = (fractionParts.numerator1 * fractionParts.numerator2);

    /* Scale with rounding requires to add an offset for positive input values or subtract it for negative
     * values before division */
    if ((resultTemp < 0)
        && (resultTemp >= (INT64_MIN + roundingOffset)))
    {
        resultTemp = (resultTemp - roundingOffset) / fractionParts.denominator;
    }
    else if ((resultTemp > 0)
             && (resultTemp <= (INT64_MAX - roundingOffset)))
    {
        resultTemp = (resultTemp + roundingOffset) / fractionParts.denominator;
    }
    else
    {
        resultTemp = resultTemp / fractionParts.denominator;
    }

    resultTemp = resultTemp + min;

    return resultTemp;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamInt_checkMinMaxTU(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                              inputValue)
{
    Ifx_ParamTable_Result responseCode;

    if (paramEntry->bits.isSignedTU)
    {
        if (inputValue > paramEntry->sMax_TU)
        {
            responseCode = Ifx_ParamTable_Result_ValueHigh;
        }
        else
        {
            if (inputValue < paramEntry->sMin_TU)
            {
                responseCode = Ifx_ParamTable_Result_ValueLow;
            }
            else
            {
                /* No error, value can be scaled to DU */
                responseCode = Ifx_ParamTable_Result_NoError;
            }
        }
    }
    else
    {
        if ((uint32_t)inputValue > paramEntry->uMax_TU)
        {
            responseCode = Ifx_ParamTable_Result_ValueHigh;
        }
        else
        {
            if ((uint32_t)inputValue < paramEntry->uMin_TU)
            {
                responseCode = Ifx_ParamTable_Result_ValueLow;
            }
            else
            {
                /* No error, value can be scaled to DU */
                responseCode = Ifx_ParamTable_Result_NoError;
            }
        }
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamInt_checkMinMaxDU(
    const Ifx_FRW_ParamTable_paramEntry *paramEntry,
    int64_t                              inputValue)
{
    Ifx_ParamTable_Result responseCode;

    if (paramEntry->bits.isSignedDU)
    {
        if (inputValue > paramEntry->sMax_DU)
        {
            responseCode = Ifx_ParamTable_Result_ValueHigh;
        }
        else
        {
            if (inputValue < paramEntry->sMin_DU)
            {
                responseCode = Ifx_ParamTable_Result_ValueLow;
            }
            else
            {
                /* No error, value can be scaled to DU */
                responseCode = Ifx_ParamTable_Result_NoError;
            }
        }
    }
    else
    {
        if ((uint32_t)inputValue > paramEntry->uMax_DU)
        {
            responseCode = Ifx_ParamTable_Result_ValueHigh;
        }
        else
        {
            if ((uint32_t)inputValue < paramEntry->uMin_DU)
            {
                responseCode = Ifx_ParamTable_Result_ValueLow;
            }
            else
            {
                /* No error, value can be scaled to DU */
                responseCode = Ifx_ParamTable_Result_NoError;
            }
        }
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamInt_set(Ifx_FRW_ParamTable_paramEntry paramEntry, int64_t valueDU)
{
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;

    if (paramEntry.bits.multiInstance == true)
    {
        responseCode = Ifx_FRW_ParamInt_setParamInstance(paramEntry, valueDU);
    }
    else
    {
        responseCode = Ifx_FRW_ParamInt_setParamSingleton(paramEntry, valueDU);
    }

    return responseCode;
}


/* polyspace-begin DEFECT:FUNC_CAST [Justified:Low] "See justification MISRA-C3:11.1" */

/* polyspace-begin CODE-METRIC:VOCF  [Justified:Low]  "Handling of parameter attribute options leads to large but still
 * simple and repetitive structures. Further splitting of this option handling functions would reduce readability again
 * and kill the benefit of this metric which is improved readability and maintainability." */

/* polyspace-begin GUIDELINE:SC18 "same as VOCF" */
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_setParamInstance(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    int64_t                       valueDU)
{
    Ifx_Result responseCode = Ifx_Result_NoError;

    if (paramEntry.bits.isSignedDU == true)
    {
        /* signed with self */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                IFX_FRW_PARAMTABLE_SET_SELF(setFunc_self_i8, paramEntry, (int8_t)valueDU);
                break;

            case 1:
                IFX_FRW_PARAMTABLE_SET_SELF(setFunc_self_i16, paramEntry, (int16_t)valueDU);
                break;

            case 3:
                IFX_FRW_PARAMTABLE_SET_SELF(setFunc_self_i32, paramEntry, (int32_t)valueDU);
                break;

            default:
                responseCode = Ifx_Result_General;
                break;
        }
    }
    else
    {
        /* unsigned with self */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                IFX_FRW_PARAMTABLE_SET_SELF(setFunc_self_u8, paramEntry, (uint8_t)valueDU);
                break;

            case 1:
                IFX_FRW_PARAMTABLE_SET_SELF(setFunc_self_u16, paramEntry, (uint16_t)valueDU);
                break;

            case 3:
                IFX_FRW_PARAMTABLE_SET_SELF(setFunc_self_u32, paramEntry, (uint32_t)valueDU);
                break;

            default:
                responseCode = Ifx_Result_General;
                break;
        }
    }

    return (Ifx_ParamTable_Result)responseCode;
}


/* polyspace-end DEFECT:FUNC_CAST */
/* polyspace-end CODE-METRIC:VOCF */
/* polyspace-end GUIDELINE:SC18 */

/* polyspace-begin CODE-METRIC:VOCF  [Justified:Low]  "Handling of parameter attribute options leads to large but still
 * simple and repetitive structures. Further splitting of this option handling functions would reduce readability again
 * and kill the benefit of this metric which is improved readability and maintainability." */

/* polyspace-begin GUIDELINE:SC18 "same as VOCF" */
static Ifx_ParamTable_Result Ifx_FRW_ParamInt_setParamSingleton(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    int64_t                       valueDU)
{
    Ifx_Result responseCode = Ifx_Result_NoError;

    if (paramEntry.bits.isSignedDU == true)
    {
        /* signed without self ptr */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                IFX_FRW_PARAMTABLE_SET(setFunc_i8, paramEntry, (int8_t)valueDU);
                break;

            case 1:
                IFX_FRW_PARAMTABLE_SET(setFunc_i16, paramEntry, (int16_t)valueDU);
                break;

            case 3:
                IFX_FRW_PARAMTABLE_SET(setFunc_i32, paramEntry, (int32_t)valueDU);
                break;

            default:
                responseCode = Ifx_Result_General;
                break;
        }
    }
    else
    {
        /* unsigned without self ptr */
        switch (paramEntry.bits.sizeDU)
        {
            case 0:
                IFX_FRW_PARAMTABLE_SET(setFunc_u8, paramEntry, (uint8_t)valueDU);
                break;

            case 1:
                IFX_FRW_PARAMTABLE_SET(setFunc_u16, paramEntry, (uint16_t)valueDU);
                break;

            case 3:
                IFX_FRW_PARAMTABLE_SET(setFunc_u32, paramEntry, (uint32_t)valueDU);
                break;

            default:
                responseCode = Ifx_Result_General;
                break;
        }
    }

    return (Ifx_ParamTable_Result)responseCode;
}


/* polyspace-end CODE-METRIC:VOCF */
/* polyspace-end GUIDELINE:SC18 */
Ifx_ParamTable_Result Ifx_FRW_ParamInt_readFromSubIndex(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    int64_t                      *valueDU)
{
    void *address;

    if (subIndex == 0)
    {
        //TODO: adapt to actual array size
        *valueDU = (int64_t)paramEntry.maxSubIndex;

        return Ifx_ParamTable_Result_NoError;
    }

    Ifx_ParamTable_Result responseCode = Ifx_FRW_ParamCommon_calculateAddressFromSubIndex(paramEntry,
        subIndex,
        &address);

    if (responseCode != Ifx_ParamTable_Result_NoError)
    {
        return responseCode;
    }

    *valueDU = Ifx_FRW_ParamInt_castToInt64(address, paramEntry.bits.isSignedDU, paramEntry.bits.sizeDU);

    return Ifx_ParamTable_Result_NoError;
}


Ifx_ParamTable_Result Ifx_FRW_ParamInt_writeToSubIndex(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    int64_t                       writeValue)
{
    void *address;

    if (subIndex == 0)
    {
        return Ifx_ParamTable_Result_UnsupportedAccess;
    }

    Ifx_ParamTable_Result responseCode = Ifx_FRW_ParamCommon_calculateAddressFromSubIndex(paramEntry,
        subIndex,
        &address);

    if (responseCode != Ifx_ParamTable_Result_NoError)
    {
        return responseCode;
    }

    uint8_t bytes = paramEntry.bits.sizeDU + 1U;

    /* Copy inputBuffer to parameter value */
    memcpy((void *)address, (void *)&writeValue, bytes);

    return Ifx_ParamTable_Result_NoError;
}


/* polyspace-end CODE-METRIC:RETURN*/
/* polyspace-end GUIDELINE:SC16*/
