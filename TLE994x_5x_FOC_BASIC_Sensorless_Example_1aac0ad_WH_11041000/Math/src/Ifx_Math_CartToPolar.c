/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

#include "Ifx_Math_CartToPolar.h"

#include "Ifx_Compiler.h"
#include "Ifx_Math_Add.h"
#include "Ifx_Math_Atan2.h"
#include "Ifx_Math_MulShR.h"
#include "Ifx_Math_Sqrt.h"

__USED Ifx_Math_PolarFract16 Ifx_Math_CartToPolar_F16(Ifx_Math_CmpFract16 cartesian)
{
    Ifx_Math_Fract16      abscissa;
    Ifx_Math_Fract16      ordinate;
    Ifx_Math_PolarFract16 polar;
    Ifx_Math_Fract32      squaredAbscissa;
    Ifx_Math_Fract32      squaredOrdinate;
    Ifx_Math_Fract16      squaredAmplitude;

    /* Storing the abscissa and ordinate into local variables */
    abscissa = cartesian.real;
    ordinate = cartesian.imag;

    /* Get angle from arctangent */
    polar.angle = Ifx_Math_Atan2_F16(ordinate, abscissa);

    /* Calculate amplitude */
    squaredAbscissa  = Ifx_Math_MulShR_F32_F16F16(abscissa, abscissa, 15);
    squaredOrdinate  = Ifx_Math_MulShR_F32_F16F16(ordinate, ordinate, 15);
    squaredAmplitude = Ifx_Math_Add_F32(squaredAbscissa, squaredOrdinate);
    polar.amplitude  = Ifx_Math_Sqrt_F16(squaredAmplitude);

    return polar;
}
