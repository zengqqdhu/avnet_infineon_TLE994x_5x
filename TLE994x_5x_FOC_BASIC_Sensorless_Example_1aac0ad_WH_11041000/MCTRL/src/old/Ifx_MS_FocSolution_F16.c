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
#include "Ifx_MS_FocSolution_F16.h"
#include "Ifx_MS_FocSolution_F16_Cfg.h"
#include "Ifx_MS_FocSolution_F16_private.h"

/* C library */
#include "stddef.h"

/* Motor control library */
#include "Ifx_MDA_CurrentWaveAnalysis_F16.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Clarke.h"
#include "Ifx_Math_Park.h"
#include "Ifx_Math_PolarToCart.h"
#include "Ifx_Math_Abs.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Macros to define the component ID */
#define IFX_MS_FOCSOLUTION_F16_COMPONENTID_SOURCEID \
    ((uint8_t) Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTID_LIBRARYID      ((uint16_t)Ifx_ComponentID_LibraryID_mctrlSolution)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTID_MODULEID       (0U)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTID_COMPONENTID1   (1U)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTID_COMPONENTID2   ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_MAJOR     (4U)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_MINOR     (0U)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_PATCH     (0U)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_T         (4U)
#define IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_REV       (0U)


/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/

/* Initialization functions called by Ifx_MS_FocSolution_F16_init() */
void               Ifx_MS_FocSolution_F16_initModules(Ifx_MS_FocSolution_F16* self,
                                                      Ifx_MS_FocSolution_F16_ParamComposition* paramComposition);
static inline void Ifx_MS_FocSolution_F16_initDriveAlgo(Ifx_MS_FocSolution_F16* self,
                                                        Ifx_MS_FocSolution_F16_ParamComposition* paramComposition);
static inline void Ifx_MS_FocSolution_F16_initSpeedPi(Ifx_MS_FocSolution_F16* self);
static inline void Ifx_MS_FocSolution_F16_initSpeedAccelerationLimiters(Ifx_MS_FocSolution_F16* self);
static inline void Ifx_MS_FocSolution_F16_initTorqueLimit(Ifx_MS_FocSolution_F16* self);
static inline void Ifx_MS_FocSolution_F16_initStartCurrentRateLimiter(Ifx_MS_FocSolution_F16* self);

/**
 * \brief Calculate internal variable p_transitionDeltaQ15
 *
 * This function calculates the internal variable p_transitionDeltaQ15 based on the transitionTimeLimit_cycles input,
 * as the ratio of IFX_MATH_FRACT16_MAX and transitionTimeLimit_cycles. If transitionTimeLimit_cycles is greater than
 * IFX_MATH_FRACT16_MAX, then p_transitionDeltaQ15 is set to 1.
 *
 * \param self Reference to structure that contains instance data members
 * \param transitionTimeLimit_cycles Time limit to do the transition, in number of execution cycles
 */
static inline void Ifx_MS_FocSolution_F16_p_setTransitionDelta(Ifx_MS_FocSolution_F16* self, uint16_t
                                                               transitionTimeLimit_cycles);

/**
 * \brief Set the transition down target D current
 *
 * This function calculates the internal parameter transitionDownTargetDCurrentQ15 as a multiplication of the
 * startup current and target D current scaling factor.
 *
 * \param self Reference to structure that contains instance data members
 */
static inline void Ifx_MS_FocSolution_F16_p_setTransitionDownTargetDCurrentQ15(Ifx_MS_FocSolution_F16* self);

/* API to initialize speed precontrol */
static inline void Ifx_MS_FocSolution_F16_initSpeedPreControl(Ifx_MS_FocSolution_F16* self);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Component ID */
static const Ifx_ComponentID      Ifx_MS_FocSolution_F16_componentID = {
    .sourceID     = IFX_MS_FOCSOLUTION_F16_COMPONENTID_SOURCEID,
    .libraryID    = IFX_MS_FOCSOLUTION_F16_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_MS_FOCSOLUTION_F16_COMPONENTID_MODULEID,
    .componentID1 = IFX_MS_FOCSOLUTION_F16_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_MS_FOCSOLUTION_F16_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_MS_FocSolution_F16_componentVersion = {
    .major = IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_MAJOR,
    .minor = IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_MINOR,
    .patch = IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_PATCH,
    .t     = IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_T,
    .rev   = IFX_MS_FOCSOLUTION_F16_COMPONENTVERSION_REV
};

/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/* temporary solution, XML_VERSION indicates if static cfg is generated by cfgwiz */
#ifdef IFX_MS_FOCSOLUTION_F16_CFG_XML_VERSION
/* Default parameters initialized with CfgWizard defines */
Ifx_MS_FocSolution_F16_Param Ifx_MS_FocSolution_F16_g_defaultParam =
{
    .transitionAngleTolerance          = (int32_t)IFX_MS_FOCSOLUTION_F16_CFG_ANGLE_ERROR_MIN,
    .speedRampUpRateOpenLoopQ30        = IFX_MS_FOCSOLUTION_F16_CFG_OPEN_LOOP_RAMP_UP_RATE_Q30,
    .speedRampDownRateOpenLoopQ30      = IFX_MS_FOCSOLUTION_F16_CFG_OPEN_LOOP_RAMP_DOWN_RATE_Q30,
    .speedRampUpRateClosedLoopQ30      = IFX_MS_FOCSOLUTION_F16_CFG_CLOSED_LOOP_RAMP_UP_RATE_Q30,
    .speedRampDownRateClosedLoopQ30    = IFX_MS_FOCSOLUTION_F16_CFG_CLOSED_LOOP_RAMP_DOWN_RATE_Q30,
    .transitionTimeLimit_cycles        = (uint16_t)IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_TIME_CYCLES,
    .startUpCurrentQ15                 = IFX_MS_FOCSOLUTION_F16_CFG_START_UP_CURRENT_Q15,
    .initStartupCurrentQ15             = IFX_MS_FOCSOLUTION_F16_CFG_INIT_START_UP_CURRENT_Q15,
    .transitionDownDCurrentScalingQ14  = IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_D_CURRENT_SCALING_Q14,
    .startUpCurrentRampUpRateQ15       = IFX_MS_FOCSOLUTION_F16_CFG_START_CURRENT_RAMP_UP_RATE_Q15,
    .qCurrentAtTransitionQ15           = IFX_MS_FOCSOLUTION_F16_CFG_Q_CURRENT_AT_TRANSITION_Q15,
    .minimumSpeedThresholdQ15          = IFX_MS_FOCSOLUTION_F16_CFG_MIN_SPEED_THRESHOLD_Q15,
    .catchOnTheFlySpeedThresholdQ15    = IFX_MS_FOCSOLUTION_F16_CFG_CATCH_ON_THE_FLY_SPEED_THRESHOLD_Q15,
    .catchOnTheFlyTimeout              = IFX_MS_FOCSOLUTION_F16_CFG_CATCH_ON_THE_FLY_TIMEOUT_CYCLES, 
    .standbyMode                       = IFX_MS_FOCSOLUTION_F16_CFG_STANDBY_MODE,
    .transitionSpeedUpQ15              = IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_SPEED_UP_Q15,
    .transitionSpeedBandQ15            = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_BAND_Q15,
    .refTorqueUpperLimitQ15            = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_OUT_UPP_LIMIT_Q,
    .refTorqueLowerLimitQ15            = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_OUT_LOW_LIMIT_Q,
    .speedPiPropGain                   = {.value   = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_PROPGAIN_Q,
                                          .qFormat = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_PROPGAIN_Q_FORMAT},
    .speedPiIntegGainSamplingTime      = {.value   = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_KI_TS_Q,
                                          .qFormat = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_KI_TS_Q_FORMAT},
    .speedPiAntiWindupGainSamplingTime = {.value   = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_KAW_TS_Q,
                                          .qFormat = IFX_MS_FOCSOLUTION_F16_CFG_SPEED_PI_KAW_TS_Q_FORMAT},
    .frictionConstant                  = IFX_MS_FOCSOLUTION_F16_CFG_VISCOUS_FRICTION_CONSTANT_Q15,
    .rotorInertiaOverSamplingTime      = {.value   = IFX_MS_FOCSOLUTION_F16_CFG_INERTIA_BY_TS_Q,
                                          .qFormat = IFX_MS_FOCSOLUTION_F16_CFG_INERTIA_BY_TS_Q_FORMAT},
    .refSpeedUpperLimitQ15             = IFX_MS_FOCSOLUTION_F16_CFG_MAXIMUM_SPEED_Q15,
    .refSpeedLowerLimitQ15             = IFX_MS_FOCSOLUTION_F16_CFG_MINIMUM_SPEED_Q15,
    .startupSectorHysteresisBand       = IFX_MS_FOCSOLUTION_F16_CFG_STARTUP_SECTOR_HYSTERESIS_BAND,
};

Ifx_MS_FocSolution_F16_ParamComposition Ifx_MS_FocSolution_F16_g_defaultParamComposition =
{
    .fluxEstimatorParam    = &Ifx_MDA_FluxEstimator_F16_g_defaultParam,
    .focControllerParam    = &Ifx_MDA_FocController_F16_g_defaultParam,
    .iToFControllerParam   = &Ifx_MDA_IToFController_F16_g_defaultParam,
    .modulatorParam        = &Ifx_MAS_Modulator_F16_g_defaultParam,
    .vToFControllerParam   = &Ifx_MDA_VToFController_F16_g_defaultParam,
    /* refCurrentGen has no defaultParam struct but one fixed manual created struct in a Cfg source file.
       That one can be used here for the CfgWzd compatible build. */
    .refCurrentGenParam    = &g_refCurrentGenParam,
};
#endif
/* *INDENT-ON* */
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_MS_FocSolution_F16_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_MS_FocSolution_F16_componentID;
}


void Ifx_MS_FocSolution_F16_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_MS_FocSolution_F16_componentVersion;
}


