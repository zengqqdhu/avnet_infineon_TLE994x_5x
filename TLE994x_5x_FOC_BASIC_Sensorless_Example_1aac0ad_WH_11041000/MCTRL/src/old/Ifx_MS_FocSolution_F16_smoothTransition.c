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
#include "Ifx_MS_FocSolution_F16_smoothTransition.h"

#include "Ifx_MS_FocSolution_F16_Cfg.h"
#include "Ifx_MS_FocSolution_F16_speedControl.h"
#include "Ifx_MS_FocSolution_F16_types.h"

/* C library */
#include "stddef.h"

/* Math library includes */
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Clarke.h"
#include "Ifx_Math_Park.h"
#include "Ifx_Math_PolarToCart.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Macro to saturate the value with wrapping */
#define IFX_MS_FOCSOLUTION_F16_2MAX  (-2 * IFX_MATH_FRACT16_MIN)

/* Represents -PI in signed 16-bit */
#define IFX_MS_FOCSOLUTION_F16_PINEG (IFX_MATH_FRACT16_MIN + 1)

/* 30 degrees in Q32 */
#define IFX_MS_FOCSOLUTION_F16_PIBY6 (IFX_MATH_PI_INDEX / 6U)

/* 90 degrees in Q32 */
#define IFX_MS_FOCSOLUTION_F16_PIBY2 (IFX_MATH_PI_INDEX / 2U)

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)
/* Implements the transition from transitionUp to closedLoop. Sets the q current command by calling currentQRef, sets
 * the Acceleration Limit ramp up/down rates to closed loop and returns the next state closedLoop. */
static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateTransitUpExit(Ifx_MS_FocSolution_F16* self,
                                                                                           Ifx_Math_Fract16
                                                                                           estimatedSpeedQ15,
                                                                                           Ifx_Math_CmpFract16
                                                                                           currentsDqRef);

/* *INDENT-OFF* */
/* Implement the check for the transition between open and closed loop. As long as the conditions are not fulfilled
 * either ramp down the Q current by calling decreaseQCurrent or set the dqCommand directly in case the direct interface
 * is enabled.
 * Conditions for the transition:
 *  - the angle error returned by private function angleError is smaller than the transition angle tolerance, OR
 *  - the maximum transition time has elapsed
 * Return true if at least one of the conditions is true, and additionally set the integral previous value of the speed
 * pi controller to the last reached ref. q current to improve the transient response in closed loop. */
static inline bool Ifx_MS_FocSolution_F16_angleMergeCheck(Ifx_MS_FocSolution_F16          * self,
                                                          Ifx_MDA_IToFController_F16_Output iToFOutput,
                                                          Ifx_Math_CmpFract16               currentsDqRef);

/* Calculate and return the angle error by subtracting the output of the Flux Estimator (estimated angle) from the
 * output of the IToF Controller (reference angle) and wrapping the result within -pi and pi */
static inline Ifx_Math_Fract32 Ifx_MS_FocSolution_F16_angleError(Ifx_MS_FocSolution_F16          * self,
                                                                 Ifx_MDA_IToFController_F16_Output iToFOutput);

/* Increase the amplitude of the reference Q current when transitioning/ramping down. This API calculates the difference
 * between the last ref. Q current and the IToF ref. Q current and uses the transition counter to calculate a slope to
 * set the Q current command to. In case of a positive rate limited speed, the Q current command ramps to the positive
 * IToF ref. Q current, and in case of a negative rate limited speed, the Q current command ramps to the
 * negative IToF ref. Q current. */
static inline void Ifx_MS_FocSolution_F16_increaseQCurrent(Ifx_MS_FocSolution_F16                * self,
                                                           Ifx_MDA_IToFController_F16_Output const iToFOutput,
                                                           Ifx_Math_Fract16 const
                                                           transitionCounterQ15);

/* Decrease the amplitude of the reference Q current when transitioning up. This API increments the transition counter,
 * calculates a slope based on the transition time and then decreases the amplitude of the imaginary ref. current by
 * that slope. In case of a positive rate limited speed the ramp starts at the positive IToF ref. Q current, and in case
 * of a negative rate limited speed at the negative IToF ref. Q current. */
static inline void Ifx_MS_FocSolution_F16_decreaseQCurrent(Ifx_MS_FocSolution_F16                * self,
                                                           Ifx_MDA_IToFController_F16_Output const iToFOutput);

/* Decrease the amplitude of the reference D current when transitioning/ramping down. It linearily decreases the actual
 * D current based on the transitionCounter, the input reference D current and the transition down target D current.
 * This function expects a positive reference D current as well as a positive transition down target D current. */
static inline void Ifx_MS_FocSolution_F16_decreaseDCurrent(Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16 const
                                                           currentDRefQ15, Ifx_Math_Fract16 const
                                                           transitionCounterQ15);
