/*
 * Copyright (c) 2024 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/**
 * \file PowerLimitation.h
 * \brief Brief information about the component
 */

#ifndef POWERLIMITATION_H
#define POWERLIMITATION_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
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
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * Parameter structure containing configuration of the component
 */
typedef struct PowerLimitation_Param
{
    /**
     * Contains the phase resistance of the motor windings
     */
    Ifx_Math_Fract16 phaseRes;

    /**
     * Contains the input current limit if power is recuperated
     */
    Ifx_Math_Fract16 recCurrentLimit;

    /**
     * Contains the input current limit power is supplied
     */
    Ifx_Math_Fract16 supplyCurrentLimit;
}PowerLimitation_Param;

/**
 * Data structure that stores all data of module instance.
 */
typedef struct PowerLimitation
{
    /**
     * Pointer to parameter structure
     */
    PowerLimitation_Param *param;
}PowerLimitation;

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/

/**
 * Global variable which holds default parameter values
 */
extern PowerLimitation_Param g_powerLimitationParam;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 * \brief Initializes the power limitation module
 *
 * Initialize self struct parameters. Configure the parameters using the provided parameter structure.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] param Pointer to parameter structure containing configuration of the component
 */
void PowerLimitation_init(PowerLimitation *self, PowerLimitation_Param *param);

/**
 * \brief Executes the power limitation module
 *
 * This function calculates power limits depending on the cartesian current, DC-link voltage, and the recuperation and
 * supply current limits. Using the speed and these power limits, torque limits are determined and applied to the
 * reference torque.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] refTorque Reference torque
 * \param [in] currents Cartesian currents (d-q or alpha-beta)
 * \param [in] dcLinkVoltage DC-link voltage
 * \param [in] speed Speed
 * \return Limited reference torque
 */
Ifx_Math_Fract16 PowerLimitation_execute(
    PowerLimitation    *self,
    Ifx_Math_Fract16    refTorque,
    Ifx_Math_CmpFract16 currents,
    Ifx_Math_Fract16    dcLinkVoltage,
    Ifx_Math_Fract16    speed);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

#endif /* POWERLIMITATION_H */
