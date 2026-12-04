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
 * \file Ifx_MDA_RefCurrentGen_F16.h
 * \brief Calculates refDCurrent and refQCurrent from refTorque, speed and dcLinkVoltage according to MTPA and
 * fieldWeakening
 */

#ifndef IFX_MDA_REFCURRENTGEN_F16_H
#define IFX_MDA_REFCURRENTGEN_F16_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "Ifx_MDA_RefCurrentGen_F16_Cfg.h"

/* Math library includes */
#include "Ifx_Math_Limit_F16.h"
#include "Ifx_Math_LowPass1st_F16.h"
#include "Ifx_Math_Pi_F16.h"
#include "Ifx_MCLTypes.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/**
 * Enum for the calculation mode of the module
 */
typedef enum Ifx_MDA_RefCurrentGen_F16_CalcMode
{
    Ifx_MDA_RefCurrentGen_F16_CalcMode_zeroDCurrent                 = 0, /**<Selects zero d current calculation mode*/
    Ifx_MDA_RefCurrentGen_F16_CalcMode_mtpa                         = 1, /**<Selects MTPA calculation mode*/
    Ifx_MDA_RefCurrentGen_F16_CalcMode_fieldWeakening               = 2, /**<Selects field weakening calculation mode*/
    Ifx_MDA_RefCurrentGen_F16_CalcMode_fieldWeakeningWithFeedbackPi = 3, /**<Selects field weakening calculation mode
                                                                          * with a feedback PI controller*/
}Ifx_MDA_RefCurrentGen_F16_CalcMode;

/**
 * Enum for the behavior of the motor during turn off
 */
typedef enum Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior
{
    Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe                 = 0, /**<Safe turn off (no potential
                                                                         * overvoltage/recuperation)*/
    Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_potentialOvervoltage = 1, /**<Potential overvoltage/recuperation during
                                                                         * turn off*/
}Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior;

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MDA_RefCurrentGen_F16_Param
{
    /**
     * Contains active mode for generating reference current
     */
    Ifx_MDA_RefCurrentGen_F16_CalcMode calcMode;

    /**
     * Contains the phase resistance of the motor windings
     */
    Ifx_Math_Fract16 phaseRes;

    /**
     * Contains the direct-axis inductance of the motor
     */
    Ifx_Math_Fract16 directPhaseInd;

    /**
     * Contains the quadrature-axis inductance of the motor
     */
    Ifx_Math_Fract16 quadraturePhaseInd;

    /**
     * Contains the flux linkage of the permanent magnet
     */
    Ifx_Math_Fract16 permanentMagnetFlux;

    /**
     * Contains the maximum current amplitude
     */
    Ifx_Math_Fract16 maxCurrentAmplitude;

    /**
     * Contains the time constant of the flux linkage filter
     */
    uint32_t fluxFilterTimeConstant;

    /**
     * Contains the proportional gain of the feedback PI controller
     */
    Ifx_Math_Fract16Q feedbackPiPropGain;

    /**
     * Contains integral gain * sampling time of the feedback PI controller
     */
    Ifx_Math_Fract16Q feedbackPiIntegGainSamplingTime;
} Ifx_MDA_RefCurrentGen_F16_Param;

/**
 * Contains the module output variables
 */
typedef struct Ifx_MDA_RefCurrentGen_F16_Output
{
    /**
     * Contains the d and q reference currents
     */
    Ifx_Math_CmpFract16 refCurrents;

    /**
     * Contains the limited reference torque
     */
    Ifx_Math_Fract16 limitedRefTorque;

    /**
     * Contains the behavior of the motor during turn off
     */
    Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior turnOffBehavior;
} Ifx_MDA_RefCurrentGen_F16_Output;

/**
 * Data structure that stores all data of module instance.
 */
typedef struct Ifx_MDA_RefCurrentGen_F16
{
    /**
     * Pointer to parameter structure
     */
    Ifx_MDA_RefCurrentGen_F16_Param *param;

    /**
     * Contains the module output variables
     */
    Ifx_MDA_RefCurrentGen_F16_Output p_output;

    /**
     * Contains the maximum torque for zero d current control which is calculated based on the maximum current
     * amplitude
     */
    Ifx_Math_Fract16 maxTorque;

    /**
     * Contains the flux linkage limits for MTPA control.
     */
    Ifx_Math_Limit_F16 fluxLimitsMtpa;

    /**
     * Contains the static flux linkage limits for field weakening control.
     */
    Ifx_Math_Limit_F16 statFluxLimitsFieldWeakening;

    /**
     * Contains the dynamic flux linkage limits for field weakening control. The limits are more narrow than the static
     * limits.
     */
    Ifx_Math_Limit_F16 dynFluxLimitsFieldWeakening;

    /**
     * Contains the low-pass filter object to filter the available flux input for current and torque lookup tables
     */
    Ifx_Math_LowPass1st_F16 fluxFilter;

    /**
     * Contains the feedback PI controller
     */
    Ifx_Math_Pi_F16 feedbackPi;
} Ifx_MDA_RefCurrentGen_F16;

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/

