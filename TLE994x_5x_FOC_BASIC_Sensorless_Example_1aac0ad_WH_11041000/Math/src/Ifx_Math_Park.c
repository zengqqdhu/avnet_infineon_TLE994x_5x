/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

#include "Ifx_Math_Park.h"

#include "Ifx_Compiler.h"
#include "Ifx_Math_Add.h"
#include "Ifx_Math_Mul.h"
#include "Ifx_Math_Sub.h"

__WEAK Ifx_Math_CmpFract16 Ifx_Math_Park_F16(Ifx_Math_CmpFract16 alphaBeta, SinCos sinCos)
{
    Ifx_Math_Fract16    alphaSin;
    Ifx_Math_Fract16    alphaCos;
    Ifx_Math_Fract16    betaSin;
    Ifx_Math_Fract16    betaCos;
    Ifx_Math_CmpFract16 dq;
    alphaSin = Ifx_Math_Mul_F16(alphaBeta.real, sinCos.sin);
    alphaCos = Ifx_Math_Mul_F16(alphaBeta.real, sinCos.cos);
    betaSin  = Ifx_Math_Mul_F16(alphaBeta.imag, sinCos.sin);
    betaCos  = Ifx_Math_Mul_F16(alphaBeta.imag, sinCos.cos);
    dq.real  = Ifx_Math_Add_F16(alphaCos, betaSin);
    dq.imag  = Ifx_Math_Sub_F16(betaCos, alphaSin);

    return dq;
}
