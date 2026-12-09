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

#include "Ifx_MS_SimpleAsFOC.h"
#include "Ifx_MS_SimpleAsFOC_Cfg.h"

/* C library */
#include "stddef.h"
// /* Motor control library */
// #include "Ifx_MDA_CurrentWaveAnalysis_F16.h"
#include "Ifx_Math_CurrentReconstruction.h"
#include "Ifx_Math_Clarke.h"
#include "Ifx_Math_InvClarke.h"
#include "Ifx_MDA_FluxEstimator_F16.h"
#include "Ifx_MDA_FocController_F16.h"
#include "PowerLimitation.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Park.h"
#include "Ifx_Math_InvPark.h"
#include "Ifx_Math_PolarToCart.h"
#include "Ifx_Math_Abs.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_Sin.h"
#include "Ifx_Math_Cos.h"
#include "Ifx_Math_Utility_F16.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/**
 * Enumeration for MC states.
 */
enum
{
    MC_STATE_INIT,        /* init */
    MC_STATE_STOP,        /* stop */
    MC_STATE_PREPARE_RUN, /* prepare run (ADC offset measurement) */
    MC_STATE_RUN_I2F,     /* i2f */
    MC_STATE_RUN_FOC,     /* foc */
    MC_STATE_ERROR,       /* error */
    MC_STATE_MAX_VALUE,   /* Shall always be the last value. */
};

#define TWO_THIRDS 21845
#define FOC_OBSERVER_TRACKING_SAMPLES 8U
#define FOC_OBSERVER_WAIT_SAMPLES 250U
#define FOC_REVERSE_SPEED_SAMPLES 3U
#define FOC_HANDOVER_MIN_COS_Q15 16384
/* 90% of 1/sqrt(3) leaves pulse-width margin for the 20 kHz PWM dead time
 * and single-shunt sampling shifts, which can otherwise run into the rails. */