/**
 * Global variable which holds default parameter values
 */
extern Ifx_MDA_RefCurrentGen_F16_Param g_refCurrentGenParam;

/******************************************************************************/
/*------------------------Public Unit Specification---------------------------*/
/******************************************************************************/

/**
 * \brief Returns the component ID
 *
 * \param [out] componentID Pointer to a pointer to store the address of the component ID
 */
void Ifx_MDA_RefCurrentGen_F16_getID(const Ifx_ComponentID **componentID);

/**
 * \brief Returns the component version
 *
 * \param [out] componentVersion Pointer to a pointer to store the address of the component version
 */
void Ifx_MDA_RefCurrentGen_F16_getVersion(const Ifx_ComponentVersion **componentVersion);

/**
 * \brief Initializes the reference current generator module
 *
 * Initialize self struct and output parameters. Configure the parameters using the provided parameter structure.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] param Pointer to parameter structure containing configuration of the component
 */
void Ifx_MDA_RefCurrentGen_F16_init(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_MDA_RefCurrentGen_F16_Param *param);

/**
 * \brief Calculates the d and q reference currents depending on the chosen calculation and feedback modes
 *
 * This API aims to provide the optimum d and q reference currents for a given reference torque, actual speed, and
 * DC-link voltage. For this purpose it offers multiple calculation and modes:
 *
 *   1. Zero d current:
 *          Zero d-current control is the standard control method for non-salient PMSMs. As the name suggests, the
 *          d-axis reference current is set to zero irrespective of any input. At the same time, the q-axis reference
 *          current is set proportionally to the reference torque. The maximum torque can be configured dynamically by
 *          means of the maximum current amplitude.
 *   2. MTPA:
 *          The MTPA (Maximum Torque per Ampere) is a control strategy used in electric motors to optimize the torque
 *          production for a given amount of current by minimizing the resistive losses in the stator coils. The
 *          reference currents which satisfy this criterion are precalculated for the defined reference torque range and
 *          stored in lookup tables. Similar to the zero d current control, the maximum torque can be configured
 *          dynamically by means of the maximum current amplitude. In addition, the torque is also limited by the flux
 *          linkage of the motor (as a measure of speed and DC-link voltage).
 *   3. Field Weakening:
 *          Field weakening is a technique used to increase the speed of the motor beyond the speed, at which the BEMF
 *          is equal to the DC-link voltage (ideal behavior). To increase the speed beyond this point, the magnetic
 *          field of the permanent magnet must be weakened. This is achieved by applying a negative d-axis current. The
 *          optimal reference currents are precalculated for the defined reference torque and flux linkage (as a measure
 *          of speed and DC-link voltage) range. Similar to the MTPA, the maximum torque can be configured dynamically
 *          by means of the maximum current amplitude and is limited by the flux linkage of the motor.
 *   4. Field Weakening with Feedback PI controller:
 *          This mode is an extension of the field weakening mode above. As the reference currents determined from the
 *          lookup tables heavily rely on motor parameters, inaccurate parameters could lead to the field not being
 *          weakened optimally (voltage amplitude not close to the voltage limit in the field weakening region). To
 *          compensate for this, a feedback PI controller is used to adjust the reference currents depending on the
 *          difference between the unlimited voltage amplitude and the voltage limit (derived from the DC-link voltage).
 *          The output of the controller is used to reduce the d-axis reference current. The q-axis reference current is
 *          adjusted accordingly to keep the reference torque constant. The controller is configured to only work in one
 *          direction (unlimited voltage amplitude > limit).
 *
 * Note:
 *   - When using either field weakening calculation mode, overvoltage might potentially occur during turn off if the
 *     speed is too high, and/or the DC-link voltage is too little. This is indicated by turnOffBehavior.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque
 * \param [in] speed Actual (measured or estimated) speed
 * \param [in] dcLinkVoltage DC-link voltage in range [0, INT16_MAX]
 * \param [in] voltageAmplitude Voltage amplitude in range [0, INT16_MAX]
 */
void Ifx_MDA_RefCurrentGen_F16_execute(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           dcLinkVoltage,
    Ifx_Math_Fract16           voltageAmplitude);

