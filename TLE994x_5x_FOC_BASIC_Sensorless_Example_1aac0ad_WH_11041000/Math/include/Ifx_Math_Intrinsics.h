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
 * \file Ifx_Math_Intrinsics.h
 * \brief Provides compiler abstraction for intrinsic functions.
 */

#ifndef IFX_MATH_INTRINSICS_H
#define IFX_MATH_INTRINSICS_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 *  \brief Count leading zeros in int
 *
 *  \param [in] value to count leading zeros for
 *
 *  \return Number of leading zeros
 */
static inline uint8_t Ifx_Math_Intrinsics_Clz(uint32_t value);

/**
 * \brief Signed Saturate
 *
 *  \param [in] value 32-bit signed fractional number to be saturated
 *
 *  \return 16-bit saturated value of the input
 *
 */
static inline Ifx_Math_Fract16 Ifx_Math_Intrinsics_Sat_F16_F32(Ifx_Math_Fract32 value);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

/*
 * Arm Cortex-M targets
 */
#if defined(__arm__)

#include "cmsis_compiler.h"

static inline uint8_t Ifx_Math_Intrinsics_Clz(uint32_t value)
{
    return __CLZ(value);
}


static inline Ifx_Math_Fract16 Ifx_Math_Intrinsics_Sat_F16_F32(Ifx_Math_Fract32 value)
{
    /* polyspace +2 MISRA2012:9.1 [Justified:Low] "Caused by assembly instruction in the function __SSAT provided by
     * CMSIS package." */
    return (Ifx_Math_Fract16)(__SSAT(value, 16));
}


/*
 * Tasking Aurix Compiler
 */
#elif defined(__TASKING__)

static inline uint8_t Ifx_Math_Intrinsics_Clz(uint32_t value)
{
    return __clz(value);
}


static inline Ifx_Math_Fract16 Ifx_Math_Intrinsics_Sat_F16_F32(Ifx_Math_Fract32 value)
{
    return (Ifx_Math_Fract16)__sath(value);
}


#else

/* Unknown compiler, use C implementation as default */
static inline uint8_t Ifx_Math_Intrinsics_Clz(uint32_t value)
{
    /* If value is zero, all 32 bits are zero. */
    if (value == 0U)
    {
        return 32U;
    }

    /* Zero counter */
    uint32_t numberOfZeros = 0U;

    /* Mask for checking if the leading position is zero. */
    uint32_t mask = 0x80000000U;

    /* Check if leading bit position is zero, for
     * Example 1: value = 0b0100 0001
     *            mask  = 0b1000 0000
     *            result: (value & mask) = 0
     *            -> Enter the loop.
     *
     * Example 2: value = 0b1100 0001
     *            mask  = 0b1000 0000
     *            result: (value & mask) = 1
     *            -> Leave the loop and return the numberOfZero count. */
    while ((value & mask) == 0U)
    {
        numberOfZeros += 1U;
        value          = value << 1U;
    }

    return numberOfZeros;
}


/* polyspace-begin MISRA-C3:10.1 [Justified:Low] "Right shift of signed integers is used for better performance and
 * justified since arithmetic shift is supported on all target architectures/compilers." */
static inline Ifx_Math_Fract16 Ifx_Math_Intrinsics_Sat_F16_F32(Ifx_Math_Fract32 value)
{
    Ifx_Math_Fract16 valueSaturated;

    /* The indicator extracts the sign and potential overflow status from the upper 16 bits. It is...
     * ... larger than 0 or smaller than -1 if x does not fit into 16-bit signed integer
     * ... 0 if x is positive and fits into 16-bit signed integer
     * ... -1 if x is negative and fits into 16-bit signed integer */
    Ifx_Math_Fract32 upperBitsSignOrOverflowIndicator = (Ifx_Math_Fract32)(value >> 16);

    /* The indicator extracts the sign of the lower 16 bits.
     * Example x =  10000: Casting does not change its representation, and right-shifting results in 0
     * Example x = -10000: Casting does not change its representation, and right shifting results in -1 */
    Ifx_Math_Fract32 lowerBitsSignIndicator = ((Ifx_Math_Fract16)value) >> 15;

    /* The value of x does not need to be saturated if...
     * ... both indicators are 0 meaning that x is positive and fits into 32-bit signed integer
     * ... both indicators are -1 meaning that x is negative and fits into 32-bit signed integer */
    if (upperBitsSignOrOverflowIndicator == lowerBitsSignIndicator)
    {
        valueSaturated = (Ifx_Math_Fract16)value;
    }
    else
    {
        Ifx_Math_Fract32 signBit = (Ifx_Math_Fract32)(value >> 31);

        /* 0x7FFF is the maximum positive value for a 16-bit signed integer. XORing (^) this with the sign bit gives
         * 0x7FFF if x was positive, or 0x8000 if x was negative, which represents the most negative value in
         * 32-bit signed integer. */
        valueSaturated = IFX_MATH_FRACT16_MAX ^ signBit;
    }

    return valueSaturated;
}


/* polyspace-end MISRA-C3:10.1 [Justified:Low] "Right shift of signed integers is used for better performance and
 * justified since arithmetic shift is supported on all target architectures/compilers." */

#endif

#endif /* IFX_MATH_INTRINSICS_H */
