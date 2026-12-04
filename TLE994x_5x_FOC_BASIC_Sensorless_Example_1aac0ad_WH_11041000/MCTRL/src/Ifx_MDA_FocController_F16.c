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

#include "Ifx_MDA_FocController_F16.h"

/* C library */
#include "stddef.h"

/* Math library */
#include "Ifx_Compiler.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_Sqrt.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define LUT_SHIFT (15 - IFX_MATH_ADVANCEDMATH_F16_CFG_SQRT_TABLE_SIZE)

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
static Ifx_Math_CmpFract16 calcFeedforwardVoltage(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_CmpFract16        current);
static Ifx_Math_Fract16 calcFeedforwardDVoltage(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           qCurrent);
static Ifx_Math_Fract16 calcFeedforwardQVoltage(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           dCurrent);
static Ifx_Math_Fract16 calcMaxVoltage(Ifx_Math_Fract16 maxVoltageAmplitude, Ifx_Math_Fract16 voltage);
static void             simplePi(SimplePi *self, int16_t error, int16_t limit, int16_t feedforward);

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_MDA_FocController_F16_init(Ifx_MDA_FocController_F16 *self, Ifx_MDA_FocController_F16_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize outputs to 0 */
    self->p_output.voltageDQ.real = 0;
    self->p_output.voltageDQ.imag = 0;

    /* Init d PI controller */
    self->dPi.propGain.gain   = param->propGain.value;
    self->dPi.propGain.shift  = (uint16_t)param->propGain.qFormat;
    self->dPi.integGain.gain  = param->integGainSamplingTime.value;
    self->dPi.integGain.shift = ((uint16_t)param->integGainSamplingTime.qFormat) - 15u;
    self->dPi.integratorState = 0;
    self->dPi.windup          = Windup_None;

    /* Init q PI controller */
    self->qPi.propGain.gain   = param->propGain.value;
    self->qPi.propGain.shift  = (uint16_t)param->propGain.qFormat;
    self->qPi.integGain.gain  = param->integGainSamplingTime.value;
    self->qPi.integGain.shift = ((uint16_t)param->integGainSamplingTime.qFormat) - 15u;
    self->qPi.integratorState = 0;
    self->qPi.windup          = Windup_None;
}


void Ifx_MDA_FocController_F16_execute(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_CmpFract16        dqCurrent,
    Ifx_Math_CmpFract16        dqCommand,
    Ifx_Math_Fract16           maxVoltageAmplitude,
    Ifx_Math_Fract16           speed)
{
    Ifx_MDA_FocController_F16_Output output;
    Ifx_Math_CmpFract16              currentError;
    Ifx_Math_CmpFract16              feedforwardVoltage;
    Ifx_Math_CmpFract16              maxVoltage;

    /* Decoupling */
    feedforwardVoltage = calcFeedforwardVoltage(self, speed, dqCommand);

    /* d current PI */
    currentError.real              = dqCommand.real - dqCurrent.real;
    maxVoltage.real                = maxVoltageAmplitude;
    simplePi(&(self->dPi), currentError.real, maxVoltage.real, feedforwardVoltage.real);
    output.unlimitedVoltageDQ.real = self->dPi.output.unlimitedOutput;
    output.voltageDQ.real          = self->dPi.output.limitedOutput;

    /* q current PI */
    currentError.imag              = dqCommand.imag - dqCurrent.imag;
    maxVoltage.imag                = calcMaxVoltage(maxVoltageAmplitude, output.voltageDQ.real);
    simplePi(&(self->qPi), currentError.imag, maxVoltage.imag, feedforwardVoltage.imag);
    output.unlimitedVoltageDQ.imag = self->qPi.output.unlimitedOutput;
    output.voltageDQ.imag          = self->qPi.output.limitedOutput;

    /* Store output in self struct */
    self->p_output = output;
}


static Ifx_Math_CmpFract16 calcFeedforwardVoltage(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_CmpFract16        current)
{
    Ifx_Math_CmpFract16 feedforwardVoltage;
    feedforwardVoltage.real = calcFeedforwardDVoltage(self, speed, current.imag);
    feedforwardVoltage.imag = calcFeedforwardQVoltage(self, speed, current.real);

    return feedforwardVoltage;
}


