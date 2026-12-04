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
 * \file Modulator_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/Modulator.py
 *          class:       Modulator
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Modulator.h"
#include "stdint.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Modulator_Param g_modulatorParam =
    {
        .modulationMethod          = 0,    /**< modulationMethod_DU */
        .measurementWindow         = 2621, /**< measurementWindow_DU */
        .distanceFirstMeasurement  = 1310, /**< distanceFirstMeasurement_DU */
        .distanceSecondMeasurement = 1310, /**< distanceSecondMeasurement_DU */
    };
/* *INDENT-ON* */
