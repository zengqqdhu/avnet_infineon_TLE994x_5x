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
 * \file FocExampleControlInput_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/FocExampleControlInput.py
 *          class:       FocExampleControlInput
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "FocExampleControlInput.h"
#include "stdbool.h"
#include "stdint.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
FocExampleControlInput_Param g_focExampleControlInputParam =
    {
        .enable             = false, /**< enable_DU */
        .referenceSpeed_rpm = 0,     /**< referenceSpeed_DU */
        .resetErrors        = false, /**< resetErrors_DU */
    };
/* *INDENT-ON* */
