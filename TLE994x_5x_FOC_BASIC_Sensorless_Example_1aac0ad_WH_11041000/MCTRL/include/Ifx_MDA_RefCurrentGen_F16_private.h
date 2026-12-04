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
 * \file Ifx_MDA_RefCurrentGen_F16_private.h
 * \brief Private function definitions for the reference current generator module
 */

#ifndef IFX_MDA_REFCURRENTGEN_F16_PRIVATE_H
#define IFX_MDA_REFCURRENTGEN_F16_PRIVATE_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MDA_RefCurrentGen_F16.h"
#include "Ifx_Math_Interp1DLut.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Unit Specification---------------------------*/
/******************************************************************************/

/**
 * \brief Calculates the torque component resulting from the Lorentz force
 *
 * This function calculates the torque component \f$ T_{Lorentz} \f$ resulting from the Lorentz force according to the
 * following formula:
 *
 * \f[
 * T_{Lorentz} = \frac{3}{2} \cdot p \cdot \Psi_{PM} \cdot i_q
 * \f]
 *
 * It depends on the number of pole pairs \f$ p \f$, the flux linkage of the permanent magnet \f$ \Psi_{PM} \f$, and the
 * q current \f$ i_q \f$. Note that due to the chosen base values \f$ \frac{3}{2} \f$ is removed from the equation.
 *
 * \param [in] self Reference to structure that contains instance data members
 *                      - self->param->permanentMagnetFlux in range [0, INT16_MAX]
 * \param [in] qCurrent Quadrature-axis current
 * \return Lorentz torque
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcLorentzTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           qCurrent);

/**
 * \brief Assigns the dynamic flux linkage limits
 *
 * This function calculates the dynamic flux linkage limits, ensures that the lower limit is less than the upper limit,
 * and stores both limits in the self struct.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] maxCurrentAmplitude Maximum current amplitude in range [0, INT16_MAX]
 */
void Ifx_MDA_RefCurrentGen_F16_p_assignDynFluxLimits(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           maxCurrentAmplitude);

/**
 * \brief Calculates the minimum flux linkage
 *
 * This function calculates the dynamic minimum flux linkage \f$ \Psi_{min} \f$ depending on the flux linkage of the
 * permanent magnet \f$ \Psi_{PM} \f$, the d inductance \f$ L_d \f$, and the maximum current amplitude \f$ i_{max} \f$
 * according to the following equation:
 *
 * \f[
 * \Psi_{min} = \Psi_{PM} - L_d \cdot i_{max}
 * \f]
 *
 * \param [in] self Reference to structure that contains instance data members
 *                      - self->param->directPhaseInd in range [0, INT16_MAX]
 *                      - self->param->permanentMagnetFlux in range [0, INT16_MAX]
 * \param [in] maxCurrentAmplitude Maximum current amplitude in range [0, INT16_MAX]
 * \return Minimum flux linkage
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMinFlux(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           maxCurrentAmplitude);

/**
 * \brief Calculates the maximum flux linkage
 *
 * This function calculates the dynamic maximum flux linkage depending on the maximum current amplitude. As the
 * calculation is too complex to be implemented on a low-cost controller, the maximum flux linkage is precalculated,
 * stored in a LUT, and determined via interpolation during runtime.
 *
 * \param [in] maxCurrentAmplitude Maximum current amplitude in range [0, INT16_MAX]
 * \return Maximum flux linkage
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMaxFlux(Ifx_Math_Fract16 maxCurrentAmplitude);

/**
 * \brief Initializes static flux linkage limit structure
 *
 * This function initializes the structures for the static MTPA and field weakening flux linkage limits.
 *
 * \param [out] self Reference to structure that contains instance data members
 */