#define FOC_MAX_VOLTAGE_TO_VDC_Q15 17026
/* About 1 N*m/s in either direction at the configured 2 ms speed-loop period. */
#define FOC_TORQUE_STEP_Q15 64

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/* state handler prototypes */
/* entry */
static void Ifx_MS_SimpleAsFOC_initEntry(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_initTransition(Ifx_MS_SimpleAsFOC *self);

/* off */
static void Ifx_MS_SimpleAsFOC_OffEntry(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_OffTransition(Ifx_MS_SimpleAsFOC *self);

/* prepare run */
static void Ifx_MS_SimpleAsFOC_PrepareRunEntry(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_PrepareRunTransition(Ifx_MS_SimpleAsFOC *self);

/* i2f */
static void Ifx_MS_SimpleAsFOC_I2fEntry(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_I2fDo(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_I2fTransition(Ifx_MS_SimpleAsFOC *self);

/* foc */
static void Ifx_MS_SimpleAsFOC_FOCDo(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_FOCTransition(Ifx_MS_SimpleAsFOC *self);

/* error */
static void Ifx_MS_SimpleAsFOC_ErrorEntry(Ifx_MS_SimpleAsFOC *self);
static void Ifx_MS_SimpleAsFOC_ErrorTransition(Ifx_MS_SimpleAsFOC *self);

/* other prototypes */
static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_p_calcNormalizedReferenceSpeed(Ifx_MS_SimpleAsFOC *self);
static void             Ifx_MS_SimpleAsFOC_limitSpeed(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_Fract16    speedQ15);
static void             Ifx_MS_SimpleAsFOC_initSpeedAccelerationLimiters(Ifx_MS_SimpleAsFOC *self);
static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_calcRefTorque(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_Fract16    estimatedSpeedQ15);
static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_executeSpeedPi(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_Fract16    estimatedSpeedQ15);
static Ifx_MDA_RefCurrentGen_F16_Output Ifx_MS_SimpleAsFOC_executeRefCurrentGen(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_Fract16    refTorque,
    Ifx_Math_Fract16    estimatedSpeedQ15);
static Ifx_Math_Pi_F16_AntiWindupCtrl Ifx_MS_SimpleAsFOC_getTorqueSatStatus(
    Ifx_Math_Fract16 refTorque,
    Ifx_Math_Fract16 limitedRefTorque);
static void             Ifx_MS_SimpleAsFOC_initSpeedPi(Ifx_MS_SimpleAsFOC *self);
static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_calcDcInputCurrent(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_CmpFract16 dqVoltages,
    Ifx_Math_CmpFract16 dqCurrents,
    Ifx_Math_Fract16    dcLinkVoltage);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
static const t_stm_func_pointer v_msm__state_entry[MC_STATE_MAX_VALUE] = {
    (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_initEntry, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_OffEntry,
    (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_PrepareRunEntry, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_I2fEntry,
    f_stm_default_state_handler, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_ErrorEntry
};
static const t_stm_func_pointer v_msm__state_do[MC_STATE_MAX_VALUE] = {
    f_stm_default_state_handler, f_stm_default_state_handler, f_stm_default_state_handler,
    (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_I2fDo, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_FOCDo,
    f_stm_default_state_handler
};
static const t_stm_func_pointer v_msm__state_transition[MC_STATE_MAX_VALUE] = {
    (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_initTransition, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_OffTransition,
    (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_PrepareRunTransition, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_I2fTransition,
    (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_FOCTransition, (t_stm_func_pointer)Ifx_MS_SimpleAsFOC_ErrorTransition
};
static const t_stm_func_pointer v_msm__state_exit[MC_STATE_MAX_VALUE] = {
    f_stm_default_state_handler, f_stm_default_state_handler, f_stm_default_state_handler,
    f_stm_default_state_handler, f_stm_default_state_handler, f_stm_default_state_handler
};

/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
static inline Ifx_Math_3PhaseFract16 Ifx_MS_SimpleAsFOC_measureAndReconstruct(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_Math_3PhaseFract16 currentsUVW;

    /* get measurements from mha*/
    currentMeasurements    currents = Ifx_MHA_getCurrentMeasurements(self->mha);

#if (IFX_MHA_CURRENT_TRIGGER_TIMES == IFX_MHA_CURRENT_TWO_TRIGGER_POINTS)

    /* Current Clark transformation (UVW to alpha-beta) */
    currentsUVW = Ifx_Math_CurrentReconstruction_F16(self->p_previousCurrentReconstructionInfo, currents.measurement);

#elif (IFX_MHA_CURRENT_TRIGGER_TIMES == IFX_MHA_CURRENT_THREE_TRIGGER_POINTS)
    //TODO: Implement the case for IFX_MHA_CURRENT_TRIGGER_TIMES ==3
    currentsUVW = currents
#endif

    return currentsUVW;
}


static void Ifx_MS_SimpleAsFOC_calculateReferenceSpeed(Ifx_MS_SimpleAsFOC *self, bool openLoop)
{
    Ifx_Math_Fract16 referenceSpeedQ15;

    if (self->controlInput.enable == true)
    {
        referenceSpeedQ15 = Ifx_MS_SimpleAsFOC_p_calcNormalizedReferenceSpeed(self);
        if (openLoop)
        {
            /* Hold just past the switching threshold while the observer settles. */
            Ifx_Math_Fract16 handoverSpeed = Ifx_Math_Sat_F16_F32((int32_t)self->param->transitionSpeedUpQ15 + 1);
            referenceSpeedQ15 = Ifx_Math_Max_F16(-handoverSpeed,
                Ifx_Math_Min_F16(referenceSpeedQ15, handoverSpeed));
        }
    }
    else
    {
        /* setting internal reference speed to 0 to ramp down when enable==false */
        referenceSpeedQ15 = 0;
    }

    /* Perform speed and acceleration limit */
    Ifx_MS_SimpleAsFOC_limitSpeed(self, referenceSpeedQ15);
}


/* ------------------------- state init ---------------------- */
static void Ifx_MS_SimpleAsFOC_initEntry(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_MDA_FluxEstimator_F16_init(&(self->fluxEstimator), self->paramComposition->fluxEstimatorParam);
    Ifx_MDA_SpeedEstimator_F16_init(&(self->speedEstimator), self->paramComposition->speedEstimatorParam);
    Ifx_MDA_FocController_F16_init(&(self->focController), self->paramComposition->focControllerParam);
    Ifx_MDA_IToFController_F16_init(&(self->iToF), self->paramComposition->iToFControllerParam);
    Ifx_MDA_IToFController_F16_setReferenceCurrentReal(&(self->iToF), self->param->startUpCurrentQ15);
    Ifx_MDA_RefCurrentGen_F16_init(&(self->refCurrentGen), self->paramComposition->refCurrentGenParam);
    Ifx_MS_SimpleAsFOC_initSpeedAccelerationLimiters(self);
    PowerLimitation_init(&(self->powerLimitation), self->paramComposition->powerLimitationParam);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->torqueLimit), self->param->refTorqueUpperLimitQ15);
    Ifx_Math_Limit_F16_setLowerLimit(&(self->torqueLimit), self->param->refTorqueLowerLimitQ15);
    Modulator_init(&(self->modulator), self->paramComposition->modulatorParam);

    /* Initialize speed PI controller */
    Ifx_MS_SimpleAsFOC_initSpeedPi(self);
}


static void Ifx_MS_SimpleAsFOC_initTransition(Ifx_MS_SimpleAsFOC *self)
{
    (void)self;
    f_stm_set_new_state(&(self->state_machine), MC_STATE_STOP);
}


/* ------------------------- state init ---------------------- */
/* ------------------------- state off ---------------------- */
static void Ifx_MS_SimpleAsFOC_OffEntry(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_MHA_setBridgeDriverMode(self->mha, BDRV_MODE_OFF);
    Ifx_MS_SimpleAsFOC_initSpeedAccelerationLimiters(self);
    self->rateLimitInSpeedQ15 = 0;
}


static void Ifx_MS_SimpleAsFOC_OffTransition(Ifx_MS_SimpleAsFOC *self)
{
    if (self->errorState == MC_ERRSTATE_ERROR_OCCURRED)
    {
        f_stm_set_new_state(&(self->state_machine), MC_STATE_ERROR);
    }
    else if (self->controlInput.enable)
    {
        f_stm_set_new_state(&(self->state_machine), MC_STATE_PREPARE_RUN);
    }
}


/* ------------------------- state off ---------------------- */
/* --------------------- state prepare run ------------------ */
static void Ifx_MS_SimpleAsFOC_PrepareRunEntry(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_MHA_startADCCalibration(self->mha);
}


static void Ifx_MS_SimpleAsFOC_PrepareRunTransition(Ifx_MS_SimpleAsFOC *self)
{
    if (self->errorState == MC_ERRSTATE_ERROR_OCCURRED)
    {
        f_stm_set_new_state(&(self->state_machine), MC_STATE_ERROR);
    }
    else if (Ifx_MHA_isADCCalibrationDone(self->mha))
    {
        Ifx_MHA_setBridgeDriverMode(self->mha, BDRV_MODE_ON);
        f_stm_set_new_state(&(self->state_machine), MC_STATE_RUN_I2F);
    }
}


/* --------------------- state prepare run ------------------ */
/* ------------------------- state i2f ---------------------- */
static void Ifx_MS_SimpleAsFOC_I2fEntry(Ifx_MS_SimpleAsFOC *self)
{
    self->observerTrackingSamples = 0U;
    self->observerWaitSamples = 0U;

    switch (self->state_machine.pri_last_state)
    {
        case MC_STATE_RUN_FOC:
            /* init from rotating system */
            break;

        default:
            /* init from stopped system */
            break;
    }

    //ToDo: reset I2F controller
    //ToDo: reset accel limiter
}


static SinCos Ifx_MS_SimpleAsFOC_updateObserverSpeed(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_MDA_FluxEstimator_F16_Output fluxEstimatorOutput;
    Ifx_MDA_SpeedEstimator_F16_Output speedEstimatorOutput;
    /* PendSV can publish a new flux vector between the two component reads. */
    uint32_t interruptMask = __get_PRIMASK();
    __disable_irq();
    Ifx_MDA_FluxEstimator_F16_getOutput(&self->fluxEstimator, &fluxEstimatorOutput);
    __set_PRIMASK(interruptMask);

    Ifx_MDA_SpeedEstimator_F16_execute(&self->speedEstimator, fluxEstimatorOutput.sinCos);
    Ifx_MDA_SpeedEstimator_F16_getOutput(&(self->speedEstimator), &speedEstimatorOutput);
    self->estimatedSpeed = speedEstimatorOutput.estimatedSpeed;
    return fluxEstimatorOutput.sinCos;
}


static void Ifx_MS_SimpleAsFOC_I2fDo(Ifx_MS_SimpleAsFOC *self)
{
    SinCos fluxAngle = Ifx_MS_SimpleAsFOC_updateObserverSpeed(self);
    Ifx_MS_SimpleAsFOC_calculateReferenceSpeed(self, true);

    /* Check speed agreement and alignment of the open-loop and flux vectors. */
    int32_t rampSpeed = self->rateLimitInSpeedQ15;
    int32_t rampMagnitude = Ifx_Math_Abs_F32(rampSpeed);
    int32_t speedError = Ifx_Math_Abs_F32(rampSpeed - self->estimatedSpeed);
    uint32_t interruptMask = __get_PRIMASK();
    __disable_irq();
    SinCos openLoopAngle = self->sinCos;
    __set_PRIMASK(interruptMask);
    int32_t angleCos = (int32_t)Ifx_Math_Mul_F16(openLoopAngle.cos, fluxAngle.cos) +
                       Ifx_Math_Mul_F16(openLoopAngle.sin, fluxAngle.sin);
    if ((rampMagnitude > (self->param->transitionSpeedUpQ15 / 2)) &&
        (speedError * 4 <= rampMagnitude) && (angleCos >= FOC_HANDOVER_MIN_COS_Q15))
    {
        if (self->observerTrackingSamples < FOC_OBSERVER_TRACKING_SAMPLES)
        {
            self->observerTrackingSamples++;
        }
    }
    else
    {
        self->observerTrackingSamples = 0U;
    }
    //ToDo: add functionality from function Ifx_MS_FocSolution_F16_subStateOpenLoop
}


static void Ifx_MS_SimpleAsFOC_I2fTransition(Ifx_MS_SimpleAsFOC *self)
{
    if (self->errorState == MC_ERRSTATE_ERROR_OCCURRED)
    {
        f_stm_set_new_state(&(self->state_machine), MC_STATE_ERROR);
    }
    else if (!self->controlInput.enable
             && (self->rateLimitInSpeedQ15 == 0))
    {
        f_stm_set_new_state(&(self->state_machine), MC_STATE_STOP);
    }
    else if (self->controlInput.enable &&
             (Ifx_Math_Abs_F16(self->rateLimitInSpeedQ15) > self->param->transitionSpeedUpQ15))
    {
        if (self->observerTrackingSamples < FOC_OBSERVER_TRACKING_SAMPLES)
        {
            if (++self->observerWaitSamples >= FOC_OBSERVER_WAIT_SAMPLES)
            {
                self->closedLoopDirectionRejected = true;
                Ifx_MHA_setBridgeDriverMode(self->mha, BDRV_MODE_OFF);
                f_stm_set_new_state(&(self->state_machine), MC_STATE_ERROR);
            }
            return;
        }

        /* Express the existing open-loop current vector in the incoming flux frame. */
        Ifx_MDA_FluxEstimator_F16_Output fluxOutput;
        Ifx_MDA_IToFController_F16_Output i2fOutput;
        uint32_t interruptMask = __get_PRIMASK();
        __disable_irq();
        SinCos openLoopAngle = self->sinCos;
        Ifx_MDA_FluxEstimator_F16_getOutput(&self->fluxEstimator, &fluxOutput);
        Ifx_MDA_IToFController_F16_getOutput(&self->iToF, &i2fOutput);
        __set_PRIMASK(interruptMask);
        Ifx_Math_CmpFract16 currentAlphaBeta = Ifx_Math_InvPark_F16(i2fOutput.refCurrent, openLoopAngle);
        Ifx_Math_CmpFract16 transitionCurrent = Ifx_Math_Park_F16(currentAlphaBeta, fluxOutput.sinCos);
        Ifx_Math_Fract16 transitionTorque = Ifx_MDA_RefCurrentGen_F16_calcLimitedTorque(
            &self->refCurrentGen, transitionCurrent);
        transitionTorque = Ifx_Math_Limit_F16_execute(&self->torqueLimit, transitionTorque);
        Ifx_Math_Pi_F16_setIntegPreviousValue(&self->speedPi, transitionTorque);
        self->antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_no;
        self->referenceTorque = transitionTorque;
        self->reverseSpeedSamples = 0U;

        __disable_irq();
        self->dqCommand = transitionCurrent;

        /* switch state */
        f_stm_set_new_state(&(self->state_machine), MC_STATE_RUN_FOC);
        __set_PRIMASK(interruptMask);
        // Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(&(self->speedControl.speedPreControl),
        // self->rateLimitInSpeedQ15);

        /* Set closed loop ramp up/down rates  */
        Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit),
            self->param->speedRampUpRateClosedLoopQ30);
        Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit),
            self->param->speedRampDownRateClosedLoopQ30);
    }
}


/* ------------------------- state i2f ---------------------- */
/* ------------------------- state FOC ---------------------- */
static void Ifx_MS_SimpleAsFOC_FOCDo(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_Math_Fract16                  torqueOutSpeedControl;
    Ifx_Math_Fract16                  torqueOutTorqueLimit;
    Ifx_Math_Fract16                  torqueOutPowerLimitation;
    Ifx_Math_Fract16                  torqueOutRefCurrentGen;
    Ifx_MDA_RefCurrentGen_F16_Output  refCurrentGenOutput;
    Ifx_Math_CmpFract16               refCurrents;

    (void)Ifx_MS_SimpleAsFOC_updateObserverSpeed(self);
    if (((self->rateLimitInSpeedQ15 > 0) && (self->estimatedSpeed < 0)) ||
        ((self->rateLimitInSpeedQ15 < 0) && (self->estimatedSpeed > 0)))
    {
        /* Remove drive current and clear PI memory while confirming a reversal. */
        self->dqCommand = (Ifx_Math_CmpFract16){ .real = 0, .imag = 0 };
        Ifx_Math_Pi_F16_setIntegPreviousValue(&self->speedPi, 0);
        self->antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_no;
        self->referenceTorque = 0;
        if (++self->reverseSpeedSamples >= FOC_REVERSE_SPEED_SAMPLES)
        {
            self->closedLoopDirectionLost = true;
            Ifx_MHA_setBridgeDriverMode(self->mha, BDRV_MODE_OFF);
        }
        return;
    }
    self->reverseSpeedSamples = 0U;

    /* Calculate the reference speed */
    Ifx_MS_SimpleAsFOC_calculateReferenceSpeed(self, false);
    //TODO: replace focsolution functions from within here

    /* Get reference torque from speed PI controller and speed pre control, and limit it. */
    torqueOutSpeedControl = Ifx_MS_SimpleAsFOC_calcRefTorque(self, self->estimatedSpeed);
    torqueOutTorqueLimit  = Ifx_Math_Limit_F16_execute(&(self->torqueLimit), torqueOutSpeedControl);

    /* Calculate the reference torque from power limitation */
    self->dcInputCurrent = Ifx_MS_SimpleAsFOC_calcDcInputCurrent(self,
        self->voltageDQ,
        self->currentsDQ,
        self->dcLinkVoltageQ15);
    torqueOutPowerLimitation = PowerLimitation_execute(&(self->powerLimitation),
        torqueOutTorqueLimit,
        self->currentsDQ,
        self->dcLinkVoltageQ15,
        self->estimatedSpeed);

    /* Rate-limit torque increases in either direction. Reductions from the
     * power limiter and transitions through zero still take effect immediately. */
    Ifx_Math_Fract16 previousTorque = self->referenceTorque;
    Ifx_Math_Fract16 positiveLimit = Ifx_Math_AddSat_F16(Ifx_Math_Max_F16(previousTorque, 0), FOC_TORQUE_STEP_Q15);
    Ifx_Math_Fract16 negativeLimit = Ifx_Math_SubSat_F16(Ifx_Math_Min_F16(previousTorque, 0), FOC_TORQUE_STEP_Q15);
    Ifx_Math_Fract16 rampedTorque = Ifx_Math_Max_F16(negativeLimit,
        Ifx_Math_Min_F16(torqueOutPowerLimitation, positiveLimit));

    /* Calculate reference currents for reference torque */
    refCurrentGenOutput =
        Ifx_MS_SimpleAsFOC_executeRefCurrentGen(self, rampedTorque, self->estimatedSpeed);
    refCurrents         = refCurrentGenOutput.refCurrents;

    /* Check anti windup status */
    torqueOutRefCurrentGen = refCurrentGenOutput.limitedRefTorque;
    self->antiWindupCtrl   = Ifx_MS_SimpleAsFOC_getTorqueSatStatus(torqueOutSpeedControl, torqueOutRefCurrentGen);
    self->referenceTorque  = torqueOutRefCurrentGen;
    self->dqCommand        = refCurrents;
}


static void Ifx_MS_SimpleAsFOC_FOCTransition(Ifx_MS_SimpleAsFOC *self)
{
    if (self->closedLoopDirectionLost || (self->errorState == MC_ERRSTATE_ERROR_OCCURRED))
    {
        f_stm_set_new_state(&(self->state_machine), MC_STATE_ERROR);
    }
    else if (Ifx_Math_Abs_F16(self->rateLimitInSpeedQ15) < self->param->transitionSpeedDownQ15)
    {
        __disable_irq();

        /* init angle of i2f controller */
        // TODO: Check which angle should be used here
        Ifx_MDA_IToFController_F16_setAnglePreviousValue(&(self->iToF), self->speedEstimator.p_output.estimatedAngle);

        /* switch state */
        f_stm_set_new_state(&(self->state_machine), MC_STATE_RUN_I2F);
        __enable_irq();
    }
}


static void Ifx_MS_SimpleAsFOC_ErrorEntry(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_MHA_setBridgeDriverMode(self->mha, BDRV_MODE_OFF);
}


static void Ifx_MS_SimpleAsFOC_ErrorTransition(Ifx_MS_SimpleAsFOC *self)
{
    if (self->closedLoopDirectionRejected || self->closedLoopDirectionLost)
    {
        if (!self->controlInput.enable && (self->errorState == MC_ERRSTATE_NO_ERROR))
        {
            self->closedLoopDirectionRejected = false;
            self->closedLoopDirectionLost = false;
            f_stm_set_new_state(&(self->state_machine), MC_STATE_STOP);
        }
    }
    else if (self->errorState == MC_ERRSTATE_NO_ERROR)
    {
        /* switch state */
        f_stm_set_new_state(&(self->state_machine), MC_STATE_RUN_I2F);
    }
}


/* ------------------------- state FOC ---------------------- */
/**/
void Ifx_MS_SimpleAsFOC_executeSlow(Ifx_MS_SimpleAsFOC *self)
{
    /* Execute the slow time base state machine */
    f_stm_execute(&(self->state_machine), self);
}


bool Ifx_MS_SimpleAsFOC_isMotorRunning(const Ifx_MS_SimpleAsFOC *self)
{
    return (self->state_machine.par_actual_state == MC_STATE_RUN_FOC)
           || (self->state_machine.par_actual_state == MC_STATE_RUN_I2F);
}


static volatile bool                g_debug_v2f                    = false;
static volatile Ifx_Math_Fract16    g_debug_v2f_amplitude          = 5000;
static volatile bool                g_debug_directCurrentInterface = false;
static volatile Ifx_Math_CmpFract16 g_debug_dqCommand              = {0, 0};
void Ifx_MS_SimpleAsFOC_executeFast(Ifx_MS_SimpleAsFOC *self)
{
    Ifx_Math_CmpFract16              dqCommand = {0, 0};
    Modulator_Output                 modulatorOutput;
    Ifx_MDA_FluxEstimator_F16_Output fluxEstimatorOutput;
    Ifx_MDA_FocController_F16_Output focControllerOutput;

    /* get currents and voltages */
    self->currentsUVW       = Ifx_MS_SimpleAsFOC_measureAndReconstruct(self);
    self->currentsAlphaBeta = Ifx_Math_Clarke_F16(self->currentsUVW);
    self->dcLinkVoltageQ15  = Ifx_MHA_getDCLinkVoltage(self->mha);

    /* Perform the angle and speed estimation */
    Ifx_MDA_FluxEstimator_F16_execute(&(self->fluxEstimator), self->previousVoltageAlphaBeta,
        self->currentsAlphaBeta);

    /* Store voltage for next cycle */
    self->previousVoltageAlphaBeta = self->voltageAlphaBeta;

    /* Assign estimated speed output */
    Ifx_MDA_FluxEstimator_F16_getOutput(&(self->fluxEstimator), &fluxEstimatorOutput);
    //TODO: sync compensation was here
    Ifx_Math_Fract16 speed = 0;

    /* Use last state to ensure that entry event has been already executed */
    switch ((self->state_machine).pri_last_state)
    {
        case MC_STATE_RUN_FOC:
            self->sinCos = fluxEstimatorOutput.sinCos;
            dqCommand    = self->dqCommand;
            speed        = self->estimatedSpeed;
            break;

        case MC_STATE_RUN_I2F:
            {
                Ifx_MDA_IToFController_F16_Output iToFOutput;
                Ifx_MDA_IToFController_F16_execute(&(self->iToF), self->rateLimitInSpeedQ15);
                Ifx_MDA_IToFController_F16_getOutput(&(self->iToF), &iToFOutput);
                self->sinCos.sin = Ifx_Math_Sin_F16(iToFOutput.currentVecAngle_rad);
                self->sinCos.cos = Ifx_Math_Cos_F16(iToFOutput.currentVecAngle_rad);
                //TODO: evaluate rotation direction independent implementation with d-axis
                dqCommand        = iToFOutput.refCurrent;
                speed            = self->rateLimitInSpeedQ15;
                break;
            }

        case MC_STATE_PREPARE_RUN:
            Ifx_MHA_doADCCalibration(self->mha);

        default:
            break;
    }

    if (g_debug_directCurrentInterface)
    {
        /* Use the direct current interface to set the dq command */
        dqCommand.real = g_debug_dqCommand.real;
        dqCommand.imag = g_debug_dqCommand.imag;
    }

    /* Field Oriented Controller */
    Ifx_Math_Fract16 maxVoltageAmplitude;
    maxVoltageAmplitude = Ifx_Math_Mul_F16(self->dcLinkVoltageQ15, FOC_MAX_VOLTAGE_TO_VDC_Q15);
    self->currentsDQ    = Ifx_Math_Park_F16(self->currentsAlphaBeta, self->sinCos);
    Ifx_MDA_FocController_F16_execute(&(self->focController), self->currentsDQ, dqCommand, maxVoltageAmplitude,
        speed);
    Ifx_MDA_FocController_F16_getOutput(&(self->focController), &focControllerOutput);
    self->voltageDQ = focControllerOutput.voltageDQ;

    if (g_debug_v2f)
    {
        self->voltageDQ.real = Ifx_Math_Min_F16(g_debug_v2f_amplitude, maxVoltageAmplitude);
        self->voltageDQ.imag = 0;
    }

    self->voltageAlphaBeta = Ifx_Math_InvPark_F16(self->voltageDQ, self->sinCos);

    /* Ensure the call to the modulator execute function in all states as otherwise clear fault will not be handled */
    Modulator_execute(&self->modulator, self->voltageAlphaBeta, self->dcLinkVoltageQ15);
    Modulator_getOutput(&(self->modulator), &modulatorOutput);
    __disable_irq(); //TODO: rethink critical section handling for mha

    /* Ensure the call in all states as otherwise clear fault may not be handled */
    Ifx_MHA_setPWM(self->mha, modulatorOutput.compareValues);
    Ifx_MHA_setTriggers(self->mha, modulatorOutput.triggerTimes);

    /* Store for the next execution cycle */
    self->p_nextCurrentReconstructionInfo = modulatorOutput.currentReconstructionInfo;
    __enable_irq();
}


extern void Ifx_MS_SimpleAsFOC_setErrorState(Ifx_MS_SimpleAsFOC *self, Ifx_MS_SimpleAsFOC_ErrorState errorState)
{
    self->errorState = errorState;
}


static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_p_calcNormalizedReferenceSpeed(Ifx_MS_SimpleAsFOC *self)
{
    return Ifx_Math_DivSat_F16(self->controlInput.referenceSpeed_rpm, IFX_MS_SIMPLEASFOC_CFG_BASE_MECH_SPEED_RPM);
}


static void Ifx_MS_SimpleAsFOC_limitSpeed(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16 speedQ15)
{
    Ifx_Math_Fract16 limSpeed;

    /* Limit input speed */
    limSpeed = Ifx_Math_Limit_F16_execute(&(self->speedLimit), speedQ15);

    /* Limit acceleration */
    self->rateLimitInSpeedQ15 = Ifx_Math_AccelLimit_F16_execute(&(self->accelerationLimit), limSpeed);
}


static inline void Ifx_MS_SimpleAsFOC_initSpeedAccelerationLimiters(Ifx_MS_SimpleAsFOC *self)
{
    /* Speed limiter */
    Ifx_Math_Limit_F16_setLowerLimit(&(self->speedLimit), self->param->refSpeedLowerLimitQ15);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->speedLimit), self->param->refSpeedUpperLimitQ15);

    /* Acceleration limiter */
    Ifx_Math_AccelLimit_F16_init(&(self->accelerationLimit));
    Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit), self->param->speedRampUpRateOpenLoopQ30);
    Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit),
        self->param->speedRampDownRateOpenLoopQ30);
}


