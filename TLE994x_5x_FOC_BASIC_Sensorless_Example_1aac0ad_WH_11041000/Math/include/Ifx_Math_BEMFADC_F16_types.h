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
 * \file Ifx_Math_BEMFADC_F16_types.h
 * \brief This header file contains data type definitions for the BEMFADC.
 */

#ifndef IFX_MATH_BEMFADC_F16_TYPES_H
#define IFX_MATH_BEMFADC_F16_TYPES_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
/* C standard library */
#include "stdbool.h"
#include "stdint.h"

/* Motor control library */
#include "Ifx_Math.h"

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/**
 * Module state machine states
 */
typedef enum Ifx_Math_BEMFADC_F16_State
{
    Ifx_Math_BEMFADC_F16_State_init                          = 0, /**<Initialization state */
    Ifx_Math_BEMFADC_F16_State_off                           = 1, /**<Off state */
    Ifx_Math_BEMFADC_F16_State_initMeasureDeltaAngleOverTime = 2, /**<Initialization cycles for speed calculation
                                                                   * state */
    Ifx_Math_BEMFADC_F16_State_measureDeltaAngleOverTime     = 3, /**<Sum up angle increments for speed
                                                                   * calculation state */
    Ifx_Math_BEMFADC_F16_State_continuousEstimation          = 4, /**<Continuous estimation state */
} Ifx_Math_BEMFADC_F16_State;

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_BEMFADC_F16_Param
{
    /**
     * Delta time in preparation of the initial speed calculation, in cycles.
     */
    uint16_t deltaTimeForInitSpeedCalc_cycles;

    /**
     * Reciprocal delta time in preparation of the initial speed calculation, in microseconds.
     */
    Ifx_Math_Fract16Q reciprocalOfDeltaTimeForInitSpeedCalc;

    /**
     * BEMF delay which is to be compensated, in microseconds.
     * This is the time from the BEMF sampling point to the current sampling point, plus the delay of the BEMF voltage
     * vector from sampling by ADC to when it is fed into the flux estimator.
     */
    int16_t bemfDelayToBeCompensated;
} Ifx_Math_BEMFADC_F16_Param;

/**
 * \brief Data structure that contains the output of the component instance.
 */
typedef struct Ifx_Math_BEMFADC_F16_Output
{
    /**
     * Estimated BEMF voltage in stator-fixed polar coordinates
     */
    Ifx_Math_PolarFract16 bemfVoltage;
} Ifx_Math_BEMFADC_F16_Output;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_BEMFADC_F16
{
    /**
     * Pointer to the parameter structure containing the configuration of this component
     */
    Ifx_Math_BEMFADC_F16_Param *param;

    /**
     * Contains the output of the component instance
     */
    Ifx_Math_BEMFADC_F16_Output output;

    /**
     * Sum of the angle deltas in signed Q16 format, used for the initial speed calculation.
     */
    Ifx_Math_Fract32 angleDeltaSumQ16;

    /**
     * BEMF voltage angle polar uncorrected, used for the initial speed calculation.
     */
    uint32_t bemfVoltagePolarAngleRaw;

    /**
     * Previous BEMF voltage angle polar uncorrected, used for the initial speed calculation.
     */
    uint32_t bemfVoltagePolarAngleRawPrevious;

    /**
     * Stores the initial estimated speed, normalized
     */
    Ifx_Math_Fract16 initialSpeedQ15;

    /**
     * Execution cycle counter for multiple initialization purposes in state machine
     */
    uint16_t executionCycleCounter;

    /**
     * State of the component instance
     */
    Ifx_Math_BEMFADC_F16_State state;

    /**
     * Stores the enable input of the component instance
     */
    bool enable;

    /**
     * Stores flag which indicates whether the BEMF voltage amplitude is above the stall voltage
     */
    bool bemfPolarAmplitudeAboveStallVoltage;
} Ifx_Math_BEMFADC_F16;

#endif /* IFX_MATH_BEMFADC_F16_TYPES_H */
