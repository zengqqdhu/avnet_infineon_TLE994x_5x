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
 * \file Ifx_Math_Sq.h
 * \brief Provides functions to calculate the fractional square of a fractional number.
 */

#ifndef IFX_MATH_SQ_H
#define IFX_MATH_SQ_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"
#include "Ifx_Math_Mul.h"

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 * \brief Calculates the 16-bit fractional square of a 16-bit fractional number.
 *
 * This function calculates the 16-bit fractional square of a 16-bit fractional number without saturation and overflow.
 *
 * \param [in] x 16-bit fractional number
 * \return  16-bit square of x
 */
static inline Ifx_Math_Fract16 Ifx_Math_Sq_F16(Ifx_Math_Fract16 x)
{
    return Ifx_Math_Mul_F16(x, x);
}


/**
 * \brief Calculates the 32-bit fractional square of a 32-bit fractional number.
 *
 * This function calculates the 32-bit fractional square of a 32-bit fractional number without saturation and overflow.
 *
 * \param [in] x 32-bit fractional number
 * \return 32-bit square of x
 */
static inline Ifx_Math_Fract32 Ifx_Math_Sq_F32(Ifx_Math_Fract32 x)
{
    return Ifx_Math_Mul_F32(x, x);
}


#endif /*IFX_MATH_SQ_H*/