#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
/* *INDENT-ON* */
/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)
Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateTransitUp(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput,
    Ifx_Math_CmpFract16               currentsDqRef)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState;

    /* Run smooth transition */
    bool                            mergeAngle;
    mergeAngle = Ifx_MS_FocSolution_F16_angleMergeCheck(self, iToFOutput, currentsDqRef);

    if (mergeAngle == true)
    {
        nextSubState = Ifx_MS_FocSolution_F16_subStateTransitUpExit(self,
            self->p_output.estimatedSpeedQ15,
            currentsDqRef);
    }
    else
    {
        nextSubState = Ifx_MS_FocSolution_F16_SubState_transitionUp;
    }

    return nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateTransitUpExit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedQ15,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(&(self->speedControl.speedPreControl), self->rateLimitInSpeedQ15);

    /* Calculate d and q reference currents */
    self->dqCommand = Ifx_MS_FocSolution_F16_generateRefCurrents(self, estimatedSpeedQ15, currentsDqRef);

    /* Set closed loop ramp up/down rates  */
    Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit),
        self->param->speedRampUpRateClosedLoopQ30);
    Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit),
        self->param->speedRampDownRateClosedLoopQ30);

    /* Go to closed loop */
    return Ifx_MS_FocSolution_F16_SubState_closedLoop;
}


static inline bool Ifx_MS_FocSolution_F16_angleMergeCheck(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput,
    Ifx_Math_CmpFract16               currentsDqRef)
{
    /* Angle merge indication */
    bool    mergeAngle = false;

    /* Angle error between iToF and flux estimator */
    int32_t angleError = Ifx_MS_FocSolution_F16_angleError(self, iToFOutput);

    /* Check angle error minimum value and transition time */
    if ((Ifx_Math_Abs_F32(angleError) < self->param->transitionAngleTolerance)
        || (self->p_transitionCounter_cycles >= self->param->transitionTimeLimit_cycles - 1))
    {
        /* Set the integrator state of the speed PI controller to the torque calculated from the last reached reference
         * current */
        Ifx_Math_Fract16 refTorque = Ifx_MDA_RefCurrentGen_F16_calcLimitedTorque(&(self->refCurrentGen),
            self->dqCommand);
        Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), refTorque);

        /* Set angle merge flag to true */
        mergeAngle = true;
    }

    /* Decrease ref. q current amplitude */
    else
    {
        /* Check if the direct current interface is enabled or disabled */
        if (self->p_enableDirectInterface == true)
        {
            self->dqCommand = currentsDqRef;
        }
        else
        {
            Ifx_MS_FocSolution_F16_decreaseQCurrent(self, iToFOutput);
        }
    }

    return mergeAngle;
}


static inline int32_t Ifx_MS_FocSolution_F16_angleError(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput)
{
    /* Get flux estimator output */
    Ifx_MDA_FluxEstimator_F16_Output fluxEstimatorOutput;
    Ifx_MDA_FluxEstimator_F16_getOutput(&(self->fluxEstimator), &fluxEstimatorOutput);

    /* iToF angle in uint16_t */
    uint16_t                         refAngle = (uint16_t)(iToFOutput.currentVecAngle_rad >> 16);

    /* FE angle in uint16_t */
    uint16_t                         estAngle = (uint16_t)(fluxEstimatorOutput.anglePLL >> 16);

    /* Angle error in int32_t */
    int32_t                          angleErr = (int32_t)refAngle - (int32_t)estAngle;

    /* Angle overflowed */
    int32_t                          outputAngle;

    /* Check if error > pi */
    if (angleErr > IFX_MATH_FRACT16_MAX)
    {
        outputAngle = Ifx_Math_Sub_F32(angleErr, IFX_MS_FOCSOLUTION_F16_2MAX);
    }

    /* Check if error < -pi */
    else if (angleErr < IFX_MS_FOCSOLUTION_F16_PINEG)
    {
        /* -1 is due to the asymmetry of the range on the negative (-32768) and positive (32767) limits */
        outputAngle = (Ifx_Math_Add_F32(angleErr, IFX_MS_FOCSOLUTION_F16_2MAX) - 1);
    }
    else
    {
        /* No wrapping needed, return the input */
        outputAngle = angleErr;
    }

    return outputAngle;
}