static Ifx_Math_Pi_F16_AntiWindupCtrl Ifx_MS_SimpleAsFOC_getTorqueSatStatus(
    Ifx_Math_Fract16 refTorque,
    Ifx_Math_Fract16 limitedRefTorque)
{
    Ifx_Math_Pi_F16_AntiWindupCtrl antiWindupCtrl;

    if (refTorque >= 0)
    {
        if (refTorque > limitedRefTorque)
        {
            antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_pos;
        }
        else
        {
            antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_no;
        }
    }
    else
    {
        if (refTorque < limitedRefTorque)
        {
            antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_neg;
        }
        else
        {
            antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_no;
        }
    }

    return antiWindupCtrl;
}


static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_calcRefTorque(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16 estimatedSpeedQ15)
{
    Ifx_Math_Fract16 torqueOutSpeedPi;
    // Ifx_Math_Fract16 torqueOutSpeedPreControl;
    Ifx_Math_Fract16 torqueOutSpeedControl;
    torqueOutSpeedPi      = Ifx_MS_SimpleAsFOC_executeSpeedPi(self, estimatedSpeedQ15);
    // TODO: enable speed pre control or remove
    torqueOutSpeedControl = torqueOutSpeedPi;

    // if (self->speedControl.p_enableSpeedPreControl == true)
    // {
    //     /* Execute speed precontrol and add to output of PI controller */
    //     torqueOutSpeedPreControl = Ifx_Math_SpeedPreControl_F16_execute(&(self->speedControl.speedPreControl),
    //         self->rateLimitInSpeedQ15);
    //     torqueOutSpeedControl    = Ifx_Math_AddSat_F16(torqueOutSpeedPi, torqueOutSpeedPreControl);
    // }
    // else
    // {
    //     /* Reset state of SpeedPreControl with the last reference speed */
    //     Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(&(self->speedControl.speedPreControl),
    //         self->rateLimitInSpeedQ15);
    //     torqueOutSpeedPreControl = 0;
    //     torqueOutSpeedControl    = torqueOutSpeedPi;
    // }
    // /* Assign variables to self struct for testing */
    // self->speedControl.torqueOutSpeedPi         = torqueOutSpeedPi;
    // self->speedControl.torqueOutSpeedPreControl = torqueOutSpeedPreControl;
    // self->speedControl.torqueOutSpeedControl    = torqueOutSpeedControl;
    return torqueOutSpeedControl;
}


