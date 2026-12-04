/*
 * Copyright (c) 2026 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/**
 * \file Ifx_Math_BEMFADC_F16_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_Math_BEMFADC_F16.py
 *          class:       Ifx_Math_BEMFADC_F16
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math_BEMFADC_F16.h"
#include "stdint.h"
#include "Ifx_Math.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Ifx_Math_BEMFADC_F16_Param g_bemfAdcParam =
    {
        .deltaTimeForInitSpeedCalc_cycles      = 18,                           /**< deltaTimeForInitSpeedCalc_DU */
        .reciprocalOfDeltaTimeForInitSpeedCalc = {.value=27312, .qFormat=13 }, /**< reciprocalOfDeltaTimeForInitSpeedCalc_TU */
        .bemfDelayToBeCompensated              = 1365,                         /**< bemfDelayToBeCompensated_DU */
    };
/* *INDENT-ON* */