/* polyspace-begin CODE-METRIC:CALLS  [Justified:Low] "Disable metric to allow one more sub function call. This problem
 * will be addressed once the FocSolution is refactored." */
void Ifx_MS_FocSolution_F16_init(
    Ifx_MS_FocSolution_F16                  *self,
    Ifx_MS_FocSolution_F16_Param            *param,
    Ifx_MS_FocSolution_F16_ParamComposition *paramComposition,
    mha_t                                   *mha)
{
    self->param = param;
    self->mha   = mha;

    /* Initialize modules from used libraries */
    Ifx_MS_FocSolution_F16_initModules(self, paramComposition);

    /* Initialize speed PI controller */
    Ifx_MS_FocSolution_F16_initSpeedPi(self);

    /* Initialize internal transition speed parameters */
    Ifx_MS_FocSolution_F16_p_calcInternalTransitionSpeeds(self);

#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)

    /* Init transition counter and limit */
    Ifx_MS_FocSolution_F16_p_setTransitionDelta(self, self->param->transitionTimeLimit_cycles);
    self->p_transitionCounter_cycles = 0u;

    /* Set the D current for smooth transition */
    Ifx_MS_FocSolution_F16_p_setTransitionDownTargetDCurrentQ15(self);

#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
    Ifx_MS_FocSolution_F16_initSpeedAccelerationLimiters(self);
    Ifx_MS_FocSolution_F16_initTorqueLimit(self);
    Ifx_MS_FocSolution_F16_initStartCurrentRateLimiter(self);

    /* Initialize internal variables */
    self->p_status.state                       = Ifx_MS_FocSolution_F16_State_init;
    self->speedControl.p_enablePowerStage      = false;
    self->speedControl.p_enableControl         = false;
    self->speedControl.p_clearFault            = false;
    self->speedControl.p_clearFaultIsRequested = false;
    self->p_enableDirectInterface              = false;
    self->p_qCommandZeroCrossing               = false;
    self->p_catchOnTheFlyBrakingCycles         = 0U;

    if (self->param->startupAlgorithm == Ifx_MS_FocSolution_F16_StartupAlgorithm_iToF)
    {
        self->speedControl.p_speedControlMode = Ifx_MS_FocSolution_F16_SpeedControlMode_normal;
        self->p_status.subState               = Ifx_MS_FocSolution_F16_SubState_openLoop;
    }
    else
    {
        self->speedControl.p_speedControlMode = Ifx_MS_FocSolution_F16_SpeedControlMode_noBrake;
        self->p_status.subState               = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle;
    }
}