static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_executeSpeedPi(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_Fract16    estimatedSpeedQ15)
{
    // ToDo: check if no brake mode is necessary
    // Ifx_MS_FocSolution_F16_p_setSpeedPiLimits(self);

    /* Calculate speed error */
    Ifx_Math_Fract16 rateLimitInSpeedQ14 = Ifx_Math_ShR_F16(self->rateLimitInSpeedQ15, 1U);
    Ifx_Math_Fract16 estimatedSpeedQ14   = Ifx_Math_ShR_F16(estimatedSpeedQ15, 1U);
    Ifx_Math_Fract16 speedErrorQ14       = Ifx_Math_Sub_F16(rateLimitInSpeedQ14, estimatedSpeedQ14);

    /* Execute speed controller */
    Ifx_Math_Fract16 speedPiOut = Ifx_Math_Pi_F16_execute(&(self->speedPi), speedErrorQ14, self->antiWindupCtrl);

    return speedPiOut;
}


static Ifx_MDA_RefCurrentGen_F16_Output Ifx_MS_SimpleAsFOC_executeRefCurrentGen(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_Fract16    refTorque,
    Ifx_Math_Fract16    estimatedSpeedQ15)
{
    Ifx_MDA_FocController_F16_Output focControllerOutput;
    Ifx_Math_PolarFract16            unlimitedVoltagePolar;
    Ifx_MDA_RefCurrentGen_F16_Output refCurrentGenOutput;

    /* Get inputs for RefCurrentGen */
    Ifx_MDA_FocController_F16_getOutput(&(self->focController), &focControllerOutput);
    unlimitedVoltagePolar = Ifx_Math_CartToPolar_F16(focControllerOutput.unlimitedVoltageDQ);

    /* Execute RefCurrentGen */
    Ifx_MDA_RefCurrentGen_F16_execute(&(self->refCurrentGen),
        refTorque,
        estimatedSpeedQ15,
        self->dcLinkVoltageQ15,
        unlimitedVoltagePolar.amplitude);
    Ifx_MDA_RefCurrentGen_F16_getOutput(&(self->refCurrentGen), &refCurrentGenOutput);

    return refCurrentGenOutput;
}


