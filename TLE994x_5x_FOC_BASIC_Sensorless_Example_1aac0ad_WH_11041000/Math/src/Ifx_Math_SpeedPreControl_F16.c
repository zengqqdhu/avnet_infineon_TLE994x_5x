/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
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
/* Includes from math library*/
#include "Ifx_Math_MulShR.h"
#include "Ifx_Math_MulShRSat.h"
#include "Ifx_Math_SubSat.h"
#include "Ifx_Math_AddSat.h"
#include "Ifx_Math_ShLSat.h"

#include "Ifx_Math_SpeedPreControl_F16.h"

/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Calculates the torque component resulting from the moment of inertia
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speed Speed
 * \return Inertial torque
 */
static Ifx_Math_Fract32 Ifx_Math_SpeedPreControl_F16_calcInertialTorque(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    speed);

/**
 * \brief Calculates the torque component resulting from friction
 *
 * \param [in] self Reference to structure that contains instance data members
 * \param [in] speed Speed
 * \return Frictional torque
 */
static Ifx_Math_Fract32 Ifx_Math_SpeedPreControl_F16_calcFrictionalTorque(
    const Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                          speed);

/**
 * \brief Calculates the sum of the torque components
 *
 * \param [in] self Reference to structure that contains instance data members
 * \param [in] inertialTorque Inertial torque
 * \param [in] frictionalTorque Frictional torque
 * \return Sum of torque components
 */
static Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_calcTorqueSum(
    const Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract32                          inertialTorque,
    Ifx_Math_Fract32                          frictionalTorque);

/**
 * \brief Calculates shifts to convert between q formats
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static void Ifx_Math_SpeedPreControl_F16_calcShifts(Ifx_Math_SpeedPreControl_F16 *const self);

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

/* polyspace-begin MISRA2012:D4.14 [Justified:Low] "The caller function has to guarantee that NULL is not passed as
 * argument." */
void Ifx_Math_SpeedPreControl_F16_init(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    frictionConstant,
    Ifx_Math_Fract16Q                   rotorInertiaOverSamplingTime)
{
    self->p_previousSpeed = 0;
    (void)Ifx_Math_SpeedPreControl_F16_setFrictionConstant(self, frictionConstant);
    (void)Ifx_Math_SpeedPreControl_F16_setRotorInertiaOverSamplingTime(self, rotorInertiaOverSamplingTime);
}


Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_execute(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    speed)
{
    Ifx_Math_Fract32 inertialTorque;
    Ifx_Math_Fract32 frictionalTorque;

    /* Calculate torque components */
    inertialTorque   = Ifx_Math_SpeedPreControl_F16_calcInertialTorque(self, speed);
    frictionalTorque = Ifx_Math_SpeedPreControl_F16_calcFrictionalTorque(self, speed);

    return Ifx_Math_SpeedPreControl_F16_calcTorqueSum(self, inertialTorque, frictionalTorque);
}


/* polyspace-end MISRA2012:D4.14 [Justified:Low] "The caller function has to guarantee that NULL is not passed as
 * argument." */
static Ifx_Math_Fract32 Ifx_Math_SpeedPreControl_F16_calcInertialTorque(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    speed)
{
    Ifx_Math_Fract16 speedDiff;

    /* Calculate speed difference and store speed for next period */
    speedDiff             = Ifx_Math_SubSat_F16(speed, self->p_previousSpeed);
    self->p_previousSpeed = speed;

    return Ifx_Math_MulShR_F32_F16F16(speedDiff,
        self->p_rotorInertiaOverSamplingTime.value,
        self->p_inertialTorqueShift);
}


static Ifx_Math_Fract32 Ifx_Math_SpeedPreControl_F16_calcFrictionalTorque(
    const Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                          speed)
{
    return Ifx_Math_MulShR_F32_F16F16(speed, self->p_frictionConstant, self->p_frictionalTorqueShift);
}


static Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_calcTorqueSum(
    const Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract32                          inertialTorque,
    Ifx_Math_Fract32                          frictionalTorque)
{
    Ifx_Math_Fract32 torqueSum;

    /* Calculate sum of torques in common q format */
    torqueSum = Ifx_Math_Add_F32(frictionalTorque, inertialTorque);

    /* Return torque sum in Q15 format */
    return Ifx_Math_Sat_F16_F32(Ifx_Math_ShR_F32(torqueSum, self->p_torqueSumShift));
}


void Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    previousSpeed)
{
    self->p_previousSpeed = previousSpeed;
}


