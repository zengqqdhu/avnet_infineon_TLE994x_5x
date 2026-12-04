/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

#include "Ifx_Math_Interp1DLut.h"
#include "Ifx_Math_Interp2DLut.h"
#include "Ifx_Math_Add.h"
#include "Ifx_Math_MulShR.h"
#include "Ifx_Math_ShL.h"
#include "Ifx_Math_ShR.h"
#include "Ifx_Math_Sub.h"

/* polyspace-begin CODE-METRIC:VOCF [Justified:Low] "Justified to keep function structure similar to
 * Ifx_Math_Interp1DLUT_F16"
 * */
Ifx_Math_Fract16 Ifx_Math_Interp2DLut_F16(Ifx_Math_Fract16 x, Ifx_Math_Fract16 y, Ifx_Math_Interp2DLut_Type table)
{
    /* Calculate table indices by shifting the inputs according to given shift parameter */
    Ifx_Math_Fract16 yAxisShiftedInput = Ifx_Math_ShR_F16(y, table.shift);
    uint16_t         yAxisTableIndex   = (uint16_t)yAxisShiftedInput;
    Ifx_Math_Fract16 interpOutput;
    Ifx_Math_Fract16 deltaY;

    /* Interpolate along x axis */
    /* *INDENT-OFF* */
    Ifx_Math_Interp1DLut_Type x1Interp1DLut = {
        .data = &table.data[table.dimensionSize * yAxisTableIndex],
        .size = table.dimensionSize,
        .shift = table.shift,
    };
    Ifx_Math_Interp1DLut_Type x2Interp1DLut = {
        .data = &table.data[table.dimensionSize * (yAxisTableIndex + 1)],
        .size = table.dimensionSize,
        .shift = table.shift,
    };
    /* *INDENT-ON* */
    Ifx_Math_Fract16 yTable[2];
    yTable[0] = Ifx_Math_Interp1DLut_F16(x, x1Interp1DLut);
    yTable[1] = Ifx_Math_Interp1DLut_F16(x, x2Interp1DLut);

    /* Interpolate along y axis*/
    /* *INDENT-OFF* */
    Ifx_Math_Interp1DLut_Type yInterp1DLut = {
        .data = &yTable[0],
        .size = 2u,
        .shift = table.shift,
    };
    /* *INDENT-ON* */
    deltaY       = Ifx_Math_Sub_F16(y, Ifx_Math_ShL_F16(yAxisShiftedInput, table.shift));
    interpOutput = Ifx_Math_Interp1DLut_F16(deltaY, yInterp1DLut);

    return interpOutput;
}


/* polyspace-end CODE-METRIC:VOCF [Justified:Low] "Justified to keep function structure similar to
 * Ifx_Math_Interp1DLUT_F16"
 * */
