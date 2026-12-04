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
#include "Ifx_Math_BEMFADC_F16.h"
#include "Ifx_Math_BEMFADC_F16_private.h"
#include "Ifx_Math_BEMFADC_F16_Cfg.h"
#include "Ifx_Math_Abs.h"
#include "Ifx_Math_MulShL.h"
#include "Ifx_Math_MulShR.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Clarke.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_Math_BEMFADC_F16_init(Ifx_Math_BEMFADC_F16 *const self, Ifx_Math_BEMFADC_F16_Param *const param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize outputs */
    self->output.bemfVoltage.amplitude = 0;
    self->output.bemfVoltage.angle     = 0;

    /* Initialize self struct */
    self->angleDeltaSumQ16                    = 0;
    self->bemfVoltagePolarAngleRaw            = 0;
    self->bemfVoltagePolarAngleRawPrevious    = 0;
    self->initialSpeedQ15                     = 0;
    self->executionCycleCounter               = 0U;
    self->state                               = Ifx_Math_BEMFADC_F16_State_init;
    self->enable                              = false;
    self->bemfPolarAmplitudeAboveStallVoltage = false;
}


void Ifx_Math_BEMFADC_F16_execute(Ifx_Math_BEMFADC_F16 *self, Ifx_Math_3PhaseFract16 phase, Ifx_Math_Fract16 speedQ15)
{
    Ifx_Math_BEMFADC_F16_State nextState;

    switch (self->state)
    {
        case Ifx_Math_BEMFADC_F16_State_init:
            nextState = Ifx_Math_BEMFADC_F16_p_stateInit();
            break;

        case Ifx_Math_BEMFADC_F16_State_off:
            nextState = Ifx_Math_BEMFADC_F16_p_stateOff(self);
            break;

        case Ifx_Math_BEMFADC_F16_State_initMeasureDeltaAngleOverTime:
            nextState = Ifx_Math_BEMFADC_F16_p_stateInitMeasureDeltaAngleOverTime(self, phase, speedQ15);
            break;

        case Ifx_Math_BEMFADC_F16_State_measureDeltaAngleOverTime:
            nextState = Ifx_Math_BEMFADC_F16_p_stateMeasureDeltaAngleOverTime(self, phase, speedQ15);
            break;

        case Ifx_Math_BEMFADC_F16_State_continuousEstimation:
            nextState = Ifx_Math_BEMFADC_F16_p_stateContinuousEstimation(self, phase, speedQ15);
            break;

        default:
            nextState = Ifx_Math_BEMFADC_F16_State_init;
            break;
    }

    self->state = nextState;
}


static void Ifx_Math_BEMFADC_F16_p_signalProcessing(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15)
{
    uint32_t                    angleUnsignedCompensationQ32;
    Ifx_Math_PolarFract16       bemfVoltagePolarRaw;
    Ifx_Math_CmpFract16         bemfSpaceVector; /* stator-fixed space vector */
    Ifx_Math_BEMFADC_F16_Output output;

    /* Perform Clarke transformation of BEMF signals */
    bemfSpaceVector = Ifx_Math_Clarke_Elementary_F16(phase);

    /* Convert BEMF signals to polar coordinates for angle correction. */
    bemfVoltagePolarRaw = Ifx_Math_CartToPolar_F16(bemfSpaceVector);

    /* Store uncorrected BEMF angle, required in state-machine for initial speed calculation */
    self->bemfVoltagePolarAngleRaw = bemfVoltagePolarRaw.angle;

    /* Calculate speed dependent correction of BEMF angle */
    angleUnsignedCompensationQ32 = Ifx_Math_BEMFADC_F16_p_calcAngleIncrement(speedQ15,
        self->param->bemfDelayToBeCompensated);

    /* Write corrected BEMF voltage in output structure */
    output.bemfVoltage.amplitude = bemfVoltagePolarRaw.amplitude;
    output.bemfVoltage.angle     = bemfVoltagePolarRaw.angle + angleUnsignedCompensationQ32;

    /* Write outout all at once */
    self->output = output;

    /* Run BEMF amplitude stall detection */
    self->bemfPolarAmplitudeAboveStallVoltage = Ifx_Math_BEMFADC_F16_p_checkBemfAmplitudeAboveStall(
        self->output.bemfVoltage.amplitude);
}


static bool Ifx_Math_BEMFADC_F16_p_checkBemfAmplitudeAboveStall(Ifx_Math_Fract16 bemfAmplitudeQ15)
{
    return bemfAmplitudeQ15 >= IFX_MATH_BEMFADC_F16_BEMF_AMPLITUDE_STALL_Q15;
}


