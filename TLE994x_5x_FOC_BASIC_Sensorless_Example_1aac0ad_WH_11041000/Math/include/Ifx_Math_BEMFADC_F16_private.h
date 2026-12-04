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
 * \file Ifx_Math_BEMFADC_F16_private.h
 * \brief Contains the private declarations of the BEMF ADC.
 */

#ifndef IFX_MATH_BEMFADC_F16_PRIVATE_H
#define IFX_MATH_BEMFADC_F16_PRIVATE_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math_BEMFADC_F16_types.h"

/* C standard library */
#include "stdbool.h"
#include "stdint.h"

/* Motor control library */
#include "Ifx_Math.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/**
 * Init measurement cycle parameter
 */
#define IFX_BEMFADC_F16_P_INIT_MEASUREMENT_CYCLES (2U)

#if IFX_BEMFADC_F16_P_INIT_MEASUREMENT_CYCLES < 2U
#error \
    "The number of initialization cycles must be greater or equal than this value to ensure that previous BEMF angle is set."
#endif

/******************************************************************************/
/*-----------------------Private Unit Specification---------------------------*/
/******************************************************************************/

/**
 * \brief Checks if the BEMF polar voltage amplitude is above defined stall amplitude.
 *
 * \param [in] bemfAmplitudeQ15 BEMF amplitude, normalized with base voltage in Q15 format.
 *
 * \return True if BEMF amplitude is above stall voltage, otherwise it returns false.
 */
static bool Ifx_Math_BEMFADC_F16_p_checkBemfAmplitudeAboveStall(Ifx_Math_Fract16 bemfAmplitudeQ15);

/**
 * \brief Checks if the angle delta sum is monotonic increasing by evaluating the two provided arguments.
 *
 * Monotonic increasing means that the actual angle delta sum is greater or equal than the previous angle delta sum.
 * Monotonic decreasing means that the actual angle delta sum is less than the previous angle delta sum.
 *
 * \param [in] angleDeltaSumActQ16 Current angle delta sum in signed Q16 format
 * \param [in] angleDeltaSumOldQ16 Previous angle delta sum in signed Q16 format
 * \return True if the angle delta sum is monotonic increasing, otherwise it returns false.
 */
static bool Ifx_Math_BEMFADC_F16_p_isMonotonicIncreasingAngleDeltaSum(
    Ifx_Math_Fract32 angleDeltaSumActQ16,
    Ifx_Math_Fract32 angleDeltaSumOldQ16);

/**
 * \brief State machine state initialization.
 */
static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateInit(void);

/**
 * \brief State machine state off.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateOff(Ifx_Math_BEMFADC_F16 *self);

/**
 * \brief State machine state, which initializes the delta angle over time measurement.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] phase BEMF voltage measurements, scaled by the base voltage, represented in Q15
 * \param [in] speedQ15 motor speed normalized represented in Q15
 */
static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateInitMeasureDeltaAngleOverTime(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15);

/**
 * \brief State machine state, which measures the delta angle over time.
 *
 * This is done for following speed initialization, but also plausibilization of the BEMF angle is performed.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] phase BEMF voltage measurements, scaled by the base voltage, represented in Q15
 * \param [in] speedQ15 motor speed normalized represented in Q15
 */
static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateMeasureDeltaAngleOverTime(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15);

/**
 * \brief State machine state continuous estimation.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] phase BEMF voltage measurements, scaled by the base voltage, represented in Q15
 * \param [in] speedQ15 motor speed normalized represented in Q15
 */
static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateContinuousEstimation(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15);

/**
 * \brief Calculates the initial speed based on measured delta angle and defined reciprocal of delta time.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static void Ifx_Math_BEMFADC_F16_p_initialSpeedCalculation(Ifx_Math_BEMFADC_F16 *self);

/**
 * \brief Calculates the speed and delta time dependent angle increment.
 *
 * \param [in] speedQ15 Normalized speed value that has to be used for angle increment calculation.
 * \param [in] deltaTimeQ15 Normalized delta time value that has to be used for angle increment calculation.
 *
 * \return Angle increment (always expressed as a positive angle), normalized to 0 to 2^32 format
 */
static uint32_t Ifx_Math_BEMFADC_F16_p_calcAngleIncrement(Ifx_Math_Fract16 speedQ15, Ifx_Math_Fract16 deltaTimeQ15);

/**
 * \brief Entry function of state initMeasureDeltaAngleOverTime.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static void Ifx_Math_BEMFADC_F16_p_initMeasureDeltaAngleOverTimeEntry(Ifx_Math_BEMFADC_F16 *self);

/**
 * \brief Increments the execution counter and limits its value to datatype maximum.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static void Ifx_Math_BEMFADC_F16_p_incrementExecutionCounter(Ifx_Math_BEMFADC_F16 *self);

/**
 * \brief Checks if the execution counter limit is reached.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] executionCounterLimit Counter limit to be checked
 *
 * \return Returns true, when the execution counter limit parameter is reached, otherwise it returns false.
 */
static bool Ifx_Math_BEMFADC_F16_p_executionCounterLimitReached(
    Ifx_Math_BEMFADC_F16 *self,
    uint16_t              executionCounterLimit);

/**
 * \brief Calculates the BEMF voltage space vector and applies angle corrections.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] phase BEMF voltage measurements, scaled by the base voltage, represented in Q15
 * \param [in] speedQ15 Motor speed normalized represented in Q15
 */
static void Ifx_Math_BEMFADC_F16_p_signalProcessing(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15);
#endif /*IFX_MATH_BEMFADC_F16_PRIVATE_H*/
