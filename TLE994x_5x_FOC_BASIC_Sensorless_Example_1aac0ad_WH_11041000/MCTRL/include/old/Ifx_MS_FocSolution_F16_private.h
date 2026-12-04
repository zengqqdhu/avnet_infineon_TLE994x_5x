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
 * \file Ifx_MS_FocSolution_F16_private.h
 * \brief This header file contains private declarations for the high-level FocSolution component.
 */

#ifndef IFX_MS_FOCSOLUTION_F16_PRIVATE_H
#define IFX_MS_FOCSOLUTION_F16_PRIVATE_H

#include "Ifx_MS_FocSolution_F16_types.h"

/**
 * \brief Calculates the transition speed down, middle, and half the band
 *
 * This function calculates the transition speed down and middle transition speed. It also calculates half of the
 * transition speed band.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MS_FocSolution_F16_p_calcInternalTransitionSpeeds(Ifx_MS_FocSolution_F16 *self);

/**
 * \brief Handles the state catchOnTheFly within the fast time base
 *
 * - Resets the alpha and beta currents, which are used by the flux estimator, to zero since no currents can be measured
 * - Additionally, if initial speed and angle are available, resets the voltage integrators and sets the previous angle
 *   and speed of the flux estimator to enable continuous speed/angle estimation based on the BEMF
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MS_FocSolution_F16_handleStateCatchOnTheFly(Ifx_MS_FocSolution_F16 *self);

/**
 * \brief Handles the run and ramp down states within the fast time base
 *
 * This function determines the voltage command based on the current control mode, either VToF or FOC.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] estimatedAngle Estimated rotor angle in between 0 and 2*pi, normalized to 0 to 2^32 format
 * \param [inout] dcLinkVoltageQ15 Normalized DC link voltage
 *
 * \return Calculated voltage command in polar coordinates
 */
Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_handleStatesRunRampDown(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                estimatedAngle,
    Ifx_Math_Fract16        dcLinkVoltageQ15);

/**
 * \brief Compensates for the synchronization delay
 *
 * This function compensates for the synchronization which is applied to the voltage input of the flux estimator. Due to
 * this delay all calculations are performed for the current and voltage vectors of the previous period. Hence, all
 * other electrical and mechanical states are determined for the previous period. However, the voltage which is
 * calculated within this period will be output in the next period causing a delay of two periods. To compensate for it,
 * the speed is multiplied by twice the current loop period and added to the angle of the voltage vector.
 *
 * \param [in] polarVoltage Uncompensated polar voltage
 * \param [in] speed Actual (measured or estimated) speed
 * \return Compensated polar voltage
 */
Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_compensateSyncDelay(
    Ifx_Math_PolarFract16 polarVoltage,
    Ifx_Math_Fract16      speed);

/**
 * \brief Sets the speed PI limits according to the speed control mode and the rate limited speed
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MS_FocSolution_F16_p_setSpeedPiLimits(Ifx_MS_FocSolution_F16 *self);

/**
 * \brief Checks whether the limited input speed is equal or lower than the threshold
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return True if the limited input speed is equal or lower than the threshold, false otherwise
 */
bool Ifx_MS_FocSolution_F16_isLimitedInSpeedBelowThreshold(Ifx_MS_FocSolution_F16 *self);

/**
 * \brief Executes the RefCurrentGen component
 *
 * This function executes the RefCurrentGen component and returns the respective output struct.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque
 * \param [in] estimatedSpeedQ15 Estimated speed
 * \return Structure containing the output of the RefCurrentGen component
 *          - d reference current in range [INT16_MIN, 0]
 *          - q reference current in range [0, INT16_MAX]
 *          - limited reference torque
 */
static inline Ifx_MDA_RefCurrentGen_F16_Output Ifx_MS_FocSolution_F16_executeRefCurrentGen(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refTorque,
    Ifx_Math_Fract16        estimatedSpeedQ15);

#endif /*IFX_MS_FOCSOLUTION_F16_PRIVATE_H*/