Ifx_Result Ifx_Math_SpeedPreControl_F16_setRotorInertiaOverSamplingTime(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16Q                   rotorInertiaOverSamplingTime)
{
    self->p_rotorInertiaOverSamplingTime = rotorInertiaOverSamplingTime;
    Ifx_Math_SpeedPreControl_F16_calcShifts(self);

    return Ifx_Result_NoError;
}


static void Ifx_Math_SpeedPreControl_F16_calcShifts(Ifx_Math_SpeedPreControl_F16 *const self)
{
    /* In general, SpeedPreControl aims to calculate the following equation:
     *
     *  M   = J/T_s * (w - w_previous) +  d  *  w
     *
     * with the corresponding q formats:
     *
     *  Q15 =   Qx  *        Q15       + Q15 * Q15
     *
     * where Qx stands for a variable q format leading to the questions:
     *
     *  - Which q format does the result of Qx  * Q15 have?
     *  - Which q format does the result of Q15 * Q15 have?
     *  - How to add these two values?
     *
     * The answer to all these questions is to find a common q format to which the results of both multiplications are
     * shifted. To avoid clipping any of the results this common q format must be determined depending on the variable q
     * format Qx which is shown in the following example:
     *
     * Ranges for q formats:
     *   Q13: -4 ... 4
     *   Q15: -1 ... 1
     *   Q17: -0.25 ... 0.25
     *
     * Qx < Q15 (e.g. Q13):
     *  --> 1st multiplication: Q13 * Q15 = Q28
     *  --> 2nd multiplication: Q15 * Q15 = Q30
     *  --> Common q format: Q28 (Q(15 + x))
     *  --> The 2nd result must be shifted from Q30 to Q28 and the sum must be shifted from Q28 to Q15
     *
     * Qx > Q15 (e.g. Q17):
     *  --> 1st multiplication: Q17 * Q15 = Q32
     *  --> 2nd multiplication: Q15 * Q15 = Q30
     *  --> Common q format: Q30
     *  --> The 1st result must be shifted from Q32 to Q30 and the sum must be shifted from Q30 to Q15
     */
    if ((uint8_t)self->p_rotorInertiaOverSamplingTime.qFormat < (uint8_t)Ifx_Math_FractQFormat_q15)
    {
        /* Shift to common q format Qx:
         *
         * Inertial torque:    Qx  * Q15 = Q(15 + x)  --> Shift:  x + 15 - (15 + x) = 0
         * Frictional torque:  Q15 * Q15 = Q(15 + x)  --> Shift: 15 + 15 - (15 + x) = 15 - x
         */
        self->p_inertialTorqueShift   = 0u;
        self->p_frictionalTorqueShift = (uint8_t)Ifx_Math_FractQFormat_q15 -
                                        (uint8_t)self->p_rotorInertiaOverSamplingTime.qFormat;

        /* Shift from common q format Q(15 + x) to output q format (Q15) */
        self->p_torqueSumShift = (uint8_t)self->p_rotorInertiaOverSamplingTime.qFormat;
    }
    else
    {
        /* Shift to common q format Q15:
         *
         * Inertial torque:    Qx  * Q15 = Q30  --> Shift:  x + 15 - 30 = x - 15
         * Frictional torque:  Q15 * Q15 = Q30  --> Shift: 15 + 15 - 30 = 0
         */
        self->p_inertialTorqueShift   = (uint8_t)self->p_rotorInertiaOverSamplingTime.qFormat -
                                        (uint8_t)Ifx_Math_FractQFormat_q15;
        self->p_frictionalTorqueShift = 0u;

        /* Shift from common q format (Q30) to output q format (Q15) */
        self->p_torqueSumShift = (uint8_t)Ifx_Math_FractQFormat_q15;
    }
}


Ifx_Result Ifx_Math_SpeedPreControl_F16_setFrictionConstant(
    Ifx_Math_SpeedPreControl_F16 *const self,
    Ifx_Math_Fract16                    frictionConstant)
{
    self->p_frictionConstant = frictionConstant;

    return Ifx_Result_NoError;
}


Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_getPreviousSpeed(const Ifx_Math_SpeedPreControl_F16 *const self)
{
    return self->p_previousSpeed;
}


Ifx_Math_Fract16Q Ifx_Math_SpeedPreControl_F16_getRotorInertiaOverSamplingTime(
    const Ifx_Math_SpeedPreControl_F16 *const self)
{
    return self->p_rotorInertiaOverSamplingTime;
}


Ifx_Math_Fract16 Ifx_Math_SpeedPreControl_F16_getFrictionConstant(const Ifx_Math_SpeedPreControl_F16 *const self)
{
    return self->p_frictionConstant;
}
