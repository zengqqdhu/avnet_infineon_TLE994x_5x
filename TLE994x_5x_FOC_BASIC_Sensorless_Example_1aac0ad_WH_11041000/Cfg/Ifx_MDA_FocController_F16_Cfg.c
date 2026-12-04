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
 * \file Ifx_MDA_FocController_F16_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MDA_FocController_F16.py
 *          class:       Ifx_MDA_FocController_F16
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MDA_FocController_F16.h"
#include "Ifx_Math.h"
#include "stdint.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Ifx_MDA_FocController_F16_Param g_focControllerParam =
    {
        .propGain              = {.value=29491, .qFormat=18 }, /**< propGain_TU */
        .integGainSamplingTime = {.value=20644, .qFormat=19 }, /**< integGain_TU */
        .dInductance           = 1715,                         /**< dInductance_DU */
        .qInductance           = 1715,                         /**< qInductance_DU */
        .pmFlux                = 3345,                         /**< pmFlux_DU */
    };
/* *INDENT-ON* */
