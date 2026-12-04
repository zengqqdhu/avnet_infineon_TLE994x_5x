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
#include <stddef.h>
#include <string.h> /* for memcpy */
#include "Ifx_FRW_ParamFloat.h"
#include "Ifx_Math_Intrinsics.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define IFX_FRW_PARAMTABLE_QFORMAT_MAX (Ifx_Math_FractQFormat_q31)
#define IFX_FRW_PARAMTABLE_QFORMAT_MIN (Ifx_Math_FractQFormat_q0)

/* Bit masks for float data type components. */
#define IFX_FRW_FLOAT_MASK_SIGN        (0x80000000U)
#define IFX_FRW_FLOAT_MASK_EXPONENT    (0x7F800000U)
#define IFX_FRW_FLOAT_MASK_MANTISSA    (0x007FFFFFU)

/* Shift operations for right-aligning float data type components. */
#define IFX_FRW_FLOAT_SHIFTS_SIGN      (31)
#define IFX_FRW_FLOAT_SHIFTS_EXPONENT  (23)
#define IFX_FRW_FLOAT_SHIFTS_MANTISSA  (9)

/* Mask the sign bit and MSB in the Fract16Q  value. Thi sis not copied into the float mantissa. */
#define IFX_FRW_FLOAT_VALUE_MASK       (0x00003FFFU)

/* Offsets for type conversion between float and Fract16Q. */
#define IFX_FRW_QFORMAT_OFFSET         (141)
#define IFX_FRW_MANTISSA_OFFSET        (16384)

/* THis is the offset when count leading zeros of Fract16 with __CLZ operation.
 * 16 bit + 1 sign bit = 17
 */
#define IFX_FRW_CLZ_OFFSET             17

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/* Function pointer types for get functions of Fract parameters */
typedef Ifx_Math_Fract16  (*getFunc_self_f16)(void *self);
typedef Ifx_Math_Fract16Q (*getFunc_self_f16Q)(void *self);
typedef Ifx_Math_Fract16  (*getFunc_f16)(void);
typedef Ifx_Math_Fract16Q (*getFunc_f16Q)(void);

/* Function pointer types for set functions of Fract parameters */
typedef Ifx_Result (*setFunc_self_f16)(void *self, Ifx_Math_Fract16 value);
typedef Ifx_Result (*setFunc_self_f16Q)(void *self, Ifx_Math_Fract16Q value);
typedef Ifx_Result (*setFunc_f16)(Ifx_Math_Fract16 value);
typedef Ifx_Result (*setFunc_f16Q)(Ifx_Math_Fract16Q value);

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/
static Ifx_Math_Fract16      Ifx_FRW_ParamFloat_getFract16(Ifx_FRW_ParamTable_paramEntry paramEntry);
static Ifx_Math_Fract16Q     Ifx_FRW_ParamFloat_getFract16Q(Ifx_FRW_ParamTable_paramEntry paramEntry);
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_writeFract16(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint32_t                      floatInput);
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_writeFract16Q(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint32_t                      floatInput);
static uint16_t Ifx_FRW_ParamFloat_extractQValueFromFloat(uint32_t floatInput, uint32_t exponent);
static void     Ifx_FRW_ParamFloat_reduceQformatToQFormatMax(
    int16_t              *qFormat,
    Ifx_Math_FractQFormat qFormatMax,
    uint16_t             *qValue);
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_checkMinFract16Q(
    Ifx_ParamTable_Result oldResponse,
    Ifx_Math_Fract16Q     valueQ,
    Ifx_Math_Fract16Q     min);
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_checkMaxFract16Q(
    Ifx_ParamTable_Result oldResponse,
    Ifx_Math_Fract16Q     valueQ,
    Ifx_Math_Fract16Q     max);
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_setFract16(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    Ifx_Math_Fract16              value);
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_setFract16Q(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    Ifx_Math_Fract16Q             value);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

/** Read Fract16 or Fract16Q values from components and converts them to float for transmission.
 */
