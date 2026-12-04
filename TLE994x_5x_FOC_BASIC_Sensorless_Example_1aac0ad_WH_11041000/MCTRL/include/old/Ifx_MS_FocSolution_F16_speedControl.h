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
 * \file Ifx_MS_FocSolution_F16_speedControl.h
 * \brief This component provides specialized functionality of the FocSolution which handles the execution of the
 * speed control.
 */

#ifndef IFX_MS_FOCSOLUTION_F16_SPEEDCONTROL_H
#define IFX_MS_FOCSOLUTION_F16_SPEEDCONTROL_H

#include "Ifx_MS_FocSolution_F16_types.h"

#include "Ifx_Math.h"

/**
 *  \brief Executes the speed control loop
 *
 *  This API executes the speed control loop by performing these steps:
 *  <ol>
 *  <li>Check for faults.</li>
 *  <li>Calculate the error between the input and measured speed.</li>
 *  <li>Execute the speed PI controller.</li>
 *  <li>Advance the state machine of the module according to the state machine
 *  diagram</li>
 *  </ol>
 *
 *  Inputs of this API:
 *  <ul>
 *  <li>Reference speed, normalized in Q15 format</li>
 *  <li>Reference D and Q currents as inputs, normalized in Q15 format (only valid
 *  if the direct current interface is enabled)</li>
 *  </ul>
 *
 *  Outputs of this API:
 *  <ul>
 *  <li>Reference d-q currents, normalized in Q15 format</li>
 *  <li>State of the state machine</li>
 *  </ul>
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] speedQ15 Input speed
 *
 *  \param [in] currentsDqRef Input dq reference currents
 */
void Ifx_MS_FocSolution_F16_executeSpeedControl(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        speedQ15,
    Ifx_Math_CmpFract16     currentsDqRef);

/**
 * \brief Sets the reference currents according to the RefCurrentGen component or the direct interface
 *
 * This function determines and returns the d and q reference currents in the speed loop. If the direct interface is
 * enabled the direct reference currents are returned and the state of the speed PI controller is set to the torque
 * which is calculated from the direct reference currents. Otherwise, the reference currents are calculated by the
 * reference current generator component.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] estimatedSpeedQ15 Estimated speed
 * \param [in] directRefCurrents Direct-interface d and q reference currents
 * \return D and q reference currents
 */
Ifx_Math_CmpFract16 Ifx_MS_FocSolution_F16_generateRefCurrents(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedQ15,
    Ifx_Math_CmpFract16     directRefCurrents);

#endif /*IFX_MS_FOCSOLUTION_F16_SPEEDCONTROL_H*/