/* polyspace-end CODE-METRIC:CALLS*/
void Ifx_MS_FocSolution_F16_initModules(
    Ifx_MS_FocSolution_F16                  *self,
    Ifx_MS_FocSolution_F16_ParamComposition *paramComposition)
{
    Ifx_MAS_Modulator_F16_init(&(self->modulator), paramComposition->modulatorParam);
    Ifx_MS_FocSolution_F16_initDriveAlgo(self, paramComposition);
    Ifx_MS_FocSolution_F16_initSpeedPreControl(self);
}


static inline void Ifx_MS_FocSolution_F16_initSpeedPreControl(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_SpeedPreControl_F16_init(&(self->speedControl.speedPreControl),
        self->param->frictionConstant,
        self->param->rotorInertiaOverSamplingTime);
}


void Ifx_MS_FocSolution_F16_setRefSpeedLowerLimit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refSpeedLowerLimitQ15)
{
    /* Set internal parameter */
    self->param->refSpeedLowerLimitQ15 = refSpeedLowerLimitQ15;

    /* Set lower limit of reference speed limiter */
    Ifx_Math_Limit_F16_setLowerLimit(&(self->speedControl.speedLimit), self->param->refSpeedLowerLimitQ15);
}


void Ifx_MS_FocSolution_F16_setRefSpeedUpperLimit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refSpeedUpperLimitQ15)
{
    /* Set internal parameter */
    self->param->refSpeedUpperLimitQ15 = refSpeedUpperLimitQ15;

    /* Set upper limit of reference speed limiter */
    Ifx_Math_Limit_F16_setUpperLimit(&(self->speedControl.speedLimit), self->param->refSpeedUpperLimitQ15);
}


Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getRefSpeedUpperLimit(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->refSpeedUpperLimitQ15;
}


Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getRefSpeedLowerLimit(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->refSpeedLowerLimitQ15;
}


