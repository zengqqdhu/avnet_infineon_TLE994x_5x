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
 * \file Ifx_Math_BEMFSigConverter_F16_types.h
 * \brief This header file contains data type definitions for the BEMFSigConverter.
 */

#ifndef IFX_MATH_BEMF_SIGCONVERTER_F16_TYPES_H
#define IFX_MATH_BEMF_SIGCONVERTER_F16_TYPES_H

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
typedef enum Ifx_Math_BEMFSigConverter_F16_State
{
    Ifx_Math_BEMFSigConverter_F16_State_init                      = 0, /**<Initialization state */
    Ifx_Math_BEMFSigConverter_F16_State_off                       = 1, /**<Off state */
    Ifx_Math_BEMFSigConverter_F16_State_waitUntilOneRotation      = 2, /**<Wait until one rotation state */
    Ifx_Math_BEMFSigConverter_F16_State_initializeAngleEstimation = 3, /**<Initialize angle estimation state */
    Ifx_Math_BEMFSigConverter_F16_State_continuousEstimation      = 4, /**<Continuous estimation state */
} Ifx_Math_BEMFSigConverter_F16_State;

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_BEMFSigConverter_F16_Param
{
    /**
     * Period in which the BEMF Signal Converter is executed
     */
    int16_t bemfSamplingTime_us;

    /**
     * Permanent magnet flux, normalized
     */
    Ifx_Math_Fract16 permanentMagnetFluxQ15;

    /**
     * Lower limit for the speed which is used to calculate the BEMFVoltageAmplitude. This is a protection to have a
     * minimum voltage amplitude which stabilizes the flux estimator output angle at very low speed. Otherwise the flux
     * estimator speed could drift away.
     */
    Ifx_Math_Fract16 standstillThresholdSpeedQ15;

    /**
     * Base electrical speed, normalized
     */
    Ifx_Math_Fract16Q baseElecSpeed_rpus;

    /**
     * Sector change counts which have to be awaited while the BEMF SigConverter state machine is
     * in state initializeAngleEstimation
     */
    uint8_t stabilizationSectorChanges;
} Ifx_Math_BEMFSigConverter_F16_Param;

/**
 * \brief Data structure that contains the output of the component instance.
 */
typedef struct Ifx_Math_BEMFSigConverter_F16_Output
{
    /**
     * Estimated BEMF voltage
     */
    Ifx_Math_PolarFract16 bemfVoltage;
} Ifx_Math_BEMFSigConverter_F16_Output;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_BEMFSigConverter_F16
{
    /**
     * Pointer to the parameter structure containing the configuration of this component
     */
    Ifx_Math_BEMFSigConverter_F16_Param *param;

    /**
     * Accumulates the angle over time to extrapolate the voltage angle between two sector borders
     */
    uint32_t angleAccumulatorQ32;

    /**
     * Stores the initial estimated angle in between 0 and 2*pi, normalized to 0 to 2^32 format
     */
    uint32_t initialRotorAngle;

    /**
     * Contains the output of the component instance
     */
    Ifx_Math_BEMFSigConverter_F16_Output output;

    /**
     * This counter is used by the calculateBEMFVoltageAngle API to count the number of executions of this function
     * during one full rotation of the rotor. Its value is then used to calculate the initial speed of the rotor.
     * The counter never gets negative, but is chosen as signed integer because it is used in the calculation of the
     * initial speed, which is a signed integer.
     */
    int16_t executionCounterDuringOneRotation;

    /**
     * BEMF sampling time in Q15 format used for the calculation of the BEMF voltage angle
     */
    Ifx_Math_Fract16 bemfSamplingTimeQ15;

    /**
     * Stores the initial estimated speed, normalized
     */
    Ifx_Math_Fract16 initialSpeedQ15;

    /**
     * Stores the normalized input speed which is used for the calculation of the BEMF voltage amplitude and the
     * continuous estimation of the BEMF voltage angle
     */
    Ifx_Math_Fract16 speedQ15;

    /**
     * Stores the sector number which was passed in the previous call of the calculateBEMFVoltageAngle API. It is used
     * to detect a sector change.
     */
    uint8_t previousSectorNumber;

    /**
     * Stores the total number of detected sector changes
     */
    uint8_t sectorChangeCounter;

    /**
     * State of the component instance
     */
    Ifx_Math_BEMFSigConverter_F16_State state;

    /**
     * Stores the enable input of the component instance
     */
    bool enable;

    /**
     * Stores the input flag which indicates the speed (rotation) direction
     */
    bool speedIsPositive;
} Ifx_Math_BEMFSigConverter_F16;

#endif /* IFX_MATH_BEMF_SIGCONVERTER_F16_TYPES_H */
