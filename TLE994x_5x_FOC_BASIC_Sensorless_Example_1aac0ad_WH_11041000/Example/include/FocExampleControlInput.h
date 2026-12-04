/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/**
 * \file FocExampleControlInput.h
 * \brief FOC example control input instantiation
 */

#ifndef FOC_EXAMPLE_CONTROL_INPUT_H
#define FOC_EXAMPLE_CONTROL_INPUT_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
typedef struct FocExampleControlInput_Param
{
    /**
     * Enable flag for MS state machine
     */
    bool enable;

    /**
     * Reference speed in RPM
     */
    Ifx_Math_Fract16 referenceSpeed_rpm;

    /**
     * Reset error flag
     */
    bool resetErrors;
}FocExampleControlInput_Param;

#endif /* FOC_EXAMPLE_CONTROL_INPUT_H */
