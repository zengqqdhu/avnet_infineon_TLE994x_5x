/*
 * Copyright (c) 2024 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math_Arithmetic_F16.h"
#include "PowerLimitation.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define TWO_THIRDS 21845

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/

/**
 * Enum for power/torque limits
 */
typedef struct Limits
{
    /* Recuperation limit */
    Ifx_Math_Fract16 recuperation;

    /* Supply limit */
    Ifx_Math_Fract16 supply;
}Limits;

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Calculates power limits
 *
 * This function calculates the recuperation and supply power limits by calling the respective functions.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] currents Cartesian currents (d-q or alpha-beta)
 * \param [in] dcLinkVoltage DC-link voltage
 * \return Power limits
 */
static Limits calcPowerLimits(PowerLimitation *self, Ifx_Math_CmpFract16 currents, Ifx_Math_Fract16 dcLinkVoltage);

/**
 * \brief Calculates the resistive losses
 *
 * This component calculates the resistive power losses from the cartesian currents (d-q or alpha-beta) and the phase
 * resistance. Without losing generality, the equation below shows the equation for d-q coordinates.
 *
 * P_loss = R * (i_d^2 + i_q^2)
 *
 * \param [in] currents Cartesian currents (d-q or alpha-beta)
 * \param [in] phaseRes Phase resistance
 * \return Resistive losses
 */
static Ifx_Math_Fract16 calcResistiveLosses(Ifx_Math_CmpFract16 currents, Ifx_Math_Fract16 phaseRes);

/**
 * \brief Calculates the recuperation power limit
 *
 * This function calculates the recuperation power limit from the resistive losses and the DC input power for the
 * recuperation case as follows:
 *
 * P_rec = P_{DC,rec} + P_loss
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] dcLinkVoltage DC-link voltage
 * \param [in] resLosses Resistive losses
 * \return Recuperation power limit
 */
static Ifx_Math_Fract16 calcRecuperationPowerLimit(
    PowerLimitation *self,
    Ifx_Math_Fract16 dcLinkVoltage,
    Ifx_Math_Fract16 resLosses);

/**
 * \brief Calculates the DC input power
 *
 * This function calculates the DC input power from the DC-link voltage and a input current limit as follows:
 *
 * P_DC = 2/3 * u_DC * i_DC
 *
 * Note that the 2/3 is introduced to this equation due to the chose base value approach
 *
 * \param [in] dcLinkVoltage DC-link voltage
 * \param [in] currentLimit Input current limit
 * \return DC input power
 */
static Ifx_Math_Fract16 calcDcInputPower(Ifx_Math_Fract16 dcLinkVoltage, Ifx_Math_Fract16 currentLimit);

/**
 * \brief Calculates the supply power limit
 *
 * This function calculates the supply power limit from the resistive losses and the DC input power for the
 * supply case as follows:
 *
 * P_rec = P_{DC,sup} - P_loss
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] dcLinkVoltage DC-link voltage
 * \param [in] resLosses Resistive losses
 * \return Supply power limit
 */
static Ifx_Math_Fract16 calcSupplyPowerLimit(
    PowerLimitation *self,
    Ifx_Math_Fract16 dcLinkVoltage,
    Ifx_Math_Fract16 resLosses);

/**
 * \brief Calculates torque limits
 *
 * This function calculates supply and recuperation torque limits from the supply and recuperation power limtits, and
 * the speed as follows:
 *
 * tau_rec = P_rec / |omega|
 * tau_sup = P_sup / |omega|
 *
 * \param [in] speed Speed
 * \param [in] powerLimits Power limits
 * \return torque limits
 */
static Limits calcTorqueLimits(Ifx_Math_Fract16 speed, Limits powerLimits);

/**
 * \brief Assigns torque limits
 *
 * This functions assigns the supply and recuperation torque limits to the lower and upper torque limits depending
 * on the direction of rotation (determined from the speed) as follows:
 *
 *  1. positive direction of rotation
 *       lower limit = -recuperation limit
 *       upper limit = supply limit
 *  2. negative direction of rotation
 *       lower limit = -supply limit
 *       upper limit = recuperation limit
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] torqueLimits Torque limits
 * \param [inout] speed Speed
 */
static Ifx_Math_Fract16 limitTorque(Limits torqueLimits, Ifx_Math_Fract16 refTorque, Ifx_Math_Fract16 speed);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void PowerLimitation_init(PowerLimitation *self, PowerLimitation_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;
}