static inline void Ifx_MS_FocSolution_F16_initDriveAlgo(
    Ifx_MS_FocSolution_F16                  *self,
    Ifx_MS_FocSolution_F16_ParamComposition *paramComposition)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_init(&(self->currentWaveAnalysis), paramComposition->currentWaveAnalysisParam);
    Ifx_MDA_FluxEstimator_F16_init(&(self->fluxEstimator), paramComposition->fluxEstimatorParam);
    Ifx_MDA_IToFController_F16_init(&(self->iToF), paramComposition->iToFControllerParam);
    Ifx_MDA_IToFController_F16_setReferenceCurrentReal(&(self->iToF), self->param->startUpCurrentQ15);
    Ifx_MDA_FocController_F16_init(&(self->focController), paramComposition->focControllerParam);
    Ifx_MDA_RefCurrentGen_F16_init(&(self->refCurrentGen), paramComposition->refCurrentGenParam);
    Ifx_MDA_VToFController_F16_init(&(self->vToF), paramComposition->vToFControllerParam);
}


static inline void Ifx_MS_FocSolution_F16_initSpeedAccelerationLimiters(Ifx_MS_FocSolution_F16 *self)
{
    /* Speed limiter */
    Ifx_Math_Limit_F16_setLowerLimit(&(self->speedControl.speedLimit), self->param->refSpeedLowerLimitQ15);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->speedControl.speedLimit), self->param->refSpeedUpperLimitQ15);

    /* Acceleration limiter */
    Ifx_Math_AccelLimit_F16_init(&(self->accelerationLimit));
    Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit), self->param->speedRampUpRateOpenLoopQ30);
    Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit),
        self->param->speedRampDownRateOpenLoopQ30);
}


static inline void Ifx_MS_FocSolution_F16_initTorqueLimit(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_Limit_F16_setLowerLimit(&(self->speedControl.torqueLimit), self->param->refTorqueLowerLimitQ15);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->speedControl.torqueLimit), self->param->refTorqueUpperLimitQ15);
}


static inline void Ifx_MS_FocSolution_F16_initStartCurrentRateLimiter(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_RateLimit_F16_init(&(self->speedControl.p_startCurrentRateLimit));
    Ifx_Math_RateLimit_F16_setUpRate(&(self->speedControl.p_startCurrentRateLimit),
        self->param->startUpCurrentRampUpRateQ15);
    Ifx_Math_RateLimit_F16_setDownRate(&(self->speedControl.p_startCurrentRateLimit),
        self->param->startUpCurrentRampUpRateQ15);
}


/* polyspace-begin CODE-METRIC:CALLS  [Justified:Low] "Disable metric to allow one more sub function call. This resolves
 * conflicting quality metrics." */

