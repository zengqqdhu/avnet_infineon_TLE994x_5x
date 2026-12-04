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
 * \file Ifx_Math_SpeedPreControl_F16.h
 * \brief This module calculates the reference q-axis current based on the reference speed and motor parameters.
 */

#ifndef IFX_MATH_SPEEDPRECONTROL_F16_H
#define IFX_MATH_SPEEDPRECONTROL_F16_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"
#include "Ifx_MCLTypes.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_SpeedPreControl_F16
{
    /**
     * Friction constant of the motor
     */
    Ifx_Math_Fract16 p_frictionConstant;

    /**
     * Rotor inertia of the motor divided by sampling time
     */
    Ifx_Math_Fract16Q p_rotorInertiaOverSamplingTime;

    /**
     * Required shift to convert the frictional torque to the common q format
     */
    uint8_t p_frictionalTorqueShift;

    /**
     * Required shift to convert the inertial torque to the common q format
     */
    uint8_t p_inertialTorqueShift;

    /**
     * Required shift to convert the sum of torque from the common q format to Q15
     */
    uint8_t p_torqueSumShift;

    /**
     * Previous speed of the motor
     */
    Ifx_Math_Fract16 p_previousSpeed;
} Ifx_Math_SpeedPreControl_F16;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 * \brief Initializes all speed pre control parameters
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] frictionConstant Friction constant
 * \param [in] rotorInertiaOverSamplingTime Rotor inertia over sampling time
 */
void Ifx_Math_SpeedPreControl_F16_init(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    frictionConstant,
    Ifx_Math_Fract16Q                   rotorInertiaOverSamplingTime);

/**
 * \brief Executes speed pre control
 *
 * This function calculates a feed-forward torque for speed pre control. It can be used to improve the dynamics of speed
 * control.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speed Speed
 * \return Feed-forward torque
 */
Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_execute(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    speed);

/**
 * \brief Sets the previous speed
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] previousSpeed Previous speed
 */
void Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    previousSpeed);

/**
 * \brief Sets the rotor inertia over sampling time
 *
 * This function sets the rotor inertia over sampling time and calculates the q format of the friction torque
 * accordingly.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] rotorInertiaOverSamplingTime Rotor inertia over sampling time
 */
Ifx_Result Ifx_Math_SpeedPreControl_F16_setRotorInertiaOverSamplingTime(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16Q                   rotorInertiaOverSamplingTime);

/**
 * \brief Sets the friction constant
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] frictionConstant Friction constant
 */
Ifx_Result Ifx_Math_SpeedPreControl_F16_setFrictionConstant(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    frictionConstant);

/**
 * \brief Gets the previous speed
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Previous speed
 */
Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_getPreviousSpeed(const Ifx_Math_SpeedPreControl_F16 *const self);

/**
 * \brief Gets the rotor inertia over sampling time
 *
 * \param [in] self Reference to structure that contains instance data members
 * \return Rotor inertia over sampling time
 */
Ifx_Math_Fract16Q Ifx_Math_SpeedPreControl_F16_getRotorInertiaOverSamplingTime(
    const Ifx_Math_SpeedPreControl_F16 *const self);

/**
 * \brief Gets the friction constant
 *
 * \param [in] self Reference to structure that contains instance data members
 *
 * \return Friction constant
 */
Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_getFrictionConstant(const Ifx_Math_SpeedPreControl_F16 *const self);

#endif /*IFX_MATH_SPEEDPRECONTROL_F16_H*/
