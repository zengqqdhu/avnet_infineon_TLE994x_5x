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
 * \file Ifx_Math_Sqrt.h
 * \brief Provides functions to calculate the fractional square root of a fractional number.
 */

#ifndef IFX_MATH_SQRT_H
#define IFX_MATH_SQRT_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"
#include "Ifx_Math_AdvancedMath_F16_Cfg.h"

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 * \brief Calculate the 16-bit fractional square root of a 16-bit fractional number in the Q15 format.
 *
 * This function calculates the 16-bit fractional square root of a 16-bit fractional radicand in the Q15 format.
 * Negative inputs result in a return value of 0.
 *
 * \param [in] radicand 16-bit fractional radicand in the Q15 format
 * \return  16-bit square root in the Q15 format
 */
Ifx_Math_Fract16 Ifx_Math_Sqrt_F16(Ifx_Math_Fract16 radicand);

#endif /*IFX_MATH_SQRT_H*/