static uint32_t Ifx_Math_BEMFADC_F16_p_calcAngleIncrement(Ifx_Math_Fract16 speedQ15, Ifx_Math_Fract16 deltaTimeQ15)
{
    /* speed = deltaAngle / deltaTime --> deltaAngle = speed * deltaTime.
     * Where angle result is in Q32 format: (2^15*2^15*2^2)=2^32. */
    const uint8_t qShiftLeft = 32u - 15u - 15u;

    /* result is always positive, because it is like adding 360DDEG to the result. */
    uint32_t      angleUnsignedIncrement = (uint32_t)Ifx_Math_MulShL_F32_F16F16(speedQ15, deltaTimeQ15, qShiftLeft);

    return angleUnsignedIncrement;
}


static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateInit(void)
{
    return Ifx_Math_BEMFADC_F16_State_off;
}


static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateOff(Ifx_Math_BEMFADC_F16 *self)
{
    Ifx_Math_BEMFADC_F16_State nextState;

    if (self->enable)
    {
        Ifx_Math_BEMFADC_F16_p_initMeasureDeltaAngleOverTimeEntry(self);
        nextState = Ifx_Math_BEMFADC_F16_State_initMeasureDeltaAngleOverTime;
    }
    else
    {
        nextState = Ifx_Math_BEMFADC_F16_State_off;
    }

    return nextState;
}


static void Ifx_Math_BEMFADC_F16_p_initMeasureDeltaAngleOverTimeEntry(Ifx_Math_BEMFADC_F16 *self)
{
    self->angleDeltaSumQ16                 = 0;
    self->bemfVoltagePolarAngleRawPrevious = 0U;
    self->bemfVoltagePolarAngleRaw         = 0U;
    self->initialSpeedQ15                  = 0;
    self->executionCycleCounter            = 0U;
}


static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateInitMeasureDeltaAngleOverTime(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15)
{
    Ifx_Math_BEMFADC_F16_State nextState = Ifx_Math_BEMFADC_F16_State_initMeasureDeltaAngleOverTime;

    /* Calculate BEMF signal in stator-fixed polar coordinates (incl. signal validation). */
    Ifx_Math_BEMFADC_F16_p_signalProcessing(self, phase, speedQ15);

    /* Init previous BEMF voltage polar angle */
    self->bemfVoltagePolarAngleRawPrevious = self->bemfVoltagePolarAngleRaw;

    /* Increment the execution counter */
    Ifx_Math_BEMFADC_F16_p_incrementExecutionCounter(self);

    if (!self->enable)
    {
        nextState = Ifx_Math_BEMFADC_F16_State_off;
    }
    else if (!self->bemfPolarAmplitudeAboveStallVoltage)
    {
        /* Stay in this state until voltage amplitude is high enough to be evaluated */
        self->executionCycleCounter = 0;
    }
    else if (Ifx_Math_BEMFADC_F16_p_executionCounterLimitReached(self, IFX_BEMFADC_F16_P_INIT_MEASUREMENT_CYCLES))
    {
        self->executionCycleCounter = 0;
        nextState                   = Ifx_Math_BEMFADC_F16_State_measureDeltaAngleOverTime;
    }
    else
    {
        /* do nothing, stay in this state */
    }

    return nextState;
}


static bool Ifx_Math_BEMFADC_F16_p_isMonotonicIncreasingAngleDeltaSum(
    Ifx_Math_Fract32 angleDeltaSumActQ16,
    Ifx_Math_Fract32 angleDeltaSumOldQ16)
{
    bool isMonotonic = false;

    if ((Ifx_Math_Abs_F32(angleDeltaSumActQ16) < Ifx_Math_Abs_F32(angleDeltaSumOldQ16)))
    {
        isMonotonic = false;
    }
    else
    {
        isMonotonic = true;
    }

    return isMonotonic;
}


