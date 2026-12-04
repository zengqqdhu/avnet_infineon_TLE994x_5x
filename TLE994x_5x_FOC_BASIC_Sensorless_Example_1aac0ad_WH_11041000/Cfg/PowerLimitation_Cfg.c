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
 * \file PowerLimitation_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/PowerLimitation.py
 *          class:       PowerLimitation
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "PowerLimitation.h"
#include "stdint.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
PowerLimitation_Param g_powerLimitationParam =
    {
        .phaseRes           = 5734,  /**< phaseRes_DU */
        .supplyCurrentLimit = 21844, /**< supplyCurrentLimit_DU */
        .recCurrentLimit    = 21844, /**< recCurrentLimit_DU */
    };
/* *INDENT-ON* */