static void Ifx_MS_SimpleAsFOC_initSpeedPi(Ifx_MS_SimpleAsFOC *self)
{
    /* Set Q formats */
    Ifx_Math_Pi_F16_Qformats piCtrlSpeedQForm = {
        .qFormatError = Ifx_Math_FractQFormat_q14, .qFormatOutput = Ifx_Math_FractQFormat_q15
    };

    /* Call init */
    Ifx_Math_Pi_F16_init(&(self->speedPi), piCtrlSpeedQForm);

    /* Call setters */
    Ifx_Math_Pi_F16_setPropGain(&(self->speedPi), self->param->speedPiPropGain);
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->speedPi), self->param->speedPiIntegGainSamplingTime);

    /* Set the limits of the PI controller to min and max as only the external anti-windup functionality is used. */
    Ifx_Math_Pi_F16_setUpperLimit(&(self->speedPi), IFX_MATH_FRACT16_MAX);
    Ifx_Math_Pi_F16_setLowerLimit(&(self->speedPi), IFX_MATH_FRACT16_MIN);
}


void Ifx_MS_SimpleAsFOC_init(
    Ifx_MS_SimpleAsFOC                  *self,
    mha_t                               *mha,
    Ifx_MS_SimpleAsFOC_Param            *param,
    Ifx_MS_SimpleAsFOC_ParamComposition *paramComposition)
{
    /* init statemachine */
    const t_stm_structure sm = {
        .pri_last_state   = MC_STATE_MAX_VALUE,       /* to run init of first state*/
        .par_actual_state = MC_STATE_INIT, .pub_new_state = MC_STATE_INIT, .pri_state_entry = v_msm__state_entry,
        .pri_state_do     = v_msm__state_do, .pri_state_transition = v_msm__state_transition,
        .pri_state_exit   = v_msm__state_exit
    };
    self->state_machine = sm;

    /* init other members */
    self->mha              = mha;
    self->param            = param;
    self->paramComposition = paramComposition;
}


