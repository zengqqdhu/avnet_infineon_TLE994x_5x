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
 * \file Ifx_Math_Max.h
 * \brief Provides functions to determine the maximum of two fractional numbers.
 */

#ifndef IFX_MATH_MAX_H
#define IFX_MATH_MAX_H
#include "Ifx_Math.h"

/**
 *  \brief Calculate the maximum of two 16-bit fractional numbers.
 *
 *  This function calculates the maximum of two 16-bit fractional numbers, x and y.
 *
 *  \param [in] x 16-bit fractional number
 *
 *  \param [in] y 16-bit fractional number
 *
 *  \return Maximum of both 16-bit fractional numbers
 */
static inline Ifx_Math_Fract16 Ifx_Math_Max_F16(Ifx_Math_Fract16 x, Ifx_Math_Fract16 y)
{
    Ifx_Math_Fract16 max;

    if (x > y)
    {
        max = x;
    }
    else
    {
        max = y;
    }

    return max;
}


/**
 *  \brief Calculate the maximum of two 32-bit fractional numbers.
 *
 *  This function calculates the maximum of two 32-bit fractional numbers, x and y.
 *
 *  \param [in] x 32-bit fractional number
 *
 *  \param [in] y 32-bit fractional number
 *
 *  \return Maximum of both 32-bit fractional numbers
 */
static inline Ifx_Math_Fract32 Ifx_Math_Max_F32(Ifx_Math_Fract32 x, Ifx_Math_Fract32 y)
{
    Ifx_Math_Fract32 max;

    if (x > y)
    {
        max = x;
    }
    else
    {
        max = y;
    }

    return max;
}


#endif /*IFX_MATH_MAX_H*/