Ifx_ParamTable_Result Ifx_FRW_ParamFloat_read(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    uint32_t                     *pFloatResult)
{
    Ifx_Math_Fract16Q     fract16Q;
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;

    if (paramEntry.maxSubIndex != 0)
    {
        //TODO(mbr): Not implemented yet
        (void)subIndex;
        *pFloatResult = 0;
        responseCode  = Ifx_ParamTable_Result_General;
    }

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        if (paramEntry.bits.sizeDU == 1) /* dataTypeDU is 2 byte Fract16 with fixed qFormat q15*/
        {
            fract16Q.qFormat = Ifx_Math_FractQFormat_q15;
            fract16Q.value   = Ifx_FRW_ParamFloat_getFract16(paramEntry);
        }
        else if (paramEntry.bits.sizeDU == 3) /* dataTypeDU is 4 byte Fract16Q with variable qFormat*/
        {
            fract16Q = Ifx_FRW_ParamFloat_getFract16Q(paramEntry);
        }
        else
        {
            responseCode = Ifx_ParamTable_Result_InvalidAttribute;
        }

        if (responseCode == Ifx_ParamTable_Result_NoError)
        {
            *pFloatResult = Ifx_FRW_ParamFloat_f16QToFloat(fract16Q);
        }
    }

    return responseCode;
}


/* polyspace-begin MISRA-C3:11.1 [Justified:Low] "Purpose of following functions is to cast get and set functions back
 * into their original type using a type configuration in paramEntry. Then call them to access a parameter in the
 * system. Only alternative would be generating switch structures mentioning get and set functions explicitly.
 * But this is currently not supported by paramTable generator." */

/* polyspace-begin DEFECT:FUNC_CAST [Justified:Low] "See justification MISRA-C3:11.1" */
static Ifx_Math_Fract16 Ifx_FRW_ParamFloat_getFract16(Ifx_FRW_ParamTable_paramEntry paramEntry)
{
    Ifx_Math_Fract16 value;

    if (paramEntry.getParam == NULL)
    {
        value = *((Ifx_Math_Fract16 *)paramEntry.address);
    }
    else
    {
        if (paramEntry.bits.multiInstance == true)
        {
            value = ((getFunc_self_f16)paramEntry.getParam)(paramEntry.instance);
        }
        else
        {
            value = ((getFunc_f16)paramEntry.getParam)();
        }
    }

    return value;
}


static Ifx_Math_Fract16Q Ifx_FRW_ParamFloat_getFract16Q(Ifx_FRW_ParamTable_paramEntry paramEntry)
{
    Ifx_Math_Fract16Q value;

    if (paramEntry.getParam == NULL)
    {
        value = *((Ifx_Math_Fract16Q *)paramEntry.address);
    }
    else
    {
        if (paramEntry.bits.multiInstance == true)
        {
            value = ((getFunc_self_f16Q)paramEntry.getParam)(paramEntry.instance);
        }
        else
        {
            value = ((getFunc_f16Q)paramEntry.getParam)();
        }
    }

    return value;
}