/**
 * \brief Calculates the torque for the input d and q currents
 *
 * This function calculates the torque for the input d and q currents. Depending on the motor saliency it calculates
 * either the Lorentz and reluctance torque or just the Lorentz torque.
 *
 * \param [in] self Reference to structure that contains instance data members
 *                      - self->param->directPhaseInd in range [0, self->param->quadraturePhaseInd]
 *                      - self->param->quadraturePhaseInd in range [self->param->directPhaseInd, INT16_MAX]
 *                      - self->maxTorque in range [0, INT16_MAX]
 * \param [in] dqCurrents d and q current
 * \return Torque
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_calcTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_CmpFract16        dqCurrents);

/**
 * \brief Calculates and limits the torque for the input d and q currents
 *
 * This function calculates and limits the torque for the input d and q currents. Depending on the active calculation
 * mode, a different torque limit is selected. In zero d current mode, the respective maximum torque is used. In MTPA
 * and field weakening mode, it is assumed that this function is called at low speed and the maximum torque for MTPA is
 * determined from the lookup table depending on the maximum current amplitude.
 *
 * \param [in] self Reference to structure that contains instance data members
 * \param [in] dqCurrents d and q current
 * \return Limited torque
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_calcLimitedTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_CmpFract16        dqCurrents);

/**
 * \brief Gets the output variables of the reference current generator module
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [out] output Structure containing the output of the component
 *                      - d reference current in range [INT16_MIN, 0]
 *                      - q reference current in range [0, INT16_MAX]
 *                      - limited reference torque
 */
void Ifx_MDA_RefCurrentGen_F16_getOutput(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_MDA_RefCurrentGen_F16_Output *output);

/**
 * \brief Sets the calculation mode for reference current generation
 *
 * This function sets the calculation mode for reference current generation. It also initializes the feedback PI
 * controller if field weakening with feedback PI controller is selected.
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [in] calcMode Calculation mode for reference current generation
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setCalcMode(
    Ifx_MDA_RefCurrentGen_F16         *self,
    Ifx_MDA_RefCurrentGen_F16_CalcMode calcMode);

/**
 * \brief Sets the phase resistance
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [in] phaseRes Phase Resistance in range [0, INT16_MAX]
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setPhaseRes(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_Math_Fract16 phaseRes);

/**
 * \brief Sets the direct-axis inductance
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [in] directPhaseInd Direct-axis inductance in range [0, INT16_MAX]
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setDirectPhaseInd(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           directPhaseInd);

/**
 * \brief Sets the quadrature-axis inductance
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [in] quadraturePhaseInd Quadrature-axis inductance in range [0, INT16_MAX]
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setQuadraturePhaseInd(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           quadraturePhaseInd);

/**
 * \brief Sets the flux linkage of the permanent magnet
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [in] permanentMagnetFlux Flux linkage of the permanent magnet in range [0, INT16_MAX]
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setPermanentMagnetFlux(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           permanentMagnetFlux);

/**
 * \brief Sets the maximum current amplitude
 *
 * This function sets the maximum current amplitude and calls the functions to calculate the respective maximum torque
 * values for all calculation modes.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] maxCurrentAmplitude Maximum current amplitude in range [0, INT16_MAX]
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setMaxCurrentAmplitude(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           maxCurrentAmplitude);

/**
 * \brief Sets the time constant of the flux linkage filter
 *
 * \param [out] self Reference to structure that contains instance data members
 * \param [in] fluxFilterTimeConstant Time constant of the flux linkage filter
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setFluxFilterTimeConstant(
    Ifx_MDA_RefCurrentGen_F16 *self,
    uint32_t                   fluxFilterTimeConstant);

/**
 * \brief Sets the proportional gain of the feedback PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] propGain Proportional gain
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setFeedbackPiPropGain(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16Q          propGain);

/**
 * \brief Sets integral gain * sampling time of the feedback PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] integGainSamplingTime Integral gain * sampling time
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_RefCurrentGen_F16_setFeedbackPiIntegGainSamplingTime(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16Q          integGainSamplingTime);

/**
 * \brief Gets the calculation mode for reference current generation
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Calculation mode for reference current generation
 */
Ifx_MDA_RefCurrentGen_F16_CalcMode Ifx_MDA_RefCurrentGen_F16_getCalcMode(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the phase resistance
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Phase resistance
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getPhaseRes(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the direct-axis inductance
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Direct-axis inductance
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getDirectPhaseInd(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the quadrature-axis inductance
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Quadrature-axis inductance
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getQuadraturePhaseInd(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the flux linkage of the permanent magnet
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Flux linkage of the permanent magnet
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getPermanentMagnetFlux(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the maximum current amplitude
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Maximum current amplitude
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getMaxCurrentAmplitude(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the time constant of the flux linkage filter
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Time constant of the flux linkage filter
 */
uint32_t Ifx_MDA_RefCurrentGen_F16_getFluxFilterTimeConstant(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the proportional gain of the feedback PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Proportional gain
 */
Ifx_Math_Fract16Q Ifx_MDA_RefCurrentGen_F16_getFeedbackPiPropGain(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets integral gain * sampling time of the feedback PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Integral gain * sampling time
 */
Ifx_Math_Fract16Q Ifx_MDA_RefCurrentGen_F16_getFeedbackPiIntegGainSamplingTime(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Gets the maximum torque for zero d current control
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Maximum torque
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getMaxTorque(Ifx_MDA_RefCurrentGen_F16 *self);

#endif /* IFX_MDA_REFCURRENTGEN_F16_H */
