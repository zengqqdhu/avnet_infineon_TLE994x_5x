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
 * \file Ifx_MS_FocSolution_F16_controlMode.h
 * \brief This component provides specialized functionality of the FocSolution which handles the execution of the
 * control mode.
 */

#ifndef IFX_MS_FOCSOLUTION_F16_CONTROLMODE_H
#define IFX_MS_FOCSOLUTION_F16_CONTROLMODE_H

#include "Ifx_MS_FocSolution_F16_types.h"

/**
 *  \brief Executes the control loop depending on the control mode
 *
 *  This API executes the current control loop by performing these steps for FOC
 *  control mode:
 *  <ol>
 *  <li>Read the measured shunt currents, reconstruct phase currents and convert to alpha/beta currents using
 *   measureAndReconstruct.</li>
 *  <li>Execute the BEMF voltage fast task.</li>
 *  <li>Handle the catchOnFly state depending on the state machine state.</li>
 *  <li>Perform the angle and speed estimation (see fluxEstimation).</li>
 *  <li>Handle the run / rampDown states depending on the state machine state.</li>
 *  <li>Switch between open and closed loop based on the state of the state
 *  machine.</li>
 *  <li>Execute the Field Oriented Control (FOC) algorithm to calculate the
 *  reference voltage vector.</li>
 *  <li>Execute the modulator to calculate the compare values and trigger times for
 *  shunt current measurement, call the Pattern Generator which controls the PWM
 *  hardware module and convert the reference voltage vector from polar to cartesian
 *  coordinates using voltageGeneration.</li>
 *  </ol>
 *
 *  This API executes the control loop by performing these steps for VtoF control
 *  mode:
 *  1. Calculates the voltage vector amplitude
 *  2. Calculates the voltage vector angle
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MS_FocSolution_F16_executeControlMode(Ifx_MS_FocSolution_F16 *self);

#endif /*IFX_MS_FOCSOLUTION_F16_CONTROLMODE_H*/