/* polyspace-begin GUIDELINE:SC05 "same as CALLS" */
static inline void Ifx_MS_FocSolution_F16_initSpeedPi(Ifx_MS_FocSolution_F16 *self)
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
    Ifx_Math_Pi_F16_setAntiWindupGainSamplingTime(&(self->speedPi), self->param->speedPiAntiWindupGainSamplingTime);

    /* Set the limits of the PI controller to min and max as only the external anti-windup functionality is used. */
    Ifx_Math_Pi_F16_setUpperLimit(&(self->speedPi), IFX_MATH_FRACT16_MAX);
    Ifx_Math_Pi_F16_setLowerLimit(&(self->speedPi), IFX_MATH_FRACT16_MIN);
}


/* polyspace-end CODE-METRIC:CALLS*/
/* polyspace-end GUIDELINE:SC05*/
void Ifx_MS_FocSolution_F16_setTransitionTimeLimit(Ifx_MS_FocSolution_F16 *self, uint16_t transitionTimeLimit_cycles)
{
    self->param->transitionTimeLimit_cycles = transitionTimeLimit_cycles;
    Ifx_MS_FocSolution_F16_p_setTransitionDelta(self, transitionTimeLimit_cycles);
}


static inline void Ifx_MS_FocSolution_F16_p_setTransitionDelta(
    Ifx_MS_FocSolution_F16 *self,
    uint16_t                transitionTimeLimit_cycles)
{
    if (transitionTimeLimit_cycles > (uint16_t)IFX_MATH_FRACT16_MAX)
    {
        self->smoothTransition.p_transitionDeltaQ15 = 1;
    }
    else
    {
        self->smoothTransition.p_transitionDeltaQ15 = Ifx_Math_DivShL_F16(IFX_MATH_FRACT16_MAX,
            (Ifx_Math_Fract16)transitionTimeLimit_cycles,
            0U);
    }
}


void Ifx_MS_FocSolution_F16_setTransitionSpeedUp(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16 transitionSpeedUpQ15)
{
    /* Set the internal parameter */
    self->param->transitionSpeedUpQ15 = transitionSpeedUpQ15;

    /* Calculate dependent transition speed parameters */
    Ifx_MS_FocSolution_F16_p_calcInternalTransitionSpeeds(self);
}


void Ifx_MS_FocSolution_F16_setTransitionSpeedBand(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        transitionSpeedBandQ15)
{
    /* Set the internal parameter */
    self->param->transitionSpeedBandQ15 = transitionSpeedBandQ15;

    /* Calculate dependent transition speed parameters */
    Ifx_MS_FocSolution_F16_p_calcInternalTransitionSpeeds(self);
}


void Ifx_MS_FocSolution_F16_p_calcInternalTransitionSpeeds(Ifx_MS_FocSolution_F16 *self)
{
    /* Set the transition speed down */
    self->speedControl.transitionSpeedDownQ15 = self->param->transitionSpeedUpQ15 -
                                                self->param->transitionSpeedBandQ15;

    /* Set the middle transition speed */
    self->transitionSpeedMidQ15 = self->speedControl.transitionSpeedDownQ15 + Ifx_Math_ShR_F16(
        self->param->transitionSpeedBandQ15,
        1);

    /* Set half of the speed band */
    self->smoothTransition.p_transitionSpeedBandHalfQ15 = Ifx_Math_ShR_F16(self->param->transitionSpeedBandQ15, 1);
}


void Ifx_MS_FocSolution_F16_setStartUpCurrent(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16 startUpCurrentQ15)
{
    /* Set the startup current in the parameter struct */
    self->param->startUpCurrentQ15 = startUpCurrentQ15;

    /* Set the startup current */
    Ifx_MDA_IToFController_F16_setReferenceCurrentReal(&(self->iToF), startUpCurrentQ15);

    /* Set the D current for smooth transition */
    Ifx_MS_FocSolution_F16_p_setTransitionDownTargetDCurrentQ15(self);
}


void Ifx_MS_FocSolution_F16_setTransitionDownDCurrentScalingQ14(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        transitionDownDCurrentScalingQ14)
{
    if (transitionDownDCurrentScalingQ14 < 0)
    {
        self->param->transitionDownDCurrentScalingQ14 = 0;
    }
    else
    {
        self->param->transitionDownDCurrentScalingQ14 = transitionDownDCurrentScalingQ14;
    }

    /* Set the D current for smooth transition */
    Ifx_MS_FocSolution_F16_p_setTransitionDownTargetDCurrentQ15(self);
}


