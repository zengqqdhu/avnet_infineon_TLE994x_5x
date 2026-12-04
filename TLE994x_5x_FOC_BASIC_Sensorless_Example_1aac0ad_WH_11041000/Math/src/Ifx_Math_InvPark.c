/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

#include "Ifx_Math_InvPark.h"
#include "Ifx_Math_Mul.h"
#include "Ifx_Math_Sub.h"
#include "Ifx_Math_Add.h"

Ifx_Math_CmpFract16 Ifx_Math_InvPark_F16(Ifx_Math_CmpFract16 dq, SinCos sinCos)
{
    Ifx_Math_Fract16    dSin;
    Ifx_Math_Fract16    dCos;
    Ifx_Math_Fract16    qSin;
    Ifx_Math_Fract16    qCos;
    Ifx_Math_CmpFract16 alphaBeta;
    dSin           = Ifx_Math_Mul_F16(dq.real, sinCos.sin);
    dCos           = Ifx_Math_Mul_F16(dq.real, sinCos.cos);
    qSin           = Ifx_Math_Mul_F16(dq.imag, sinCos.sin);
    qCos           = Ifx_Math_Mul_F16(dq.imag, sinCos.cos);
    alphaBeta.real = Ifx_Math_Sub_F16(dCos, qSin);
    alphaBeta.imag = Ifx_Math_Add_F16(qCos, dSin);

    return alphaBeta;
}
