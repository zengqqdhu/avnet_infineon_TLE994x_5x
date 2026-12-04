/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

#include "Ifx_Math_CurrentReconstruction.h"
#include "Ifx_Math_Sub.h"
#include "Ifx_Math_Neg.h"

/* polyspace-begin CODE-METRIC:VOCF [Justified:Low] "For readability and performance, switch case implementation is
 * justified"
 * */
Ifx_Math_3PhaseFract16 Ifx_Math_CurrentReconstruction_F16(
    Ifx_Math_CurrentReconstruction_info info,
    Ifx_Math_Fract16                   *currentMeasurements)
{
    /* Local variable for storing the return value */
    Ifx_Math_3PhaseFract16 threePhaseCurr;

    /* Local variables for storing the phase current values */
    Ifx_Math_Fract16       firCurr;
    Ifx_Math_Fract16       secCurr;
    Ifx_Math_Fract16       thrCurr;

    /* According to the asymmetric shifting strategy, the following currents are measured:
     * 1st measurement: Current flowing when the long and mid pulses are high (-> Must be negated) */
    firCurr = Ifx_Math_Neg_F16(currentMeasurements[0]);

    /* 2nd measurement: Current flowing when only the long pulse is high */
    secCurr = currentMeasurements[1];

    /* Subtraction of the measured currents to calculate third phase current */
    thrCurr = Ifx_Math_Sub_F16(currentMeasurements[0], currentMeasurements[1]);

    /* Assign measured currents to phase currents based on the sector number */
    switch (info.sector)
    {
        /* Sector 0 */
        case 0:

            /* first phase current */
            threePhaseCurr.u = secCurr;

            /* second phase current */
            threePhaseCurr.v = thrCurr;

            /* third phase current */
            threePhaseCurr.w = firCurr;
            break;

        /* Sector 1 */
        case 1:
            threePhaseCurr.u = thrCurr;
            threePhaseCurr.v = secCurr;
            threePhaseCurr.w = firCurr;
            break;

        /* Sector 2 */
        case 2:
            threePhaseCurr.u = firCurr;
            threePhaseCurr.v = secCurr;
            threePhaseCurr.w = thrCurr;
            break;

        /* Sector 3 */
        case 3:
            threePhaseCurr.u = firCurr;
            threePhaseCurr.v = thrCurr;
            threePhaseCurr.w = secCurr;
            break;

        /* Sector 4 */
        case 4:
            threePhaseCurr.u = thrCurr;
            threePhaseCurr.v = firCurr;
            threePhaseCurr.w = secCurr;
            break;

        /* Sector 5 */
        default:
            threePhaseCurr.u = secCurr;
            threePhaseCurr.v = firCurr;
            threePhaseCurr.w = thrCurr;
            break;
    }

    return threePhaseCurr;
}


/* polyspace-end CODE-METRIC:VOCF [Justified:Low] "For readability and performance, switch case implementation is
 * justified"
 * */