/* polyspace-end MISRA-C3:11.1 */
/* polyspace-end DEFECT:FUNC_CAST */
uint32_t Ifx_FRW_ParamFloat_f16QToFloat(Ifx_Math_Fract16Q input)
{
    uint32_t mantissa    = 0;
    uint32_t exponent    = 0;
    uint32_t sign        = 0;
    uint32_t floatResult = 0;

    if (input.value > 0)
    {
        uint32_t shifted_qValue = (uint32_t)input.value;

        /* Prepare exponent.
         * We have to remove leading zeros / limitation to q31 first.
         * e.g.
         * float 2^-31 -> value = 16384 qFormat = 45
         * with limitation to q31 -> value = 1 qFormat = 31
         */
        uint8_t leadingZeros = Ifx_Math_Intrinsics_Clz((uint32_t)input.value) - IFX_FRW_CLZ_OFFSET;
        shifted_qValue = shifted_qValue << leadingZeros;
        exponent       = IFX_FRW_QFORMAT_OFFSET - ((uint32_t)input.qFormat + leadingZeros);

        /* Prepare mantissa.
         * Mask sign bit and MSB of value. MSB is always 1 and not stored in float mantissa.
         * Fill 23bit float mantissa with remaining 14 bits of value.
         */
        mantissa = (shifted_qValue & IFX_FRW_FLOAT_VALUE_MASK) << IFX_FRW_FLOAT_SHIFTS_MANTISSA;

        /* The sign is always 0 (positive values). */
        sign = 0;
    }
    else if (input.value < 0)
    {
        /* Negative numbers are limited to -0. */
        sign = 1;
    }
    else
    {}

    /* Provide result. */
    floatResult |= (uint32_t)(sign << IFX_FRW_FLOAT_SHIFTS_SIGN);
    floatResult |= (uint32_t)(exponent << IFX_FRW_FLOAT_SHIFTS_EXPONENT) | (uint32_t)(mantissa);

    return floatResult;
}


Ifx_ParamTable_Result Ifx_FRW_ParamFloat_write(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    uint8_t                      *inputBuffer)
{
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;
    uint32_t              floatInput;

    /* For future use */
    (void)subIndex;

    if (paramEntry.maxSubIndex != 0)
    {
        return Ifx_ParamTable_Result_UnsupportedAccess;
    }

    /* copy inputBuffer into a word aligned unint32_t variable */
    memcpy((void *)&floatInput, (void *)inputBuffer, sizeof(floatInput));

    if (paramEntry.bits.sizeDU == 1)     /* Fract16 with fixed Q15 format */
    {
        responseCode = Ifx_FRW_ParamFloat_writeFract16(paramEntry, floatInput);
    }
    else if (paramEntry.bits.sizeDU == 3)     /* Fract16Q with variable Q format */
    {
        responseCode = Ifx_FRW_ParamFloat_writeFract16Q(paramEntry, floatInput);
    }
    else
    {
        responseCode = Ifx_ParamTable_Result_InvalidAttribute;
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_writeFract16(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint32_t                      floatInput)
{
    Ifx_Math_Fract16Q     fract16Q;
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;
    responseCode = Ifx_FRW_ParamFloat_floatToF16Q(floatInput,
        Ifx_Math_FractQFormat_q15,
        Ifx_Math_FractQFormat_q15,
        &fract16Q);

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        /* Limits are given as Ifx_Math_Fract16Q but with fixed qFormat 15 */
        if ((paramEntry.fMin_DU.qFormat != Ifx_Math_FractQFormat_q15)
            || (paramEntry.fMax_DU.qFormat != Ifx_Math_FractQFormat_q15))
        {
            responseCode = Ifx_ParamTable_Result_InvalidAttribute;
        }
        else
        {
            responseCode = Ifx_FRW_ParamFloat_checkMinFract16Q(responseCode, fract16Q, paramEntry.fMin_DU);
            responseCode = Ifx_FRW_ParamFloat_checkMaxFract16Q(responseCode, fract16Q, paramEntry.fMax_DU);
        }
    }

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        responseCode = Ifx_FRW_ParamFloat_setFract16(paramEntry, fract16Q.value);
    }

    return responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_writeFract16Q(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint32_t                      floatInput)
{
    Ifx_Math_Fract16Q     fract16Q;
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;
    responseCode = Ifx_FRW_ParamFloat_floatToF16Q(floatInput,
        IFX_FRW_PARAMTABLE_QFORMAT_MIN,
        IFX_FRW_PARAMTABLE_QFORMAT_MAX,
        &fract16Q);

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        responseCode = Ifx_FRW_ParamFloat_checkMinFract16Q(responseCode, fract16Q, paramEntry.fMin_DU);
        responseCode = Ifx_FRW_ParamFloat_checkMaxFract16Q(responseCode, fract16Q, paramEntry.fMax_DU);
    }

    if (responseCode == Ifx_ParamTable_Result_NoError)
    {
        responseCode = Ifx_FRW_ParamFloat_setFract16Q(paramEntry, fract16Q);
    }

    return responseCode;
}


