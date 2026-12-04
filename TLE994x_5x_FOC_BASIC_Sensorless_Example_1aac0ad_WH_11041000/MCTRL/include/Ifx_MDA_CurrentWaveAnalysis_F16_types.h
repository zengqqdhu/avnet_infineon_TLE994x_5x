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
 * \file Ifx_MDA_CurrentWaveAnalysis_F16.h
 * \brief The Current Wave Analysis module.
 */

#ifndef IFX_MDA_CURRENTWAVEANALYSIS_TYPES_F16
#define IFX_MDA_CURRENTWAVEANALYSIS_TYPES_F16

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "Ifx_Math.h"
#include "Ifx_Math_Debouncing.h"
#include "Ifx_Math_ExponentialSmoothing_F16.h"
#include "Ifx_Math_Pi_F16.h"

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/**
 * Rotation Direction
 */
typedef enum Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection
{
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_clockwise        = 0, /**< Clockwise rotation */
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_counterClockwise = 1, /**< Counter-clockwise rotation */
} Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection;

/**
 * Sync Status
 */
typedef enum Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus
{
    Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_undefined = 0, /**< Sync status is undefined */
    Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_inSync    = 1, /**< Sync status is in sync */
    Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_outOfSync = 2, /**< Sync status is out of sync */
} Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus;

/**
 * State of the state machine
 */
typedef enum Ifx_MDA_CurrentWaveAnalysis_F16_State
{
    Ifx_MDA_CurrentWaveAnalysis_F16_State_init                       = 0, /**< Initialization state */
    Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent  = 1, /**< Waiting for the first crossing event */
    Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForSecondCrossingEvent = 2, /**< Waiting for the second crossing event */
} Ifx_MDA_CurrentWaveAnalysis_F16_State;

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * Contains the module output variables.
 */
typedef struct Ifx_MDA_CurrentWaveAnalysis_F16_Output
{
    /**
     * Angle of the output voltage vector in radian, normalized to 0 to 2^32-1
     */
    uint32_t voltageAngle;

    /**
     * Amplitude of the output voltage vector, normalized by BASE_VOLTAGE_V in Q15 format
     */
    Ifx_Math_Fract16 amplitudeQ15;

    /**
     * Estimated speed in rad/s, normalized by BASE_ELEC_SPEED_RADPS in Q15 format
     */
    Ifx_Math_Fract16 estimatedSpeedQ15;

    /**
     * Sync status flag
     */
    Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus syncStatus;
} Ifx_MDA_CurrentWaveAnalysis_F16_Output;

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MDA_CurrentWaveAnalysis_F16_Param
{
    /**
     * Crossing event debounce threshold in cycles. This is used to debounce the crossing event detection.
     * If the threshold is reached, the crossing event is verified and triggers an internal state transition.
     */
    uint32_t crossingEventDebounceThreshold_cycles;

    /**
     * Sync status debounce threshold in cycles. This is used to debounce the sync status detection.
     * If the threshold is reached, the sync status is updated accordingly.
     */
    uint32_t syncStatusDebounceThreshold_cycles;

    /**
     * Timeout in cycles. This is can be calculated from a minimum speed in rpm that the CWA should operate at by using
     * the following formula:
     *   timeout_cycles = 1e6 / ((minimum_speed_rpm / 60) * SAMPLING_TIME_US * 6 * pole_pairs)
     * The division by 6 is due to the fact that the CWA operates 60 electrical degrees per timeout.
     */
    int16_t timeout_cycles;

    /**
     * Minimum speed for the CWA to be able to generate valid outputs, normalized by BASE_MECH_SPEED
     */
    Ifx_Math_Fract16 minimumSpeedQ15;

    /**
     * Minimum current change to detect a crossing event, normalized by BASE_CURRENT. This is used to detect current
     * drifts. If the analysis value does not change by this amount, the drift event is detected.
     */
    Ifx_Math_Fract16 minimumCurrentChangeQ15;

    /**
     * Speed smoothing factor. This is used to smooth the speed estimate by exponential smoothing. This value must be
     * between 0 and 1. A value of 1 means no smoothing, a value of 0 means no change in the speed estimate.
     * The formula for smoothing is:
     *   s_t = factor*x_t + (1-factor)*s_t-1
     * where s_t is the smoothed speed estimate at time t, x_t is the current speed estimate at time t and s_t-1 is the
     * previous smoothed speed estimate.
     */
    Ifx_Math_Fract16 speedSmoothingFactorQ15;

    /**
     * Current Amplitude PI upper limit
     */
    Ifx_Math_Fract16 currentAmplitudePiUpperLimitQ15;

    /**
     * Current Amplitude PI lower limit
     */
    Ifx_Math_Fract16 currentAmplitudePiLowerLimitQ15;

    /**
     * Current Amplitude PI proportional gain
     */
    Ifx_Math_Fract16Q currentAmplitudePiPropGain;

    /**
     * Current Amplitude PI integral gain * sampling time
     */
    Ifx_Math_Fract16Q currentAmplitudePiIntegGainSamplingTime;

    /**
     * Current Amplitude PI antiwindup gain * sampling time
     */
    Ifx_Math_Fract16Q currentAmplitudePiAntiWindupGainSamplingTime;
} Ifx_MDA_CurrentWaveAnalysis_F16_Param;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MDA_CurrentWaveAnalysis_F16
{
    /**
     * Parameter structure
     */
    Ifx_MDA_CurrentWaveAnalysis_F16_Param *param;

    /**
     * Instance of PI for the current amplitude
     */
    Ifx_Math_Pi_F16 p_currentAmplitudePi;

    /**
     * Cycles since last update. The unit is chosen as signed to ease the calculation of the estimated speed, which is a
     * signed value.
     */
    int16_t p_cyclesSinceLastUpdate;

    /**
     * Sync status debouncer in sync
     */
    Ifx_Math_Debouncing p_syncStatusDebouncerInSync;

    /**
     * Sync status debouncer out of sync
     */
    Ifx_Math_Debouncing p_syncStatusDebouncerOutOfSync;

    /**
     * Crossing event debouncer
     */
    Ifx_Math_Debouncing p_crossingEventDebouncer;

    /**
     * Drift event debouncer
     */
    Ifx_Math_Debouncing p_driftEventDebouncer;

    /**
     * Exponential smoothing filter for the estimated speed
     */
    Ifx_Math_ExponentialSmoothing_F16 p_speedSmoothingFilter;

    /**
     * Contains the module output variables
     */
    Ifx_MDA_CurrentWaveAnalysis_F16_Output p_output;

    /**
     * Previous analysis value
     */
    Ifx_Math_Fract16 p_previousAnalysisValueQ15;

    /**
     * Difference between the current and the previous analysis values
     */
    Ifx_Math_Fract16 p_analysisValueDifferenceQ15;

    /**
     * State
     */
    Ifx_MDA_CurrentWaveAnalysis_F16_State p_state;

    /**
     * Rotation direction
     */
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection p_rotationDirection;

    /**
     * Vector index
     */
    uint8_t p_vectorIndex;
} Ifx_MDA_CurrentWaveAnalysis_F16;

#endif /*IFX_MDA_CURRENTWAVEANALYSIS_TYPES_F16*/
