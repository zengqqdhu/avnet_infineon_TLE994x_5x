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
#include "Ifx_Math_Sqrt.h"
#include "Ifx_Math_Interp1DLut.h"

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* Link to look up table */
static const Ifx_Math_Interp1DLut_Type sqrtInterp1DLut = {
    .data  = &Ifx_Math_AdvancedMath_F16_sqrtTable[0],
    .size  = (((uint16_t)1 << IFX_MATH_ADVANCEDMATH_F16_CFG_SQRT_TABLE_SIZE) + 1),
    .shift = (15 - IFX_MATH_ADVANCEDMATH_F16_CFG_SQRT_TABLE_SIZE),
};

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
Ifx_Math_Fract16 Ifx_Math_Sqrt_F16(Ifx_Math_Fract16 radicand)
{
    Ifx_Math_Fract16 result;

    if (radicand <= 0)
    {
        result = 0;
    }
    else
    {
        result = Ifx_Math_Interp1DLut_F16(radicand, sqrtInterp1DLut);
    }

    return result;
}
