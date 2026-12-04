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
 * \file Ifx_MS_FocSolution_F16_smoothTransition.h
 * \brief This component provides specialized functionality of the FocSolution which handles the smooth transition
 *  between open loop and closed loop.
 */

#ifndef IFX_MS_FOCSOLUTION_F16_SMOOTHTRANSITION_H
#define IFX_MS_FOCSOLUTION_F16_SMOOTHTRANSITION_H

#include "Ifx_MS_FocSolution_F16_types.h"

/**
 * \brief Implements the substate transition down
 *
 * - Increase the amplitude of the reference Q current and decrease the amplitude of the reference D current in a slope
 *   based on the elapsed transition cycles
 * - Store the last reference Q current in p_previousQCommand and trigger transition to openLoop if the configured
 *   transition cycles limit has been reached
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] iToFOutput Output of the IToF controller
 * \param [inout] currentsDqRef D and Q reference currents
 * \return Next subState
 */
Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateTransitDown(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput,
    Ifx_Math_CmpFract16               currentsDqRef);

/**
 * \brief Calculates the d current for smooth transition down
 *
 * This function calculates the d current for smooth transition down based on the absolute estimated speed, the
 * transitionSpeedMid, and the target d current for transition down. The d current shall ramp up linearly from 0 to the
 * target d current as the estimated speed ramps down from transitionSpeedMid to transitionSpeedDown.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] estimatedSpeedAbsQ15 Absolute value of the estimated speed
 */
void Ifx_MS_FocSolution_F16_smoothTransitionDownCalc(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedAbsQ15);

/**
 * \brief Implements the substate transition up
 *
 * This function checks if the transition up from I/F to FOC can be performed (difference between I/F and flux-estimator
 * angle is below threshold). Depending on the outcome the next state is set.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] iToFOutput Output struct of I/F controller
 * \param [in] currentsDqRef D and Q reference currents
 * \return Next substate
 */
Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateTransitUp(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput,
    Ifx_Math_CmpFract16               currentsDqRef);
#endif /*IFX_MS_FOCSOLUTION_F16_SMOOTHTRANSITION_H*/