void Ifx_MS_FocSolution_F16_smoothTransitionDownCalc(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedAbsQ15)
{
    /* Calculate the rate of the target d current based on the absolute estimated speed. The rate increases from 0.0 to
     * 1.0 as the speed decreases from the mid point between transitionSpeedUp and transitionSpeedDown
     * (transitionSpeedMid) to transitionSpeedDown. */
    Ifx_Math_Fract16 speedDifferenceQ15 = self->transitionSpeedMidQ15 - estimatedSpeedAbsQ15;
    Ifx_Math_Fract16 rate               = Ifx_Math_DivSat_F16(speedDifferenceQ15,
        self->smoothTransition.p_transitionSpeedBandHalfQ15);

    /* Calculate Id */
    self->dqCommand.real = Ifx_Math_Mul_F16(rate, self->smoothTransition.p_transitionDownTargetDCurrentQ15);
}


Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateTransitDown(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput,
    Ifx_Math_CmpFract16               currentsDqRef)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState;

    /* Calculate the slope of the transition down based on the elapsed transition cycles */
    Ifx_Math_Fract16                transitionCounterQ15 = Ifx_Math_MulShR_F16(
        (Ifx_Math_Fract16)self->p_transitionCounter_cycles,
        self->smoothTransition.p_transitionDeltaQ15,
        0U);

    if (self->p_transitionCounter_cycles < (self->param->transitionTimeLimit_cycles - 1U))
    {
        /* Increase amplitude of ref. Q current */
        Ifx_MS_FocSolution_F16_increaseQCurrent(self, iToFOutput, transitionCounterQ15);

        /* Decrease amplitude of ref. D current */
        Ifx_MS_FocSolution_F16_decreaseDCurrent(self, currentsDqRef.real, transitionCounterQ15);

        /* Increment transition counter */
        self->p_transitionCounter_cycles = self->p_transitionCounter_cycles + 1U;

        /* Stay in transition down */
        nextSubState = Ifx_MS_FocSolution_F16_SubState_transitionDown;
    }
    else
    {
        /* Store last ref. q current to check for addition of PI */
        self->p_previousQCommand = self->dqCommand.imag;

        /* Go to open loop */
        nextSubState = Ifx_MS_FocSolution_F16_SubState_openLoop;
    }

    return nextSubState;
}


static inline void Ifx_MS_FocSolution_F16_increaseQCurrent(
    Ifx_MS_FocSolution_F16                 *self,
    Ifx_MDA_IToFController_F16_Output const iToFOutput,
    Ifx_Math_Fract16 const                  transitionCounterQ15)
{
    /* Increase amplitude of positive imaginary ref. current at slope defined */
    if (self->rateLimitInSpeedQ15 >= 0)
    {
        /* Store delta between iToF q current and last ref. q current from PI based on sign ref. speed */
        Ifx_Math_Fract16 currDeltaQ15 = Ifx_Math_SubSat_F16(iToFOutput.refCurrent.imag, self->p_previousQCommand);

        /* Increase amplitude of ref. q current */
        self->dqCommand.imag =
            Ifx_Math_AddSat_F16(self->p_previousQCommand, Ifx_Math_Mul_F16(transitionCounterQ15, currDeltaQ15));
    }

    /* Increase amplitude of negative imaginary ref. current at slope defined */
    else
    {
        /* Store delta between iToF q current and last ref. q current from PI based on sign ref. speed */
        Ifx_Math_Fract16 currDeltaQ15 = Ifx_Math_AddSat_F16(iToFOutput.refCurrent.imag, self->p_previousQCommand);

        /* Increase amplitude of ref. q current */
        self->dqCommand.imag =
            Ifx_Math_SubSat_F16(self->p_previousQCommand, Ifx_Math_Mul_F16(transitionCounterQ15, currDeltaQ15));
    }
}


static inline void Ifx_MS_FocSolution_F16_decreaseQCurrent(
    Ifx_MS_FocSolution_F16                 *self,
    Ifx_MDA_IToFController_F16_Output const iToFOutput)
{
    /* Increment transition counter */
    self->p_transitionCounter_cycles = self->p_transitionCounter_cycles + 1u;

    /* Slope to increase or decrease the currents */
    Ifx_Math_Fract16 slope =
        Ifx_Math_DivShLSat_F16((Ifx_Math_Fract16)self->p_transitionCounter_cycles,
            (Ifx_Math_Fract16)self->param->transitionTimeLimit_cycles,
            15U);

    /* Decrease amplitude of positive imaginary ref. current at slope defined */
    if (self->rateLimitInSpeedQ15 >= 0)
    {
        self->dqCommand.imag =
            Ifx_Math_SubSat_F16(iToFOutput.refCurrent.imag, Ifx_Math_Mul_F16(slope, iToFOutput.refCurrent.imag));
    }

    /* Decrease amplitude of negative imaginary ref. current at slope defined */
    else
    {
        self->dqCommand.imag = Ifx_Math_SubSat_F16(Ifx_Math_Mul_F16(slope, iToFOutput.refCurrent.imag),
            iToFOutput.refCurrent.imag);
    }
}


static inline void Ifx_MS_FocSolution_F16_decreaseDCurrent(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16 const  currentDRefQ15,
    Ifx_Math_Fract16 const  transitionCounterQ15)
{
    /* Calculate difference between target D current during transition down and reference D current */
    Ifx_Math_Fract16 currentDDiffQ15 = Ifx_Math_Sub_F16(self->smoothTransition.p_transitionDownTargetDCurrentQ15,
        currentDRefQ15);

    /* Decrease Id from the target Id current for transition down to the input d command */
    self->dqCommand.real = Ifx_Math_Sub_F16(self->smoothTransition.p_transitionDownTargetDCurrentQ15,
        Ifx_Math_Mul_F16(transitionCounterQ15, currentDDiffQ15));
}


#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