static inline void Ifx_MS_FocSolution_F16_p_setTransitionDownTargetDCurrentQ15(Ifx_MS_FocSolution_F16 *self)
{
    /* Set the D current for smooth transition */
    self->smoothTransition.p_transitionDownTargetDCurrentQ15 = Ifx_Math_MulShRSat_F16(self->param->startUpCurrentQ15,
        self->param->transitionDownDCurrentScalingQ14,
        14U);
}


Ifx_Result Ifx_MS_FocSolution_F16_setSpeedPiPropGain(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16Q propGain)
{
    /* Set internal parameter */
    self->param->speedPiPropGain = propGain;

    /* Call PI controller setter */
    Ifx_Math_Pi_F16_setPropGain(&(self->speedPi), propGain);

    return Ifx_Result_NoError;
}


Ifx_Math_Fract16Q Ifx_MS_FocSolution_F16_getSpeedPiPropGain(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->speedPiPropGain;
}


Ifx_Result Ifx_MS_FocSolution_F16_setSpeedPiIntegGainSamplingTime(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16Q       integGainSamplingTime)
{
    /* Set internal parameter */
    self->param->speedPiIntegGainSamplingTime = integGainSamplingTime;

    /* Call PI controller setter */
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->speedPi), integGainSamplingTime);

    return Ifx_Result_NoError;
}


Ifx_Math_Fract16Q Ifx_MS_FocSolution_F16_getSpeedPiIntegGainSamplingTime(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->speedPiIntegGainSamplingTime;
}


void Ifx_MS_FocSolution_F16_setStartupSectorHysteresisBand(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                startupSectorHysteresisBand)
{
    uint32_t tempBand;

    /* Limit the input hysteresis band to 30 degrees */
    if (startupSectorHysteresisBand > IFX_MATH_PI_BY_6)
    {
        tempBand = IFX_MATH_PI_BY_6;
    }
    else
    {
        tempBand = startupSectorHysteresisBand;
    }

    /* Assign configuration parameter */
    self->param->startupSectorHysteresisBand = tempBand;

    /* Call Modulator setter to set the hysteresis band in the modulator if the substate is in open loop */
    if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_openLoop)
    {
        Ifx_MAS_Modulator_F16_setSectorHysteresisBand(&self->modulator, tempBand);
    }
}


void Ifx_MS_FocSolution_F16_setStandbyMode(
    Ifx_MS_FocSolution_F16            *self,
    Ifx_MS_FocSolution_F16_StandbyMode standbyMode)
{
    self->param->standbyMode = standbyMode;
}


void Ifx_MS_FocSolution_F16_setCatchOnTheFlySpeedThreshold(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        catchOnTheFlySpeedThresholdQ15)
{
    /* Ensure a positive value for this parameter */
    self->param->catchOnTheFlySpeedThresholdQ15 = Ifx_Math_Abs_F16(catchOnTheFlySpeedThresholdQ15);
}


Ifx_Result Ifx_MS_FocSolution_F16_setStartupAlgorithm(
    Ifx_MS_FocSolution_F16                 *self,
    Ifx_MS_FocSolution_F16_StartupAlgorithm startupAlgorithm)
{
    Ifx_Result result = Ifx_Result_NoError;

    if (self->p_status.state == Ifx_MS_FocSolution_F16_State_off)
    {
        if ((startupAlgorithm == Ifx_MS_FocSolution_F16_StartupAlgorithm_currentWaveAnalysis)
            && (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_openLoop))
        {
            self->speedControl.p_speedControlMode = Ifx_MS_FocSolution_F16_SpeedControlMode_noBrake;
            self->p_status.subState               = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle;
        }
        else if ((startupAlgorithm == Ifx_MS_FocSolution_F16_StartupAlgorithm_iToF)
                 && ((self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis)
                     || (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle)))
        {
            self->speedControl.p_speedControlMode = Ifx_MS_FocSolution_F16_SpeedControlMode_normal;
            self->p_status.subState               = Ifx_MS_FocSolution_F16_SubState_openLoop;
        }
        else
        {
            /* No mismatch between current state and startup algorithm, nothing to be done */
        }

        self->param->startupAlgorithm = startupAlgorithm;
    }
    else
    {
        result = Ifx_Result_UnsupportedAccess;
    }

    return result;
}