Ifx_ParamTable_Result Ifx_FRW_ParamFloat_floatToF16Q(
    uint32_t              input,
    Ifx_Math_FractQFormat qFormatMin,
    Ifx_Math_FractQFormat qFormatMax,
    Ifx_Math_Fract16Q    *result)
{
    uint32_t              exponent;
    uint32_t              sign;
    int16_t               qFormat;
    uint16_t              qValue;
    Ifx_ParamTable_Result responseCode = Ifx_ParamTable_Result_NoError;

    /* Extract sign from float value. */
    sign = (IFX_FRW_FLOAT_MASK_SIGN & input) >> IFX_FRW_FLOAT_SHIFTS_SIGN;

    /* Negative values are currently not supported. */
    if (sign != 0)
    {
        responseCode    = Ifx_ParamTable_Result_ValueLow;
        result->qFormat = Ifx_Math_FractQFormat_q0;
        result->value   = 0;
    }
    else
    {
        /* Extract the exponent from float value and right-align it. */
        exponent = (IFX_FRW_FLOAT_MASK_EXPONENT & input) >> IFX_FRW_FLOAT_SHIFTS_EXPONENT;

        /* Determine the Q-format.
         * Based on the following values there is an offset to be
         * taken into account to get the desired Q-format:
         *
         * float | exponent | desired Q-format
         * ------+----------+-----------------
         *     1 |  127     | 14
         *     2 |  128     | 13
         *     4 |  129     | 12
         *   ... |  ...     | ...
         */
        qFormat = IFX_FRW_QFORMAT_OFFSET - (int16_t)exponent;

        /* qFormat is to small when input is too large. */
        if (qFormat < (int16_t)qFormatMin)
        {
            responseCode    = Ifx_ParamTable_Result_ValueHigh;
            result->qFormat = Ifx_Math_FractQFormat_q0;
            result->value   = INT16_MAX;
        }
        else
        {
            qValue = Ifx_FRW_ParamFloat_extractQValueFromFloat(input, exponent);

            /* Handle very small values close to 0 and +0 and reduce qFormat to qFormatMax*/
            Ifx_FRW_ParamFloat_reduceQformatToQFormatMax(&qFormat, qFormatMax, &qValue);

            /* Provide return value. */
            result->qFormat = (Ifx_Math_FractQFormat)qFormat;
            result->value   = (Ifx_Math_Fract16)qValue;
        }
    }

    return responseCode;
}


static uint16_t Ifx_FRW_ParamFloat_extractQValueFromFloat(uint32_t floatInput, uint32_t exponent)
{
    /* float mantissa has 23 bits we extract 14 MSB right align it in qValue. */
    uint32_t mantissa = IFX_FRW_FLOAT_MASK_MANTISSA & floatInput;
    uint16_t qValue   = (uint16_t)(mantissa >> IFX_FRW_FLOAT_SHIFTS_MANTISSA);

    /* Add an MSB. This is always 1 in float IEEE and therefore omitted in float mantissa.
     * Only when exponent is 0 and mantissa is 0 the implicit mantissa bit is omitted.
     */
    if ((exponent != 0)
        || (mantissa != 0))
    {
        qValue = (uint16_t)qValue + IFX_FRW_MANTISSA_OFFSET;
    }

    /* Round qValue LSB depending on the next lower bit in float mantissa */
    uint16_t nextLowerBit = (uint16_t)(mantissa >> (IFX_FRW_FLOAT_SHIFTS_MANTISSA - 1) & 0x1u);
    qValue |= nextLowerBit;

    return qValue;
}


