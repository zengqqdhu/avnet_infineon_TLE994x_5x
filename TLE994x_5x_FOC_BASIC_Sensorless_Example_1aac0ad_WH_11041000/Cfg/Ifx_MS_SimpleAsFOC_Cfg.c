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
 * \file Ifx_MS_SimpleAsFOC_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MS_SimpleAsFOC.py
 *          class:       Ifx_MS_SimpleAsFOC
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MS_SimpleAsFOC.h"
#include "stdint.h"
#include "Ifx_Math.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Ifx_MS_SimpleAsFOC_Param g_focParam =
    {
        .startUpCurrentQ15              = 2730,                         /**< startUpCurrent_DU */
        .startUpCurrentRampUpRateQ15    = 21,                           /**< startUpCurrentRampUpRate_DU */
        .speedPiPropGain                = {.value=25418, .qFormat=16 }, /**< speedPiPropGain_TU */
        .speedPiIntegGainSamplingTime   = {.value=32535, .qFormat=22 }, /**< speedPiIntegGain_TU */
        .refTorqueUpperLimitQ15         = 31772,                        /**< refTorqueUpperLimit_DU */
        .refTorqueLowerLimitQ15         = -31773,                       /**< refTorqueLowerLimit_DU */
        .refSpeedUpperLimitQ15          = 32759,                        /**< refSpeedUpperLimit_DU */
        .refSpeedLowerLimitQ15          = -32768,                       /**< refSpeedLowerLimit_DU */
        .minimumSpeedThresholdQ15       = 0,                            /**< minimumSpeedThreshold_DU */
        .speedRampUpRateOpenLoopQ30     = 53687,                        /**< speedRampUpRateOpenLoop_DU */
        .speedRampDownRateOpenLoopQ30   = 53687,                        /**< speedRampDownRateOpenLoop_DU */
        .speedRampUpRateClosedLoopQ30   = 268435,                       /**< speedRampUpRateClosedLoop_DU */
        .speedRampDownRateClosedLoopQ30 = 268435,                       /**< speedRampDownRateClosedLoop_DU */
        .qCurrentAtTransitionQ15        = 5461,                         /**< qCurrentAtTransition_DU */
        .transitionSpeedUpQ15           = 4096,                         /**< transitionSpeedUp_DU */
        .transitionSpeedDownQ15         = 4096,                         /**< transitionSpeedDown_DU */
        .initStartupCurrentQ15          = 546,                          /**< initStartupCurrent_DU */
    };
/* *INDENT-ON* */
