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
#include "Ifx_Math_BEMFSigConverter_F16.h"
#include "Ifx_Math_BEMFSigConverter_F16_private.h"
#include "Ifx_Math_BEMFSigConverter_F16_Cfg.h"

#include "Ifx_Math_AbsSat.h"
#include "Ifx_Math_MulShR.h"
#include "Ifx_Math_MulShL.h"
#include "Ifx_Math_Mul.h"
#include "Ifx_Math_Neg.h"
#include "Ifx_Math_Sat.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/**
 * Value of the sector change counter at which the initial speed measurement for one rotation starts. The first
 * couple of sector changes are not used for the initial speed measurement yet to improve stability. Minimum value is 1.
 * */
#define IFX_BEMFSIGCONV_SCC_WUOR_SECTOR1 (4)

/**
 * Value of the sector change counter at which the rotor is in the last sector of the one rotation which is used for
 * the initial speed measurement.
 */
#define IFX_BEMFSIGCONV_SCC_WUOR_SECTOR6 (IFX_BEMFSIGCONV_SCC_WUOR_SECTOR1 + 5)

/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Ifx_Math_BEMFSigConverter_F16_Param Ifx_Math_BEMFSigConverter_F16_g_defaultParam =
    {
        .baseElecSpeed_rpus          = {
            .value = 31316,
            .qFormat = Ifx_Math_FractQFormat_q26
        },
        .permanentMagnetFluxQ15      = 24019,
        .standstillThresholdSpeedQ15 = 0,
        .bemfSamplingTime_us         = 150,
        .stabilizationSectorChanges  = 2,
    };
/* *INDENT-ON* */
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_Math_BEMFSigConverter_F16_init(
    Ifx_Math_BEMFSigConverter_F16       *self,
    Ifx_Math_BEMFSigConverter_F16_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize self struct */
    self->angleAccumulatorQ32               = 0U;
    self->initialRotorAngle                 = 0U;
    self->executionCounterDuringOneRotation = 0;
    self->initialSpeedQ15                   = 0;
    self->speedQ15                          = 0;
    self->previousSectorNumber              = 0U;
    self->sectorChangeCounter               = 0;
    self->state                             = Ifx_Math_BEMFSigConverter_F16_State_init;
    self->enable                            = false;
    self->speedIsPositive                   = false;

    /* Init the speed init factor, based on actual sample time, required for initial speed calculation */
    Ifx_Math_BEMFSigConverter_F16_p_calcBemfSamplingTimeQ15(self);
}