void Ifx_MDA_RefCurrentGen_F16_p_initStatFluxLimits(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Initializes the parameters and internal state of the flux linkage filter
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MDA_RefCurrentGen_F16_p_initFluxFilter(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Initializes the parameters and internal state of the feedback PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MDA_RefCurrentGen_F16_p_initFeedbackPi(Ifx_MDA_RefCurrentGen_F16 *self);

/**
 * \brief Calculates the maximum voltage amplitude
 *
 * This function calculates the maximum voltage amplitude \f$ u_{max} \f$ for space vector modulation (SVM) from the
 * DC-link voltage \f$ u_{DC} \f$ according to the following formula:
 *
 * \f[
 * u_{max} = \frac{u_{DC}}{\sqrt{3}}
 * \f]
 *
 * \param [in] dcLinkVoltage DC-link voltage in range [0, INT16_MAX]
 * \return Maximum voltage amplitude in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMaxVoltageAmplitude(Ifx_Math_Fract16 dcLinkVoltage);

/**
 * \brief Calculates the reference currents
 *
 * This function calculates the d and q reference currents depending on the calculation mode.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \param [in] speed Actual (measured or estimated) speed
 * \param [in] voltageAmplitude Voltage amplitude in range [0, INT16_MAX]
 * \param [in] maxVoltageAmplitude Maximum voltage amplitude in range [0, INT16_MAX]
 * \return Structure containing the output of the component
 *          - d reference current in range [INT16_MIN, 0]
 *          - q reference current in range [0, INT16_MAX]
 *          - limited reference torque in range [0, INT16_MAX]
 */
Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcRefCurrents(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           voltageAmplitude,
    Ifx_Math_Fract16           maxVoltageAmplitude);

/**
 * \brief Calculates and filters the maximum available magnetic flux linkage
 *
 * This function calculates the maximum available magnetic flux linkage \f$ \Psi_{available} \f$ from the amplitude of
 * the maximum available voltage amplitude \f$ u_{max} \f$ and the speed \f$ \omega \f$ as follows:
 *
 * \f[
 * \Psi_{available} = \frac{u_{max}}{\omega}
 * \f]
 *
 * Added to that, the calculated available flux linkage is filtered.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speed Actual speed (measured or estimated)
 * \param [in] maxVoltageAmplitude Maximum voltage amplitude in range [0, INT16_MAX]
 * \return  Maximum available magnetic flux linkage in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcAvailableFlux(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           maxVoltageAmplitude);

/**
 * \brief Calculates the reference currents for MTPA control
 *
 * This function calculates the torque limit for MTPA depending on the available flux linkage. This limit is used to
 * saturate the reference torque. The resulting limited reference torque is normalized and used to look up the reference
 * currents from the last row of the current tables for field weakening.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \param [in] flux Available magnetic flux linkage in range [0, INT16_MAX]
 * \return Structure containing the output of the component
 *          - d reference current in range [INT16_MIN, 0]
 *          - q reference current in range [0, INT16_MAX]
 *          - limited reference torque in range [0, INT16_MAX]
 */
Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcMtpa(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           flux);

/**
 * \brief Normalizes flux linkage
 *
 * This function normalizes the flux linkage by subtracting the lower flux linkage limit and dividing by the difference
 * of the upper and lower flux linkage limits.
 *
 * \param [in] fluxLimits Pointer to flux linkage limits
 *                         - fluxLimits.p_lowerLimit in range [0, fluxLimits.p_upperLimit]
 *                         - fluxLimits.p_upperLimit in range [fluxLimits.p_lowerLimit, INT16_MAX]
 * \param [in] flux Flux linkage in range [fluxLimits.p_lowerLimit, fluxLimits.p_upperLimit]
 * \return Normalized flux linkage in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_normalizeFlux(Ifx_Math_Limit_F16 *fluxLimits, Ifx_Math_Fract16 flux);

/**
 * \brief Limits the reference torque for MTPA control
 *
 * This function looks up the torque limit depending on the available normalized flux linkage using the static MTPA
 * torque table. Added to that, the torque limit can be dynamically adjusted depending on the maximum current amplitude.
 * Within the scope of this function, this is realized by further limiting the torque limit using the last element of
 * the dynamic field weakening torque limit table for a given maximum current amplitude. Finally, the torque is limited
 * and output.
 *
 * \param [in] self Reference to structure that contains instance data members
 *                      - self->maxTorqueTable[IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ENTRY] in range [0, INT16_MAX]
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \param [in] normFlux Normalized flux linkage in range [0, INT16_MAX]
 * \return Limited reference torque in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_limitMtpaRefTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           normFlux);

/**
 * \brief Limits the reference torque
 *
 * This function limits the reference torque by applying a upper limit.
 *
 * \param [in] refTorque Reference Torque in range [0, INT16_MAX]
 * \param [in] torqueLimit Torque limit in range [0, INT16_MAX]
 * \return Limited reference torque in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_limitRefTorque(Ifx_Math_Fract16 refTorque, Ifx_Math_Fract16 torqueLimit);

/**
 * \brief Looks up the MTPA reference currents
 *
 * This function looks up the MTPA reference currents depending on the normalized torque.
 *
 * \param [in] normTorque Normalized torque
 * \return Reference currents
 */
Ifx_Math_CmpFract16 Ifx_MDA_RefCurrentGen_F16_p_lookupMtpaRefCurrents(Ifx_Math_Fract16 normTorque);

/**
 * \brief Calculates the reference currents for field weakening control
 *
 * This function calculates the dynamic and static torque limits for field weakening depending on the available flux
 * linkage. The dynamic limit is used to saturate the reference torque. The resulting limited reference torque is
 * normalized by the static limit and used to look up reference currents from the current tables for field weakening.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \param [in] flux Available magnetic flux linkage in range [0, INT16_MAX]
 * \return Structure containing the output of the component
 *          - d reference current in range [INT16_MIN, 0]
 *          - q reference current in range [0, INT16_MAX]
 *          - limited reference torque in range [0, INT16_MAX]
 */
Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcFieldWeakening(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           flux);

/**
 * \brief Limits the reference torque for field weakening control
 *
 * This function looks up the torque limit depending on the available normalized flux linkage using the dynamic field
 * weakening torque table. Afterwards, the torque is limited and output.
 *
 * \param [in] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \param [in] normFlux Normalized flux linkage in range [0, INT16_MAX]
 * \return Limited reference torque in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_limitFieldWeakeningRefTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           normFlux);

/**
 * \brief Normalizes reference torque for field weakening control
 *
 * In contrast to the limitFieldWeakeningRefTorque function, this function looks up the torque limit depending on the
 * available normalized flux linkage using the static field weakening torque table. Afterwards, the reference torque is
 * normalized using this limit and output.
 *
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \param [in] normFlux Normalized flux linkage in range [0, INT16_MAX]
 * \return Normalized reference torque in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_normalizeFieldWeakeningRefTorque(
    Ifx_Math_Fract16 refTorque,
    Ifx_Math_Fract16 normFlux);

/**
 * \brief Looks up the field weakening reference currents
 *
 * This function looks up the field weakening reference currents depending on the normalized torque and flux linkage.
 *
 * \param [in] normTorque Normalized torque
 * \param [in] normFlux Normalized flux linkage
 * \return Reference currents
 */
Ifx_Math_CmpFract16 Ifx_MDA_RefCurrentGen_F16_p_lookupFieldWeakeningRefCurrents(
    Ifx_Math_Fract16 normTorque,
    Ifx_Math_Fract16 normFlux);

/**
 * \brief Calculates the reference currents for zero d current control
 *
 * This function saturates the reference torque using the maximum torque for zero d current control. The resulting
 * limited reference torque is used to calculate the reference currents.
 *
 * \param [inout] self Reference to structure that contains instance data members
 *                      - self->param->permanentMagnetFlux in range [0, INT16_MAX]
 *                      - self->maxTorque in range [0, INT16_MAX]
 * \param [in] refTorque Reference torque in range [0, INT16_MAX]
 * \return Structure containing the output of the component
 *          - d reference current in range [INT16_MIN, 0]
 *          - q reference current in range [0, INT16_MAX]
 *          - limited reference torque in range [0, INT16_MAX]
 */
Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcZeroDCurrent(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque);

/**
 * \brief Applies feedback to the reference currents
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] output Reference to structure that contains outputs
 *                          - d reference current in range [INT16_MIN, 0]
 *                          - q reference current in range [0, INT16_MAX]
 *                          - limited reference torque in range [0, INT16_MAX]
 * \param [in] voltageAmplitude Voltage amplitude in range [0, INT16_MAX]
 * \param [in] maxVoltageAmplitude Maximum voltage amplitude in range [0, INT16_MAX]
 */
void Ifx_MDA_RefCurrentGen_F16_p_applyFeedback(
    Ifx_MDA_RefCurrentGen_F16        *self,
    Ifx_MDA_RefCurrentGen_F16_Output *output,
    Ifx_Math_Fract16                  voltageAmplitude,
    Ifx_Math_Fract16                  maxVoltageAmplitude);

/**
 * \brief Executes the feedback PI
 *
 * This function:
 *   1. Sets the lower limit of feedback PI to not exceed the maximum current amplitude
 *   2. Calculates the difference between the voltage amplitude and limit and feeds it into the feedback PI controller
 *   3. Sets the turn-off behavior if the previous value of the feedback PI controller is less than zero
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] output Reference to structure that contains outputs
 *                          - d reference current in range [INT16_MIN, 0]
 *                          - q reference current in range [0, INT16_MAX]
 *                          - limited reference torque in range [0, INT16_MAX]
 * \param [in] voltageAmplitude Voltage amplitude in range [0, INT16_MAX]
 * \param [in] maxVoltageAmplitude Maximum voltage amplitude in range [0, INT16_MAX]
 * \return Feedback value (Output of feedback PI controller) in range [INT16_MIN, 0]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_executeFeedbackPi(
    Ifx_MDA_RefCurrentGen_F16        *self,
    Ifx_MDA_RefCurrentGen_F16_Output *output,
    Ifx_Math_Fract16                  voltageAmplitude,
    Ifx_Math_Fract16                  maxVoltageAmplitude);

/**
 * \brief Adjusts reference currents
 *
 * This function uses the output of the feedback PI controller to adjust the reference currents as follows:
 *   1. Adjust the d current by adding the feedback value
 *   2. Calculate the maximum q current from the adjusted d current and maximum current amplitude
 *   3. Calculate the desired adjusted q current from the adjusted d current and the limited reference torque (using the
 *      torque equation)
 *   4a. If the desired adjusted q current is greater than the maximum q current, limit the q current to the maximum q
 *       current and reduce the limited reference torque accordingly
 *   4b. Otherwise, set the q current to the desired adjusted q current and keep the limited reference torque constant
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] output Reference to structure that contains outputs
 *                          - d reference current in range [INT16_MIN, 0]
 *                          - q reference current in range [0, INT16_MAX]
 *                          - limited reference torque in range [0, INT16_MAX]
 * \param [in] feedbackValue Feedback value (Output of feedback PI controller) in range [INT16_MIN, 0]
 */
void Ifx_MDA_RefCurrentGen_F16_p_adjustRefCurrents(
    Ifx_MDA_RefCurrentGen_F16        *self,
    Ifx_MDA_RefCurrentGen_F16_Output *output,
    Ifx_Math_Fract16                  feedbackValue);

/**
 * \brief Calculates the maximum q current.
 *
 * This function calculates maximum q current \f$ i_{q} \f$ from the d current \f$ i_{d} \f$ and maximum current
 * amplitude \f$ i_{max} \f$ as follows:
 *
 * \f[
 * i_{q} = \sqrt{i_{max}^2 - i_{d}^2}
 * \f]
 *
 * \param [inout] maxCurrentAmplitude Maximum current amplitude in range [0, INT16_MAX]
 * \param [in] dCurrent d current in range [INT16_MIN, 0]
 * \return Maximum q current in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMaxQCurrent(
    Ifx_Math_Fract16 maxCurrentAmplitude,
    Ifx_Math_Fract16 dCurrent);

/**
 * \brief Calculate the q current
 *
 * For salient PMSMs, this function calculates the adjusted q current from the torque equation as follows:
 *
 * \f[
 * i_{q} = \frac{T}{\frac{3}{2} \cdot p \cdot \left[ \Psi_{PM} +  \left( L_d - L_q \right) \cdot i_d \right]}
 * \f]
 *
 * It depends on the number of pole pairs \f$ p \f$, the inductance in d-q coordinates (\f$ L_d \f$, \f$ L_q \f$), the
 * flux linkage of the permanent magnet \f$ \Psi_{PM} \f$, the torque \f$ T \f$, and the d current \f$ i_d \f$. Note
 * that due to the chosen base values \f$ \frac{3}{2} \f$ is removed from the equation.
 *
 * For non-salient PMSMs, the q current does not need to be adjusted and the function returns the q current as it is.
 *
 * \param [inout] self Reference to structure that contains instance data members
 *                      - self->param->directPhaseInd in range [0, self->param->quadraturePhaseInd]
 *                      - self->param->quadraturePhaseInd in range [self->param->directPhaseInd, INT16_MAX]
 *                      - self->param->permanentMagnetFlux in range [0, INT16_MAX]
 * \param [in] output Structure containing the output of the component
 *                      - d reference current in range [INT16_MIN, 0]
 *                      - q reference current in range [0, INT16_MAX]
 *                      - limited reference torque in range [0, INT16_MAX]
 * \return Adjusted q current in range [0, INT16_MAX]
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcAdjustedQCurrent(
    Ifx_MDA_RefCurrentGen_F16       *self,
    Ifx_MDA_RefCurrentGen_F16_Output output);

/**
 * \brief Sets the sign of the q reference current and the limited reference torque
 *
 * \param [inout] output Reference to structure that contains outputs
 *                          - d reference current in range [INT16_MIN, 0]
 *                          - q reference current in range [0, INT16_MAX]
 *                          - limited reference torque in range [0, INT16_MAX]
 * \param [in] refTorque Reference torque
 */
void Ifx_MDA_RefCurrentGen_F16_p_setSign(Ifx_MDA_RefCurrentGen_F16_Output *output, Ifx_Math_Fract16 refTorque);

/**
 * \brief Calculates the torque component resulting from the reluctance force
 *
 * This function calculates the torque component \f$ T_{reluctance} \f$ resulting from the reluctance force according to
 * the following formula:
 *
 * \f[
 * T_{reluctance} = \frac{3}{2} \cdot p \cdot \left( L_d - L_q \right) \cdot i_d \cdot i_q
 * \f]
 *
 * It depends on the number of pole pairs \f$ p \f$, the inductance in d-q coordinates (\f$ L_d \f$, \f$ L_q \f$), and
 * the current in d-q coordinates (\f$ i_d \f$, \f$ i_q \f$). Note that due to the chosen base values
 * \f$ \frac{3}{2} \f$ is removed from the equation.
 *
 * \param [in] self Reference to structure that contains instance data members
 *                      - self->param->directPhaseInd in range [0, self->param->quadraturePhaseInd]
 *                      - self->param->quadraturePhaseInd in range [self->param->directPhaseInd, INT16_MAX]
 * \param [in] dqCurrents Currents in d-q coordinate system
 * \return Reluctance torque
 */
Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcReluctanceTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_CmpFract16        dqCurrents);

#endif /* IFX_MDA_REFCURRENTGEN_F16_PRIVATE_H */
