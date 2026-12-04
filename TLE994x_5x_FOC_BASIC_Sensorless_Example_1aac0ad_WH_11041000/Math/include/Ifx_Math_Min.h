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
 * \file Ifx_Math_Min.h
 * \brief Provides functions to determine the minimum of two fractional numbers.
 */

#ifndef IFX_MATH_MIN_H
#define IFX_MATH_MIN_H
#include "Ifx_Math.h"

/**
 *  \brief Calculate the minimum of two 16-bit fractional numbers.
 *
 *  This function calculates the minimum of two 16-bit fractional numbers, x and y.
 *
 *  \param [in] x 16-bit fractional number
 *
 *  \param [in] y 16-bit fractional number
 *
 *  \return Minimum of both 16-bit fractional numbers
 */
static inline Ifx_Math_Fract16 Ifx_Math_Min_F16(Ifx_Math_Fract16 x, Ifx_Math_Fract16 y)
{
    Ifx_Math_Fract16 min;

    if (x < y)
    {
        min = x;
    }
    else
    {
        min = y;
    }

    return min;
}


/**
 *  \brief Calculate the minimum of two 32-bit fractional numbers.
 *
 *  This function calculates the minimum of two 32-bit fractional numbers, x and y.
 *
 *  \param [in] x 32-bit fractional number
 *
 *  \param [in] y 32-bit fractional number
 *
 *  \return Minimum of both 32-bit fractional numbers
 */
static inline Ifx_Math_Fract32 Ifx_Math_Min_F32(Ifx_Math_Fract32 x, Ifx_Math_Fract32 y)
{
    Ifx_Math_Fract32 min;

    if (x < y)
    {
        min = x;
    }
    else
    {
        min = y;
    }

    return min;
}


#endif /*IFX_MATH_MIN_H*/