static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateMeasureDeltaAngleOverTime(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15)
{
    Ifx_Math_Fract32           angleDeltaActualQ16;
    Ifx_Math_Fract32           angleDeltaSumOldQ16       = 0;
    Ifx_Math_BEMFADC_F16_State nextState                 = Ifx_Math_BEMFADC_F16_State_measureDeltaAngleOverTime;
    bool                       bemfPolarAngleIsMonotonic = false;
    uint32_t                   angleDiffRaw;

    /* Calculate BEMF signal in stator-fixed polar coordinates (incl. signal validation). */
    Ifx_Math_BEMFADC_F16_p_signalProcessing(self, phase, speedQ15);

    /* Calculate angle difference */
    angleDiffRaw = (self->bemfVoltagePolarAngleRaw - self->bemfVoltagePolarAngleRawPrevious);

    /* Calculate delta of actual values. Overflow is not to be taken into account.
     * This is due to natural angle overflow at 2*PI, equivalent to 2^32. */
    angleDeltaActualQ16 = Ifx_Math_ShR_F32((Ifx_Math_Fract32)angleDiffRaw, (uint8_t)Ifx_Math_FractQFormat_q16);

    /* Save actual angle for next cycle */
    self->bemfVoltagePolarAngleRawPrevious = self->bemfVoltagePolarAngleRaw;

    /* Save actual delta angle sum for comparision below, before updating the actual sum. */
    angleDeltaSumOldQ16 = self->angleDeltaSumQ16;

    /* Sum up deltas */
    self->angleDeltaSumQ16 += angleDeltaActualQ16;

    /* Check if angle is monotonic increasing */
    bemfPolarAngleIsMonotonic = Ifx_Math_BEMFADC_F16_p_isMonotonicIncreasingAngleDeltaSum(self->angleDeltaSumQ16,
        angleDeltaSumOldQ16);

    if (!self->enable)
    {
        nextState = Ifx_Math_BEMFADC_F16_State_off;
    }
    else if (self->bemfPolarAmplitudeAboveStallVoltage
             && bemfPolarAngleIsMonotonic)
    {
        /* Increment the execution counter */
        Ifx_Math_BEMFADC_F16_p_incrementExecutionCounter(self);

        /* Set state depending on execution counter value */
        if (Ifx_Math_BEMFADC_F16_p_executionCounterLimitReached(self, self->param->deltaTimeForInitSpeedCalc_cycles))
        {
            Ifx_Math_BEMFADC_F16_p_initialSpeedCalculation(self);

            /* Enter next state */
            nextState = Ifx_Math_BEMFADC_F16_State_continuousEstimation;
        }
    }
    else
    {
        /* BEMF voltage vector polar not ok, restart signal evaluation */
        Ifx_Math_BEMFADC_F16_p_initMeasureDeltaAngleOverTimeEntry(self);
        nextState = Ifx_Math_BEMFADC_F16_State_initMeasureDeltaAngleOverTime;
    }

    return nextState;
}


static void Ifx_Math_BEMFADC_F16_p_incrementExecutionCounter(Ifx_Math_BEMFADC_F16 *self)
{
    if (self->executionCycleCounter < (uint16_t)UINT16_MAX)
    {
        self->executionCycleCounter++;
    }
}


static bool Ifx_Math_BEMFADC_F16_p_executionCounterLimitReached(
    Ifx_Math_BEMFADC_F16 *self,
    uint16_t              executionCounterLimit)
{
    bool limitReached;

    if (self->executionCycleCounter >= executionCounterLimit)
    {
        limitReached = true;
    }
    else
    {
        limitReached = false;
    }

    return limitReached;
}


static void Ifx_Math_BEMFADC_F16_p_initialSpeedCalculation(Ifx_Math_BEMFADC_F16 *self)
{
    /* Shift from Qx to Q15 format */
    uint8_t qX2Q15Shift = Ifx_Math_MulShR_ShiftMul(Ifx_Math_FractQFormat_q16,
        self->param->reciprocalOfDeltaTimeForInitSpeedCalc.qFormat,
        Ifx_Math_FractQFormat_q15);

    /* Initial speed = self->angleDelta*(1/deltaTime) */
    self->initialSpeedQ15 =
        (Ifx_Math_Fract16)Ifx_Math_ShR_F32(((Ifx_Math_Fract32)self->angleDeltaSumQ16 *
                                            (Ifx_Math_Fract32)self->param->reciprocalOfDeltaTimeForInitSpeedCalc.value),
            qX2Q15Shift);
}


static Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_p_stateContinuousEstimation(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15)
{
    Ifx_Math_BEMFADC_F16_State nextState = Ifx_Math_BEMFADC_F16_State_continuousEstimation;

    /* Calculate BEMF signal in stator-fixed polar coordinates (incl. signal validation). */
    Ifx_Math_BEMFADC_F16_p_signalProcessing(self, phase, speedQ15);

    if (!self->enable)
    {
        nextState = Ifx_Math_BEMFADC_F16_State_off;
    }
    else if (!self->bemfPolarAmplitudeAboveStallVoltage)
    {
        /* BEMF voltage too low --> STALL, restart signal evaluation */
        Ifx_Math_BEMFADC_F16_p_initMeasureDeltaAngleOverTimeEntry(self);
        nextState = Ifx_Math_BEMFADC_F16_State_initMeasureDeltaAngleOverTime;
    }
    else
    {
        /* do nothing, stay in this state */
    }

    return nextState;
}
