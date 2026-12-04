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
 * \file Ifx_MDA_FocController_F16.h
 * \brief Field-oriented control (FOC) controller component.
 *
 * This component takes as input the currents in alpha-beta format, the direct and quadrature reference currents, the
 * rotor flux angle and the DC link voltage. It performs the current control using two PI controllers and outputs the
 * voltage command in polar format. It also takes the electrical speed as input and performs dq decoupling if enabled​.
 */

#ifndef IFX_MDA_FOCCONTROLLER_F16_H
#define IFX_MDA_FOCCONTROLLER_F16_H

/* Math library includes */
#include "Ifx_Math_DqDecoupling_F16.h"
#include "Ifx_Math_Pi_F16.h"
#include "Ifx_MCLTypes.h"

typedef struct Gain
{
    int16_t  gain;
    uint16_t shift;
} Gain;
typedef enum Windup
{
    Windup_None,     /* No windup */
    Windup_Positive, /* Positive windup */
    Windup_Negative  /* Negative windup */
} Windup;
typedef struct SimplePi_Output
{
    int16_t unlimitedOutput;
    int16_t limitedOutput;
} SimplePi_Output;
typedef struct SimplePi
{
    Gain            propGain;
    Gain            integGain;
    int32_t         integratorState;
    Windup          windup;
    SimplePi_Output output;
} SimplePi;

/**
 * Contains the module output variables.
 */
typedef struct Ifx_MDA_FocController_F16_Output
{
    /**
     * Voltage command in polar form
     */
    Ifx_Math_CmpFract16 voltageDQ;

    /**
     * Unlimited voltage in d-q reference frame
     */
    Ifx_Math_CmpFract16 unlimitedVoltageDQ;
} Ifx_MDA_FocController_F16_Output;

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MDA_FocController_F16_Param
{
    /**
     * PI proportional gain
     */
    Ifx_Math_Fract16Q propGain;

    /**
     * PI integral gain * sampling time
     */
    Ifx_Math_Fract16Q integGainSamplingTime;

    /**
     * D-axis inductance
     */
    Ifx_Math_Fract16 dInductance;

    /**
     * Q-axis inductance
     */
    Ifx_Math_Fract16 qInductance;

    /**
     * Permanent-magnet flux linkage
     */
    Ifx_Math_Fract16 pmFlux;
} Ifx_MDA_FocController_F16_Param;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MDA_FocController_F16
{
    /**
     * Pointer to parameter structure
     */
    Ifx_MDA_FocController_F16_Param *param;
    SimplePi                         dPi;
    SimplePi                         qPi;

    /**
     * Contains the module output variables
     */
    Ifx_MDA_FocController_F16_Output p_output;
} Ifx_MDA_FocController_F16;

/**
 * Global variable which holds default parameter values
 */
extern Ifx_MDA_FocController_F16_Param Ifx_MDA_FocController_F16_g_defaultParam;

/**
 *  \brief Initializes the component with default values and configured parameters
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [inout] param Pointer to parameter structure containing configuration of the component
 */
void Ifx_MDA_FocController_F16_init(Ifx_MDA_FocController_F16 *self, Ifx_MDA_FocController_F16_Param *param);

/**
 *  \brief Executes the current regulation and outputs the voltage command
 *
 *  This API executes the current regulation of the Field Oriented Controller (FOC).
 *  It performs the Park transformation and executes the PI controllers of the D and
 *  Q currents and outputs the resulting voltage vector in polar coordinates.
 *  Additionally, if enabled, it compensates for the d-q decoupling, and if enabled,
 *  it limits the amplitude of the output voltage vector according to the available
 *  DC link voltage with a D component prioritization.
 *
 *  Inputs to this API:
 *  <ul>
 *  <li>Reference D and Q currents, normalized in Q15 format</li>
 *  <li>Measured alpha and beta currents, normalized in Q15 format</li>
 *  <li>Rotor flux angle between 0 and 2*pi, normalized to 0 to 2^32-1</li>
 *  <li>Electrical speed, needed to compensate for the d-q decoupling, normalized in
 *  Q15 format</li>
 *  <li>DC Link voltage, needed to limit the amplitude of the output voltage vector,
 *  normalized in Q15 format</li>
 *  </ul>
 *
 *  Outputs to this API:
 *  <ul>
 *  <li>Calculated voltage vector in polar coordinates containing the amplitude
 *  normalized in Q15 format and the angle between 0 and 2*pi normalized to 0 to
 *  2^32-1</li>
 *  </ul>
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] currentAlphaBeta Measured current, in alpha-beta reference frame
 *  \param [in] dqCommand Current command, in d-q reference frame
 *  \param [in] rotorFluxAngle Rotor flux angle
 *  \param [in] electricalSpeed Normalized electrical speed
 *  \param [in] dcLinkVoltageQ15 Normalized dcLinkVoltage
 */
void Ifx_MDA_FocController_F16_execute(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_CmpFract16        dqCurrent,
    Ifx_Math_CmpFract16        dqCommand,
    Ifx_Math_Fract16           dcLinkVoltageQ15,
    Ifx_Math_Fract16           speed);

/**
 *  \brief Resets the FOC controller intermediate variables, outputs and PI controller
 *  previous values to 0
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MDA_FocController_F16_reset(Ifx_MDA_FocController_F16 *self);

/**
 *  \brief Gets the output struct of the component, containing the voltage command
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [out] output Structure containing the module output
 */
static inline void Ifx_MDA_FocController_F16_getOutput(
    Ifx_MDA_FocController_F16        *self,
    Ifx_MDA_FocController_F16_Output *output)
{
    *output = self->p_output;
}


Ifx_Result Ifx_MDA_FocController_F16_setPropGain(Ifx_MDA_FocController_F16 *self, Ifx_Math_Fract16Q propGain);
Ifx_Result Ifx_MDA_FocController_F16_setIntegGain(Ifx_MDA_FocController_F16 *self, Ifx_Math_Fract16Q integGain);

#endif /*IFX_MDA_FOCCONTROLLER_F16_H*/