static Ifx_Math_Fract16 calcFeedforwardDVoltage(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           qCurrent)
{
    Ifx_Math_Fract16 statorFlux;
    statorFlux = Ifx_Math_Mul_F16(self->param->qInductance, qCurrent);

    return -Ifx_Math_Mul_F16(statorFlux, speed);
}


static Ifx_Math_Fract16 calcFeedforwardQVoltage(
    Ifx_MDA_FocController_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           dCurrent)
{
    Ifx_Math_Fract16 statorFlux;
    Ifx_Math_Fract16 flux;
    statorFlux = Ifx_Math_Mul_F16(self->param->dInductance, dCurrent);
    flux       = statorFlux + self->param->pmFlux;

    return Ifx_Math_Mul_F16(flux, speed);
}


static Ifx_Math_Fract16 calcMaxVoltage(Ifx_Math_Fract16 maxVoltageAmplitude, Ifx_Math_Fract16 voltage)
{
    Ifx_Math_Fract32 maxAmpSqr;
    Ifx_Math_Fract32 voltSqr;
    Ifx_Math_Fract32 remVoltSqr;

    /* Calculate remaining voltage: u_rem = sqrt(u_max^2 - u^2) */
    maxAmpSqr  = (Ifx_Math_Fract32)maxVoltageAmplitude * (Ifx_Math_Fract32)maxVoltageAmplitude;
    voltSqr    = (Ifx_Math_Fract32)voltage * (Ifx_Math_Fract32)voltage;
    remVoltSqr = maxAmpSqr - voltSqr;

    return Ifx_Math_AdvancedMath_F16_sqrtTable[remVoltSqr >> (LUT_SHIFT + 15)];
}


static void simplePi(SimplePi *self, int16_t error, int16_t limit, int16_t feedforward)
{
    SimplePi_Output piOutput;
    int32_t         propGainError;
    int32_t         integGainError;
    int32_t         output;

    /* Calculate the proportional and integral part of the PI controller */
    propGainError            = ((int32_t)error * (int32_t)self->propGain.gain) >> self->propGain.shift;
    integGainError           = ((int32_t)error * (int32_t)self->integGain.gain) >> self->integGain.shift;
    output                   = (int32_t)feedforward + propGainError + (self->integratorState >> 15);
    piOutput.unlimitedOutput = (int16_t)output;

    /* Saturate output */
    if (output >= (int32_t)limit)
    {
        output = (int32_t)limit;

        if (error > 0)
        {
            self->windup = Windup_Positive;
        }
        else
        {
            self->windup = Windup_None;
        }
    }
    else if (output <= -((int32_t)limit))
    {
        output = (int32_t)(-limit);

        if (error < 0)
        {
            self->windup = Windup_Negative;
        }
        else
        {
            self->windup = Windup_None;
        }
    }
    else
    {
        self->windup = Windup_None;
    }

    /* Update integrator state */
    if (self->windup == Windup_None)
    {
        self->integratorState += integGainError;
    }

    piOutput.limitedOutput = (int16_t)output;
    self->output           = piOutput;
}


void Ifx_MDA_FocController_F16_reset(Ifx_MDA_FocController_F16 *self)
{
    /* Reset outputs */
    self->p_output.voltageDQ.real = 0;
    self->p_output.voltageDQ.imag = 0;
    self->dPi.integratorState     = 0;
    self->qPi.integratorState     = 0;
}


Ifx_Result Ifx_MDA_FocController_F16_setPropGain(Ifx_MDA_FocController_F16 *self, Ifx_Math_Fract16Q propGain)
{
    self->dPi.propGain.gain  = propGain.value;
    self->dPi.propGain.shift = (uint16_t)propGain.qFormat;
    self->qPi.propGain.gain  = propGain.value;
    self->qPi.propGain.shift = (uint16_t)propGain.qFormat;

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_FocController_F16_setIntegGain(Ifx_MDA_FocController_F16 *self, Ifx_Math_Fract16Q integGain)
{
    self->dPi.integGain.gain  = integGain.value;
    self->dPi.integGain.shift = ((uint16_t)integGain.qFormat) - 15u;
    self->qPi.integGain.gain  = integGain.value;
    self->qPi.integGain.shift = ((uint16_t)integGain.qFormat) - 15u;

    return Ifx_Result_NoError;
}