Ifx_Math_Fract16 PowerLimitation_execute(
    PowerLimitation    *self,
    Ifx_Math_Fract16    refTorque,
    Ifx_Math_CmpFract16 currents,
    Ifx_Math_Fract16    dcLinkVoltage,
    Ifx_Math_Fract16    speed)
{
    Limits powerLimits;
    Limits torqueLimits;

    /* Determine torque limits */
    powerLimits  = calcPowerLimits(self, currents, dcLinkVoltage);
    torqueLimits = calcTorqueLimits(speed, powerLimits);

    return limitTorque(torqueLimits, refTorque, speed);
}


static Limits calcPowerLimits(PowerLimitation *self, Ifx_Math_CmpFract16 currents, Ifx_Math_Fract16 dcLinkVoltage)
{
    Ifx_Math_Fract16 resLosses;
    Limits           powerLimits;

    /* Calculate recuperation and supply power limits */
    resLosses                = calcResistiveLosses(currents, self->param->phaseRes);
    powerLimits.recuperation = calcRecuperationPowerLimit(self, dcLinkVoltage, resLosses);
    powerLimits.supply       = calcSupplyPowerLimit(self, dcLinkVoltage, resLosses);

    return powerLimits;
}


static Ifx_Math_Fract16 calcResistiveLosses(Ifx_Math_CmpFract16 currents, Ifx_Math_Fract16 phaseRes)
{
    int32_t realCurrentSquared;
    int32_t imagCurrentSquared;
    int16_t currentSum;

    /* Calculate squared current amplitude */
    realCurrentSquared = (int32_t)currents.real * (int32_t)currents.real;
    imagCurrentSquared = (int32_t)currents.imag * (int32_t)currents.imag;
    currentSum         = (int16_t)((realCurrentSquared + imagCurrentSquared) >> 15);

    /* Calculate resistive losses */
    return Ifx_Math_Mul_F16(currentSum, phaseRes);
}


static Ifx_Math_Fract16 calcRecuperationPowerLimit(
    PowerLimitation *self,
    Ifx_Math_Fract16 dcLinkVoltage,
    Ifx_Math_Fract16 resLosses)
{
    Ifx_Math_Fract16 dcInputPower;
    Ifx_Math_Fract16 recuperationPowerLimit;
    dcInputPower           = calcDcInputPower(dcLinkVoltage, self->param->recCurrentLimit);
    recuperationPowerLimit = dcInputPower + resLosses;

    return recuperationPowerLimit;
}


static Ifx_Math_Fract16 calcDcInputPower(Ifx_Math_Fract16 dcLinkVoltage, Ifx_Math_Fract16 currentLimit)
{
    Ifx_Math_Fract16 product;
    product = Ifx_Math_Mul_F16(dcLinkVoltage, currentLimit);

    return Ifx_Math_Mul_F16(TWO_THIRDS, product);
}


static Ifx_Math_Fract16 calcSupplyPowerLimit(
    PowerLimitation *self,
    Ifx_Math_Fract16 dcLinkVoltage,
    Ifx_Math_Fract16 resLosses)
{
    Ifx_Math_Fract16 dcInputPower;
    Ifx_Math_Fract16 supplyPowerLimit;
    dcInputPower     = calcDcInputPower(dcLinkVoltage, self->param->supplyCurrentLimit);
    supplyPowerLimit = dcInputPower - resLosses;

    if (supplyPowerLimit < 0)
    {
        supplyPowerLimit = 0;
    }

    return supplyPowerLimit;
}


static Limits calcTorqueLimits(Ifx_Math_Fract16 speed, Limits powerLimits)
{
    Ifx_Math_Fract16 absSpeed;
    Limits           torqueLimits;
    absSpeed                  = Ifx_Math_Abs_F16(speed);
    torqueLimits.recuperation = Ifx_Math_DivSat_F16(powerLimits.recuperation, absSpeed);
    torqueLimits.supply       = Ifx_Math_DivSat_F16(powerLimits.supply, absSpeed);

    return torqueLimits;
}


static Ifx_Math_Fract16 limitTorque(Limits torqueLimits, Ifx_Math_Fract16 refTorque, Ifx_Math_Fract16 speed)
{
    Ifx_Math_Fract16 lowerLimit;
    Ifx_Math_Fract16 upperLimit;
    Ifx_Math_Fract16 limitedRefTorque;

    if (speed > 0)
    {
        lowerLimit = Ifx_Math_Neg_F16(torqueLimits.recuperation);
        upperLimit = torqueLimits.supply;
    }
    else
    {
        lowerLimit = Ifx_Math_Neg_F16(torqueLimits.supply);
        upperLimit = torqueLimits.recuperation;
    }

    if (refTorque < lowerLimit)
    {
        limitedRefTorque = lowerLimit;
    }
    else if (refTorque > upperLimit)
    {
        limitedRefTorque = upperLimit;
    }
    else
    {
        limitedRefTorque = refTorque;
    }

    return limitedRefTorque;
}
