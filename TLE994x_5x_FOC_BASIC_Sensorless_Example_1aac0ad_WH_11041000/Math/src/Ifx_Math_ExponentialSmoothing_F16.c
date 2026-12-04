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
#include "Ifx_Math_ExponentialSmoothing_F16.h"

#include "Ifx_Math_Add.h"
#include "Ifx_Math_Mul.h"

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_Math_ExponentialSmoothing_F16_init(Ifx_Math_ExponentialSmoothing_F16 *self, Ifx_Math_Fract16 alpha)
{
    self->p_previousValue = 0;
    Ifx_Math_ExponentialSmoothing_F16_setAlpha(self, alpha);
}


Ifx_Math_Fract16 Ifx_Math_ExponentialSmoothing_F16_execute(
    Ifx_Math_ExponentialSmoothing_F16 *self,
    Ifx_Math_Fract16                   input)
{
    /* Saturation is not needed here since both coefficients are positive, there is no risk of overflow */
    Ifx_Math_Fract16 a = Ifx_Math_Mul_F16(self->alpha, input);
    Ifx_Math_Fract16 b = Ifx_Math_Mul_F16(self->p_oneMinusAlpha, self->p_previousValue);
    self->p_previousValue = Ifx_Math_Add_F16(a, b);

    return self->p_previousValue;
}