static Ifx_Math_Fract16 Ifx_MS_SimpleAsFOC_calcDcInputCurrent(
    Ifx_MS_SimpleAsFOC *self,
    Ifx_Math_CmpFract16 dqVoltages,
    Ifx_Math_CmpFract16 dqCurrents,
    Ifx_Math_Fract16    dcLinkVoltage)
{
    int32_t          alphaComponent;
    int32_t          betaComponent;
    int32_t          activePower;
    Ifx_Math_Fract16 tempProduct;
    Ifx_Math_Fract16 dcInputCurrent;

    /* Calculate active power */
    alphaComponent = (int32_t)dqVoltages.real * (int32_t)dqCurrents.real;
    betaComponent  = (int32_t)dqVoltages.imag * (int32_t)dqCurrents.imag;
    activePower    = alphaComponent + betaComponent;

    /* Calculate the DC input current */
    tempProduct = Ifx_Math_Mul_F16(TWO_THIRDS, dcLinkVoltage);

    if (tempProduct != 0)
    {
        dcInputCurrent = Ifx_Math_Sat_F16_F32(activePower / (int32_t)tempProduct);
    }
    else
    {
        dcInputCurrent = 0;
    }

    return dcInputCurrent;
}


/* Setters */
Ifx_Result Ifx_MS_SimpleAsFOC_setSpeedPiPropGain(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16Q speedPiPropGain)
{
    self->param->speedPiPropGain = speedPiPropGain;
    Ifx_Math_Pi_F16_setPropGain(&(self->speedPi), speedPiPropGain);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MS_SimpleAsFOC_setSpeedPiIntegGain(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16Q speedPiIntegGain)
{
    self->param->speedPiIntegGainSamplingTime = speedPiIntegGain;
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->speedPi), speedPiIntegGain);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MS_SimpleAsFOC_setRefTorqueUpperLimit(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16 refTorqueUpperLimit)
{
    self->param->refTorqueUpperLimitQ15 = refTorqueUpperLimit;
    Ifx_Math_Limit_F16_setUpperLimit(&(self->torqueLimit), refTorqueUpperLimit);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MS_SimpleAsFOC_setRefTorqueLowerLimit(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16 refTorqueLowerLimit)
{
    self->param->refTorqueLowerLimitQ15 = refTorqueLowerLimit;
    Ifx_Math_Limit_F16_setLowerLimit(&(self->torqueLimit), refTorqueLowerLimit);

    return Ifx_Result_NoError;
}
