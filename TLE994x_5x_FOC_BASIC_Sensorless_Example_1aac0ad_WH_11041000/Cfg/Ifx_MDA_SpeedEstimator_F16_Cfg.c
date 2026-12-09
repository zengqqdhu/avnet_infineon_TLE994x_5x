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
 * \file Ifx_MDA_SpeedEstimator_F16_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MDA_SpeedEstimator_F16.py
 *          class:       Ifx_MDA_SpeedEstimator_F16
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MDA_SpeedEstimator_F16.h"
#include "stdint.h"
#include "Ifx_Math.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Ifx_MDA_SpeedEstimator_F16_Param g_speedEstimatorParam =
    {
        .samplingTime = 21840,                        /**< samplingTime_DU */
        /* At 2 ms, 159.155 /s gives approximately unit phase correction near lock. */
        .angleGain    = {.value=20860, .qFormat=16 }, /**< angleGain_TU */
        .speedGain    = {.value=31462, .qFormat=18 }, /**< speedGain_TU */
    };
/* *INDENT-ON* */
