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
 * \file Ifx_MDA_FluxEstimator_F16.h
 * \brief Estimator for the rotor flux position and speed.
 *
 * This module takes as input the stator voltage and current and outputs the estimated normalized speed and the
 * estimated position of the rotor flux (in radians).
 */

#ifndef IFX_MDA_FLUXESTIMATOR_F16_H
#define IFX_MDA_FLUXESTIMATOR_F16_H
#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_Math.h"
#include "Ifx_Math_LowPass1st_F16.h"
#include "Ifx_Math_PLL_F16.h"
#include "Ifx_MCLTypes.h"

/**
 * Contains the module output variables.
 */
typedef struct Ifx_MDA_FluxEstimator_F16_Output
{
    SinCos sinCos;
} Ifx_MDA_FluxEstimator_F16_Output;

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MDA_FluxEstimator_F16_Param
{
    Ifx_Math_Fract16 samplingTime;
    uint16_t         timeConstant;
    Ifx_Math_Fract16 phaseIndQ15;
    Ifx_Math_Fract16 phaseResQ15;
} Ifx_MDA_FluxEstimator_F16_Param;

/**
 * Modes of the Flux Estimator
 */
typedef enum Ifx_MDA_FluxEstimator_F16_Mode
{
    Ifx_MDA_FluxEstimator_F16_Mode_disable = 0, /**<Estimation is disabled, speed is set to zero and estimated angle is
                                                 * kept at last value*/
    Ifx_MDA_FluxEstimator_F16_Mode_enable  = 1, /**<Speed and angle estimation of the rotor flux is enabled*/
} Ifx_MDA_FluxEstimator_F16_Mode;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MDA_FluxEstimator_F16
{
    /**
     * First order low pass filter for the stator alpha components
     */
    // Ifx_Math_LowPass1st_F16 p_alphaFilter;
    Ifx_Math_Fract16 filterValueAlpha;

    /**
     * First order low pass filter for the stator beta components
     */
    // Ifx_Math_LowPass1st_F16 p_betaFilter;
    Ifx_Math_Fract16 filterValueBeta;

    /**
     * Contains the output variables of the module
     */
    Ifx_MDA_FluxEstimator_F16_Output p_output;

    /**
     * Parameter structure
     */
    Ifx_MDA_FluxEstimator_F16_Param *param;
} Ifx_MDA_FluxEstimator_F16;

/**
 * Global variable which holds default parameter values
 */
extern Ifx_MDA_FluxEstimator_F16_Param Ifx_MDA_FluxEstimator_F16_g_defaultParam;

/**
 *  \brief Initializes the component with default values and configured parameters
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [inout] param Pointer to parameter structure containing configuration of the component
 */
void Ifx_MDA_FluxEstimator_F16_init(Ifx_MDA_FluxEstimator_F16 *self, Ifx_MDA_FluxEstimator_F16_Param *param);

/**
 *  \brief Performs the estimation of the rotor flux rotational speed and position
 *
 *  If the module is enabled, this API performs the speed and angle estimation of
 *  the rotor flux. In case of mode disable, this API does not perform calculations,
 *  but sets the returned speed to zero and the returned estimated angle to the last
 *  value.
 *
 *  Inputs of this API:
 *  <ul>
 *  <li>Stator voltage in stator reference frame, normalized by CFG_BASE_VOLTAGE_V
 *  in Q15 format</li>
 *  <li>Stator current in stator reference frame, normalized by CFG_BASE_CURRENT_A
 *  in Q15 format</li>
 *  </ul>
 *
 *  Outputs of this API:
 *  <ul>
 *  <li>Estimated rotor flux speed, normalized by BASE_ELEC_SPEED_RADPS in Q15
 *  format</li>
 *  <li>Estimated rotor flux angle between 0 and 2*pi, normalized to 0 to
 *  2^32-1</li>
 *  </ul>
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] statorVoltage Structure containing the normalized stator voltage, in 1Q15 format
 *  \param [in] statorCurrent Structure containing the normalized stator current, in 1Q15 format
 */
void Ifx_MDA_FluxEstimator_F16_execute(
    Ifx_MDA_FluxEstimator_F16 *self,
    Ifx_Math_CmpFract16        statorVoltage,
    Ifx_Math_CmpFract16        statorCurrent);

/**
 *  \brief Gets the output struct of the component
 *
 *  The output contains the estimated speed, represented in Q15, and the estimated
 *  flux angle.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [out] output Structure containing the module outputs
 */
static inline void Ifx_MDA_FluxEstimator_F16_getOutput(
    Ifx_MDA_FluxEstimator_F16        *self,
    Ifx_MDA_FluxEstimator_F16_Output *output)
{
    *output = self->p_output;
}


/**
 * \brief Resets the voltage integrators
 *
 * Reset the voltage integrators for the stator alpha and beta components by calling the respective Math APIs.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MDA_FluxEstimator_F16_resetVoltageIntegrators(Ifx_MDA_FluxEstimator_F16 *self)
{
    self->filterValueAlpha = 0U;
    self->filterValueBeta  = 0U;
}


#endif /*IFX_MDA_FLUXESTIMATOR_F16_H*/
