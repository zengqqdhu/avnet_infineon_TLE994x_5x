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
 * \file Ifx_Math_CurrentReconstruction.h
 * \brief Provides a function to reconstruct and return the three phase fractional current from the measured currents
 * values.
 */

#ifndef IFX_MATH_CURRENTRECONSTRUCTION_H
#define IFX_MATH_CURRENTRECONSTRUCTION_H
#include "Ifx_Math.h"
#include "stdbool.h"

/**
 *  \brief Reconstructs the 16-bit 3-phase current values from the 16-bit measured current values depending on the
 *  sector.
 *
 *  This function assigns the measured currents to the correct phase currents depending on the sector. According to the
 *  asymmetric switching strategy, the following currents are measured:
 *
 *  * 1st measurement: Current flowing when the long and mid pulses are high
 *  * 2nd measurement: Current flowing when only the long pulse is high
 *
 *  Considering the sector, the measured currents correspond to the phase currents as follows:
 *
 *  sector | 1st measurement | 2nd measurement
 *  -------|-----------------|-----------------
 *     0   |        -w       |        u
 *     1   |        -w       |        v
 *     2   |        -u       |        v
 *     3   |        -u       |        w
 *     4   |        -v       |        w
 *     5   |        -v       |        u
 *
 *  The third phase current is calculated from the other two assuming the sum of all three currents is zero.
 *
 *  \param [in] info Information for current reconstruction
 *
 *  \param [inout] currentMeasurements Array containing 2 current measurement values
 *
 *  \return 3-phase currents
 */
Ifx_Math_3PhaseFract16 Ifx_Math_CurrentReconstruction_F16(
    Ifx_Math_CurrentReconstruction_info info,
    Ifx_Math_Fract16                   *currentMeasurements);

#endif /*IFX_MATH_CURRENTRECONSTRUCTION_H*/