static void Ifx_FRW_ParamFloat_reduceQformatToQFormatMax(
    int16_t              *qFormat,
    Ifx_Math_FractQFormat qFormatMax,
    uint16_t             *qValue)
{
    /* Handle very small values close to 0 and +0 */
    if (*qFormat > (int16_t)qFormatMax)
    {
        *qValue >>= (uint16_t)*qFormat - (uint16_t)qFormatMax;
        *qFormat  = (int16_t)qFormatMax;
    }
}


static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_checkMinFract16Q(
    Ifx_ParamTable_Result oldResponse,
    Ifx_Math_Fract16Q     valueQ,
    Ifx_Math_Fract16Q     min)
{
    Ifx_ParamTable_Result response = oldResponse;

    /* 1. Assumption for this comparison is that there are no leading zeros in value. Always best qFormat is used.
     *  e.g. value=1  qFormat=q0 is invalid best qFormat is value=16384 qFormat=q14
     *  2. Negative numbers are not supported.
     */
    if (valueQ.qFormat > min.qFormat)
    {
        response = Ifx_ParamTable_Result_ValueLow;
    }
    else if (valueQ.qFormat == min.qFormat)
    {
        if (valueQ.value < min.value)
        {
            response = Ifx_ParamTable_Result_ValueLow;
        }
    }
    else
    {}

    return response;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_checkMaxFract16Q(
    Ifx_ParamTable_Result oldResponse,
    Ifx_Math_Fract16Q     valueQ,
    Ifx_Math_Fract16Q     max)
{
    Ifx_ParamTable_Result response = oldResponse;

    /* 1. Assumption for this comparison is that there are no leading zeros in value. Always best qFormat is used.
     *  e.g. value=1  qFormat=q0 is invalid best qFormat is value=16384 qFormat=q14
     *  2. Negative numbers are not supported.
     */
    if (valueQ.qFormat < max.qFormat)
    {
        response = Ifx_ParamTable_Result_ValueHigh;
    }
    else if (valueQ.qFormat == max.qFormat)
    {
        if (valueQ.value > max.value)
        {
            response = Ifx_ParamTable_Result_ValueHigh;
        }
    }
    else
    {}

    return response;
}


/* polyspace-begin MISRA-C3:11.1 [Justified:Low] "Purpose of following functions is to cast get and set functions back
 * into there
 * original type using a type configuration in paramEntry. Then call them to access a parameter in the system.
 * Only alternative would be generating switch structures mentioning get and set functions explicitly.
 * But this is currently not supported by paramTable generator." */
static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_setFract16(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    Ifx_Math_Fract16              value)
{
    Ifx_Result responseCode = Ifx_Result_NoError;

    if (paramEntry.setParam == NULL)
    {
        *((Ifx_Math_Fract16 *)paramEntry.address) = value;
    }
    else
    {
        if (paramEntry.bits.multiInstance == true)
        {
            responseCode = ((setFunc_self_f16)paramEntry.setParam)(paramEntry.instance, value);
        }
        else
        {
            responseCode = ((setFunc_f16)paramEntry.setParam)(value);
        }
    }

    return (Ifx_ParamTable_Result)responseCode;
}


static Ifx_ParamTable_Result Ifx_FRW_ParamFloat_setFract16Q(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    Ifx_Math_Fract16Q             value)
{
    Ifx_Result responseCode = Ifx_Result_NoError;

    if (paramEntry.setParam == NULL)
    {
        *((Ifx_Math_Fract16Q *)paramEntry.address) = value;
    }
    else
    {
        if (paramEntry.bits.multiInstance == true)
        {
            responseCode = ((setFunc_self_f16Q)paramEntry.setParam)(paramEntry.instance, value);
        }
        else
        {
            responseCode = ((setFunc_f16Q)paramEntry.setParam)(value);
        }
    }

    return (Ifx_ParamTable_Result)responseCode;
}


/* polyspace-end MISRA-C3:11.1 [Justified:Low] */
/* polyspace-end CODE-METRIC:RETURN*/
/* polyspace-end GUIDELINE:SC16*/
