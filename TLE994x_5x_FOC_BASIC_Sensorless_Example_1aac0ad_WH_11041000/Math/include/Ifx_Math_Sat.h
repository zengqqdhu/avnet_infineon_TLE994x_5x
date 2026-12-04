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
 * \file Ifx_Math_Sat.h
 * \brief Provides functions which return the value of the input limited between the minimum and the maximum of the
 * return type of the corresponding function.
 */

#ifndef IFX_MATH_SAT_H
#define IFX_MATH_SAT_H

#include "Ifx_Math.h"
#include "Ifx_Math_Intrinsics.h"

/**
 *  \brief Return the value of the 32-bit fractional input limited between
 *  IFX_MATH_FRACT32_MIN and IFX_MATH_FRACT32_MAX
 *
 *  \param [in] x 64-bit signed fractional number
 *
 *  \return 32-bit saturated value of the input
 */
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "Common math library functions are expected to be called multiple
 * times." */
/* polyspace-begin MISRA-C3:10.1 [Justified:Low] "Right shift of signed integers is used for better performance and
 * justified since arithmetic shift is supported on all target architectures/compilers." */
static inline Ifx_Math_Fract32 Ifx_Math_Sat_F32_F64(Ifx_Math_Fract64 x)
{
    Ifx_Math_Fract32 xSaturated;

    /* The indicator extracts the sign and potential overflow status from the upper 32 bits. It is...
     * ... larger than 0 or smaller than -1 if x does not fit into 32-bit signed integer
     * ... 0 if x is positive and fits into 32-bit signed integer
     * ... -1 if x is negative and fits into 32-bit signed integer */
    Ifx_Math_Fract32 upperBitsSignOrOverflowIndicator = (Ifx_Math_Fract32)(x >> 32);

    /* The indicator extracts the sign of the lower 32 bits.
     * Example x =  1000000: Casting does not change its representation, and right-shifting results in 0
     * Example x = -1000000: Casting does not change its representation, and right shifting results in -1 */
    Ifx_Math_Fract32 lowerBitsSignIndicator = ((Ifx_Math_Fract32)x) >> 31;

    /* The value of x does not need to be saturated if...
     * ... both indicators are 0 meaning that x is positive and fits into 32-bit signed integer
     * ... both indicators are -1 meaning that x is negative and fits into 32-bit signed integer */
    if (upperBitsSignOrOverflowIndicator == lowerBitsSignIndicator)
    {
        xSaturated = (Ifx_Math_Fract32)x;
    }
    else
    {
        Ifx_Math_Fract32 signBit = (Ifx_Math_Fract32)(x >> 63);

        /* 0x7FFFFFFF is the maximum positive value for a 32-bit signed integer. XORing (^) this with the sign bit gives
         * 0x7FFFFFFF if x was positive, or 0x80000000 if x was negative, which represents the most negative value in
         * 32-bit signed integer. */
        xSaturated = IFX_MATH_FRACT32_MAX ^ signBit;
    }

    return xSaturated;
}


/* polyspace-end MISRA-C3:10.1 [Justified:Low] "Right shift of signed integers is used for better performance and
 * justified since arithmetic shift is supported on all target architectures/compilers." */
/**
 *  \brief Return the value of the 16-bit fractional input x limited between
 *  IFX_MATH_FRACT16_MIN and IFX_MATH_FRACT16_MAX
 *
 *  \param [in] x 32-bit signed fractional number
 *
 *  \return 16-bit saturated value of the input
 */
static inline Ifx_Math_Fract16 Ifx_Math_Sat_F16_F32(Ifx_Math_Fract32 x)
{
    return (Ifx_Math_Fract16)(Ifx_Math_Intrinsics_Sat_F16_F32(x));
}


/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "Common math library functions are expected to be called multiple
 * times." */

#endif /*IFX_MATH_SAT_H*/