void Ifx_Math_BEMFSigConverter_F16_setSamplingTime(Ifx_Math_BEMFSigConverter_F16 *self, int16_t bemfSamplingTime_us)
{
    /* Update sampling time */
    self->param->bemfSamplingTime_us = bemfSamplingTime_us;
    Ifx_Math_BEMFSigConverter_F16_p_calcBemfSamplingTimeQ15(self);
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_calcBemfSamplingTimeQ15(Ifx_Math_BEMFSigConverter_F16 *self)
{
    /* Update factor for sample counter to sample time in per unit calculation.
     * Where: 1/baseElecTime_us = baseElecSpeed_rpus in rotations per microsecond */
    self->bemfSamplingTimeQ15 = Ifx_Math_MulShR_F16(self->param->bemfSamplingTime_us,
        self->param->baseElecSpeed_rpus.value,
        (uint8_t)((uint8_t)self->param->baseElecSpeed_rpus.qFormat - (uint8_t)Ifx_Math_FractQFormat_q15));
}


void Ifx_Math_BEMFSigConverter_F16_calculateBEMFVoltageAmplitude(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15)
{
    Ifx_Math_Fract16 speedAbsQ15;

    /* Determine the absolute speed depending on the actual state */
    speedAbsQ15 = Ifx_Math_BEMFSigConverter_F16_p_amplitudeStateMachine(self, speedQ15);

    if (speedAbsQ15 > self->param->standstillThresholdSpeedQ15)
    {
        self->output.bemfVoltage.amplitude = Ifx_Math_Mul_F16(speedAbsQ15, self->param->permanentMagnetFluxQ15);
    }
    else
    {
        self->output.bemfVoltage.amplitude = Ifx_Math_Mul_F16(self->param->standstillThresholdSpeedQ15,
            self->param->permanentMagnetFluxQ15);
    }
}


void Ifx_Math_BEMFSigConverter_F16_calculateBEMFVoltageAngle(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumberRotorFlux,
    bool                           isSignalValid)
{
    Ifx_Math_BEMFSigConverter_F16_State nextState;

    if (self->state != Ifx_Math_BEMFSigConverter_F16_State_init)
    {
        /* Apply the enable input only after the init state has been executed */
        Ifx_Math_BEMFSigConverter_F16_p_applyEnable(self);
    }

    switch (self->state)
    {
        case Ifx_Math_BEMFSigConverter_F16_State_init:
            nextState = Ifx_Math_BEMFSigConverter_F16_p_stateInit();
            break;

        case Ifx_Math_BEMFSigConverter_F16_State_off:
            nextState = Ifx_Math_BEMFSigConverter_F16_p_stateOff(self);
            break;

        case Ifx_Math_BEMFSigConverter_F16_State_waitUntilOneRotation:
            nextState = Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotation(self,
                sectorNumberRotorFlux,
                isSignalValid);
            break;

        case Ifx_Math_BEMFSigConverter_F16_State_initializeAngleEstimation:
            nextState = Ifx_Math_BEMFSigConverter_F16_p_stateInitializeAngleEstimation(self,
                sectorNumberRotorFlux,
                isSignalValid);
            break;

        /* Fall-through intentionally and use the default case to handle an expected state machine state to reduce
         * memory consumption */
        default:
            nextState = Ifx_Math_BEMFSigConverter_F16_p_stateContinuousEstimation(self,
                sectorNumberRotorFlux,
                isSignalValid);
            break;
    }

    self->state = nextState;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_applyEnable(Ifx_Math_BEMFSigConverter_F16 *self)
{
    if (!self->enable)
    {
        self->state               = Ifx_Math_BEMFSigConverter_F16_State_off;
        self->sectorChangeCounter = 0;
    }
}


static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateInit(void)
{
    return Ifx_Math_BEMFSigConverter_F16_State_off;
}


static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateOff(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    Ifx_Math_BEMFSigConverter_F16_State nextState;

    if (self->enable)
    {
        Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotationEntry(self);
        nextState = Ifx_Math_BEMFSigConverter_F16_State_waitUntilOneRotation;
    }
    else
    {
        nextState = Ifx_Math_BEMFSigConverter_F16_State_off;
    }

    self->output.bemfVoltage.angle = 0U;

    return nextState;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotationEntry(Ifx_Math_BEMFSigConverter_F16 *self)
{
    self->initialRotorAngle                 = 0U;
    self->initialSpeedQ15                   = 0;
    self->executionCounterDuringOneRotation = 0;
    self->output.bemfVoltage.angle          = 0U;
}


static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotation(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid)
{
    Ifx_Math_BEMFSigConverter_F16_State nextState;

    /* Count sector changes */
    Ifx_Math_BEMFSigConverter_F16_p_countSectorChanges(self, sectorNumber, isSignalValid);

    /* Increment the execution counter for determining the time of one rotation */
    Ifx_Math_BEMFSigConverter_F16_p_incrementExecutionCounter(self);

    if (self->sectorChangeCounter > IFX_BEMFSIGCONV_SCC_WUOR_SECTOR6)
    {
        self->initialSpeedQ15 = Ifx_Math_BEMFSigConverter_F16_p_estimateInitialSpeed(self);

        /* Use the initial estimated speed to calculate the first BEMF voltage amplitude, so that the component has a
         * first valid output which can be used in a feedback loop */
        Ifx_Math_BEMFSigConverter_F16_calculateBEMFVoltageAmplitude(self, self->initialSpeedQ15);

        /* This if-condition is executed only on a sector change, so preset the accumulator for the upcoming first
         * angle estimation in the next state */
        Ifx_Math_BEMFSigConverter_F16_p_onSectorChangePresetAccumulator(self);
        nextState = Ifx_Math_BEMFSigConverter_F16_State_initializeAngleEstimation;
    }
    else
    {
        nextState = Ifx_Math_BEMFSigConverter_F16_State_waitUntilOneRotation;
    }

    return nextState;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_incrementExecutionCounter(Ifx_Math_BEMFSigConverter_F16 *self)
{
    if (self->sectorChangeCounter >= IFX_BEMFSIGCONV_SCC_WUOR_SECTOR1)
    {
        if (self->executionCounterDuringOneRotation < INT16_MAX)
        {
            self->executionCounterDuringOneRotation++;
        }
    }
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_countSectorChanges(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid)
{
    if (!isSignalValid)
    {
        self->executionCounterDuringOneRotation = 0;
        self->sectorChangeCounter               = 0;
    }
    else
    {
        /* Check for sector change */
        if (Ifx_Math_BEMFSigConverter_F16_p_isSectorChanged(self, sectorNumber))
        {
            /* Handle detected sector change */
            Ifx_Math_BEMFSigConverter_F16_p_handleSectorChange(self, sectorNumber);
        }
    }
}


static inline bool Ifx_Math_BEMFSigConverter_F16_p_isSectorChanged(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber)
{
    return sectorNumber != self->previousSectorNumber;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_handleSectorChange(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber)
{
    /* Sector change detected */
    self->sectorChangeCounter++;

    /* Store the sector number for the next iteration */
    self->previousSectorNumber = sectorNumber;
}


static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateInitializeAngleEstimation(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid)
{
    Ifx_Math_BEMFSigConverter_F16_State nextState;

    if (!isSignalValid)
    {
        Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotationEntry(self);
        nextState = Ifx_Math_BEMFSigConverter_F16_State_waitUntilOneRotation;
    }
    else
    {
        Ifx_Math_BEMFSigConverter_F16_p_estimateBemfVoltageAngle(self, self->initialSpeedQ15, sectorNumber);
        Ifx_Math_BEMFSigConverter_F16_p_countSectorChanges(self, sectorNumber, isSignalValid);

        /* Stay in this state for a few cycles so that output angle and amplitude can be propagated through the control
         * loop */
        if (self->sectorChangeCounter > (IFX_BEMFSIGCONV_SCC_WUOR_SECTOR6 + self->param->stabilizationSectorChanges))
        {
            nextState = Ifx_Math_BEMFSigConverter_F16_State_continuousEstimation;
        }
        else
        {
            nextState = Ifx_Math_BEMFSigConverter_F16_State_initializeAngleEstimation;
        }
    }

    return nextState;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_estimateBemfVoltageAngle(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15,
    uint8_t                        sectorNumber)
{
    Ifx_Math_Fract32 angleIncrementQ32;

    if (Ifx_Math_BEMFSigConverter_F16_p_isSectorChanged(self, sectorNumber))
    {
        Ifx_Math_BEMFSigConverter_F16_p_handleSectorChange(self, sectorNumber);
        Ifx_Math_BEMFSigConverter_F16_p_onSectorChangePresetAccumulator(self);
    }

    /* Calculate angle increment by rearranging the derivative: speed = dAngle/dTime */
    angleIncrementQ32 = Ifx_Math_BEMFSigConverter_F16_p_calcAngleIncrement(self, speedQ15);
    Ifx_Math_BEMFSigConverter_F16_p_accumulateAngleIncrement(self, angleIncrementQ32);
    Ifx_Math_BEMFSigConverter_F16_p_prepareBemfVoltageAngleOutput(self, angleIncrementQ32);
}


static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_p_estimateInitialSpeed(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    Ifx_Math_Fract32 effectiveExecutionCounter;

    /* Get the effective execution counter */
    effectiveExecutionCounter = Ifx_Math_BEMFSigConverter_F16_p_calcEffectiveExecutionCounter(
        self->executionCounterDuringOneRotation);

    /* Calculate the initial speed */
    Ifx_Math_Fract16 initialSpeedQ15 = Ifx_Math_BEMFSigConverter_F16_p_calcInitialSpeed(effectiveExecutionCounter,
        self->bemfSamplingTimeQ15);

    if (!self->speedIsPositive)
    {
        initialSpeedQ15 = Ifx_Math_Neg_F16(initialSpeedQ15);
    }

    return initialSpeedQ15;
}


static inline Ifx_Math_Fract32 Ifx_Math_BEMFSigConverter_F16_p_calcEffectiveExecutionCounter(int16_t executionCounter)
{
    Ifx_Math_Fract32 effectiveExecutionCounter;

    if (executionCounter > IFX_MATH_BEMFSIGCONV_F16_EXECUTION_COUNTER_MIN)
    {
        effectiveExecutionCounter = (Ifx_Math_Fract32)executionCounter;
    }
    else
    {
        effectiveExecutionCounter = (Ifx_Math_Fract32)IFX_MATH_BEMFSIGCONV_F16_EXECUTION_COUNTER_MIN;
    }

    return effectiveExecutionCounter;
}


static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_p_calcInitialSpeed(
    Ifx_Math_Fract32 effectiveExecutionCounter,
    Ifx_Math_Fract16 bemfSamplingTimeQ15)
{
    /* After one rotation the time it took is calculated in per unit, based on base time, and divided by 2*pi for the
     * following speed calculation. */
    Ifx_Math_Fract32       timePerRotationQ15 = effectiveExecutionCounter * (Ifx_Math_Fract32)bemfSamplingTimeQ15;

    /* Calculation must not be protected against division by zero because timePerRotationQ15 can never be zero, as both
     * the sampling time as well as the execution counter are >0. */
    const Ifx_Math_Fract32 oneQ30          =
        (Ifx_Math_Fract32)(((uint32_t)1U) << (uint32_t)Ifx_Math_FractQFormat_q30);
    Ifx_Math_Fract16       initialSpeedQ15 = (Ifx_Math_Fract16)Ifx_Math_Sat_F16_F32(oneQ30 / timePerRotationQ15);

    return initialSpeedQ15;
}


static inline uint32_t Ifx_Math_BEMFSigConverter_F16_p_calcBemfVoltageAngleFromSector(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    /* The previous sector number (typically coming from the bemfComparators component) is assumed to map the rotor
     * angle, for example 0 DEG...60 DEG is mapped to sector 0. This corresponds to the BEMF voltage angle of
     * 90 DEG...150 DEG. Therefore the actual BEMF voltage angle can be calculated by multiplying the previous sector
     * with 60 DEG and adding 120 DEG plus/minus 30 DEG depending on the rotational direction. */
    const uint32_t angle120DegQ32 = IFX_MATH_2PI_BY_3;
    uint32_t       angleQ32       = ((uint32_t)self->previousSectorNumber) * IFX_MATH_PI_BY_3;
    angleQ32 = angleQ32 + angle120DegQ32;

    /* Compensate angle error, dependent on speed direction */
    angleQ32 += Ifx_Math_BEMFSigConverter_F16_p_calcAngleRotationDirOffset(self->speedIsPositive);

    return angleQ32;
}


static inline uint32_t Ifx_Math_BEMFSigConverter_F16_p_calcAngleRotationDirOffset(bool speedIsPositive)
{
    const uint32_t angle30DegQ32 = IFX_MATH_PI_BY_6;
    const uint32_t angle60DegQ32 = IFX_MATH_PI_BY_3;

    /* Subtract 30 DEG from angle in positive direction or add 30 DEG in negative direction.
     * Using following equation in positive direction: -30 DEG = 30 DEG - 60 DEG = 330 DEG. */

    /* polyspace +1 MISRA-C3:D4.1 [Justified:Low] "Angle calculations are allowed to overflow/wrap around." */
    return angle30DegQ32 - (uint32_t)(speedIsPositive) * angle60DegQ32;
}


static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateContinuousEstimation(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid)
{
    Ifx_Math_BEMFSigConverter_F16_State nextState;

    if (!isSignalValid)
    {
        Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotationEntry(self);
        nextState = Ifx_Math_BEMFSigConverter_F16_State_waitUntilOneRotation;
    }
    else
    {
        Ifx_Math_BEMFSigConverter_F16_p_estimateBemfVoltageAngle(self, self->speedQ15, sectorNumber);
        nextState = Ifx_Math_BEMFSigConverter_F16_State_continuousEstimation;
    }

    return nextState;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_accumulateAngleIncrement(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract32               angleIncrementQ32)
{
    /* Accumulate deltaAngle over time to extrapolate voltage angle between two sector borders */
    int32_t tmp;
    tmp                       = (int32_t)self->angleAccumulatorQ32 + angleIncrementQ32;
    self->angleAccumulatorQ32 = (uint32_t)tmp;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_prepareBemfVoltageAngleOutput(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract32               angleIncrementQ32)
{
    /* Assuming the estimated angle is exactly the actual BEMF voltage angle, precalculate the angle for the next
     * execution, so that it has the same time stamp as modulator actual voltage output */
    int32_t tmp;
    tmp                            = (int32_t)self->angleAccumulatorQ32 + angleIncrementQ32;
    self->output.bemfVoltage.angle = (uint32_t)tmp;
}


static inline void Ifx_Math_BEMFSigConverter_F16_p_onSectorChangePresetAccumulator(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    /* On sector change, the angle accumulator is preset */
    self->angleAccumulatorQ32 = Ifx_Math_BEMFSigConverter_F16_p_calcBemfVoltageAngleFromSector(self);
}


static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_p_amplitudeStateMachine(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15)
{
    Ifx_Math_Fract16 actualSpeedQ15;

    if (self->state == Ifx_Math_BEMFSigConverter_F16_State_continuousEstimation)
    {
        actualSpeedQ15 = speedQ15;
    }
    else
    {
        actualSpeedQ15 = self->initialSpeedQ15;
    }

    self->speedQ15 = actualSpeedQ15;

    return Ifx_Math_AbsSat_F16(actualSpeedQ15);
}


static inline Ifx_Math_Fract32 Ifx_Math_BEMFSigConverter_F16_p_calcAngleIncrement(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15)
{
    /* speed = deltaAngle / deltaTime --> deltaAngle = speed * deltaTime.
     * Where angle result is in Q32 format: (2^15*2^15*2^2)=2^32. */
    return Ifx_Math_MulShL_F32_F16F16(speedQ15, self->bemfSamplingTimeQ15, 2);
}
