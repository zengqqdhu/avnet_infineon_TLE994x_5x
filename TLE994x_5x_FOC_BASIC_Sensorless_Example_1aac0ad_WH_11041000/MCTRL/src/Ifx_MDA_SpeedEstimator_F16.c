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
#include "Ifx_MDA_SpeedEstimator_F16.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_Sin.h"
#include "Ifx_Math_Cos.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
void Ifx_MDA_SpeedEstimator_F16_calculateEstimatedAngle(
    Ifx_MDA_SpeedEstimator_F16 *self,
    Ifx_Math_Fract16            angleDiff,
    Ifx_Math_Fract16            speed);
void Ifx_MDA_SpeedEstimator_F16_calculateEstimatedSpeed(Ifx_MDA_SpeedEstimator_F16 *self, Ifx_Math_Fract16 angleDiff);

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
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*--------------------------Function Implementations--------------------------*/
/******************************************************************************/
void Ifx_MDA_SpeedEstimator_F16_init(Ifx_MDA_SpeedEstimator_F16 *self, Ifx_MDA_SpeedEstimator_F16_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize members of self struct */
    self->angleState              = 0U;
    self->speedState              = 0;
    self->p_output.estimatedAngle = 0U;
    self->p_output.estimatedSpeed = 0;
}


void Ifx_MDA_SpeedEstimator_F16_execute(Ifx_MDA_SpeedEstimator_F16 *self, SinCos sinCos)
{
    Ifx_MDA_SpeedEstimator_F16_Output output;
    uint32_t                          previousAngle;
    Ifx_Math_Fract16                  previousSpeed;
    Ifx_Math_Fract16                  sinPreviousAngle;
    Ifx_Math_Fract16                  cosPreviousAngle;
    uint16_t                          angleDiff;
    Ifx_Math_Fract16                  angleDiffWrapped;

    /* Get angle and speed from previous integrator cycle */
    previousAngle = self->angleState;
    previousSpeed = self->speedState;

    /* Calculate angle difference using x-y = sin(x-y) for small errors */
    sinPreviousAngle = Ifx_Math_Sin_F16(previousAngle);
    cosPreviousAngle = Ifx_Math_Cos_F16(previousAngle);
    angleDiff        =
        Ifx_Math_Mul_F16(sinCos.sin, cosPreviousAngle) - Ifx_Math_Mul_F16(sinCos.cos, sinPreviousAngle);

    /* Wrap angle difference from [0, 2*pi) to [-pi, pi) */
    if (angleDiff >= 0x8000U)
    {
        angleDiffWrapped = (Ifx_Math_Fract16)((Ifx_Math_Fract32)(angleDiff) - (Ifx_Math_Fract32)(0x10000U));
    }
    else
    {
        angleDiffWrapped = (Ifx_Math_Fract16)angleDiff;
    }

    /* Calculate new angle and speed */
    Ifx_MDA_SpeedEstimator_F16_calculateEstimatedAngle(self, angleDiffWrapped, previousSpeed);
    Ifx_MDA_SpeedEstimator_F16_calculateEstimatedSpeed(self, angleDiffWrapped);

    /* Set outputs */
    output.estimatedAngle = previousAngle;
    output.estimatedSpeed = previousSpeed;
    self->p_output        = output;
}


void Ifx_MDA_SpeedEstimator_F16_calculateEstimatedAngle(
    Ifx_MDA_SpeedEstimator_F16 *self,
    Ifx_Math_Fract16            angleDiff,
    Ifx_Math_Fract16            speed)
{
    uint32_t errorTerm;
    uint32_t speedTerm;
    uint32_t integratorInputQ15;
    uint32_t integratorInput;

    /* Calculate new angle:
     * phi_k+1 = phi_k + Ts * omega_k + Ka * (input_k - phi_k) */
    errorTerm =
        Ifx_Math_MulShR_F32_F16F16(angleDiff, self->param->angleGain.value,
            (uint8_t)(self->param->angleGain.qFormat) + 1);
    speedTerm          = Ifx_Math_Mul_F16(speed, self->param->samplingTime);
    integratorInputQ15 = (errorTerm + speedTerm);

    if (integratorInputQ15 >= 0)
    {
        integratorInput = ((uint32_t)integratorInputQ15) << 17U;
    }
    else
    {
        integratorInput = 0xFFFFFFFF - (((uint32_t)(-integratorInputQ15)) << 17U);
    }

    self->angleState = self->angleState + integratorInput;
}


void Ifx_MDA_SpeedEstimator_F16_calculateEstimatedSpeed(Ifx_MDA_SpeedEstimator_F16 *self, Ifx_Math_Fract16 angleDiff)
{
    Ifx_Math_Fract32 integratorInput;
    Ifx_Math_Fract32 integratorState;

    /* Calculate new speed:
     * omega_k+1 = omega_k + Ks * (input_k - phi_k) */
    integratorInput =
        Ifx_Math_MulShR_F32_F16F16(angleDiff, self->param->speedGain.value,
            (uint8_t)(self->param->speedGain.qFormat) + 1);
    integratorState  = Ifx_Math_Add_F32((Ifx_Math_Fract32)self->speedState, integratorInput);
    self->speedState = Ifx_Math_Sat_F16_F32(integratorState);
}
