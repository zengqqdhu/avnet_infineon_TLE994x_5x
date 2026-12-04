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
 * \file Ifx_MAS_Modulator_F16.h
 * \brief This module gives the declaration of the functions used to implement a modulator.
 */

#ifndef IFX_MAS_MODULATOR_F16_H
#define IFX_MAS_MODULATOR_F16_H
#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_Math.h"
#include "stdbool.h"

typedef enum ModulationMethod
{
    ModulationMethod_SVM,       /* Space Vector Modulation */
    ModulationMethod_TopFlat,   /* Top Flat Modulation */
    ModulationMethod_BottomFlat /* Bottom Flat Modulation */
} ModulationMethod;

/**
 * Contains the module output variables.
 */
typedef struct Modulator_Output
{
    /**
     * Compare values for the switches: first three up count, second three down count
     */
    uint16_t compareValues[6];

    /**
     * Array of  trigger events
     */
    uint16_t triggerTimes[2];

    /**
     * Structure to have all different input variables for current reconstruction
     */
    Ifx_Math_CurrentReconstruction_info currentReconstructionInfo;
} Modulator_Output;
typedef struct Modulator_Param
{
    /**
     * Modulation method to be used
     */
    ModulationMethod modulationMethod;

    /**
     * Measurement window
     */
    int16_t measurementWindow;

    /**
     * Distance between the first measurement trigger and the falling edge of the mid pulse
     */
    int16_t distanceFirstMeasurement;

    /**
     * Distance between the second measurement trigger and the falling edge of the mid pulse
     */
    int16_t distanceSecondMeasurement;
} Modulator_Param;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Modulator
{
    /**
     * Pointer to the parameter structure
     */
    Modulator_Param *param;

    /**
     * Contains the module output variables
     */
    Modulator_Output output;

    /**
     * Zero vector factor
     */
    int16_t zeroVectorFactor;
} Modulator;

/**
 *  \brief Initializes the modulator module.
 *
 *  Initialize the state to INIT.
 *  Set the compare values to zero. The first current measurement trigger is initialized to the middle
 *  of the PWM cycle. The second trigger time is initialized to 3/4 of the pwm cycle.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [inout] param Pointer to parameter structure containing configuration of the component
 */
void Modulator_init(Modulator *self, Modulator_Param *param);
void Modulator_execute(Modulator *self, Ifx_Math_CmpFract16 alphaBeta, Ifx_Math_Fract16 dcLinkVoltage);

/**
 *  \brief Get the module output variables.
 *
 *  The output contains:
 *  - Information for the current reconstruction
 *  - 6 compare values in ticks, representing the pattern to be generated
 *  - 2 trigger times in ticks, to be used in the current measurement
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [out] output Structure containing the module output
 */
void Modulator_getOutput(Modulator *self, Modulator_Output *output);
void Modulator_setModulationMethod(Modulator *self, ModulationMethod modulationMethod);

#endif /*IFX_MAS_MODULATOR_F16_H*/
