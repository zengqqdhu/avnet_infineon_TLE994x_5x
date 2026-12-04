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
#include "Ifx_MDA_CurrentWaveAnalysis_F16.h"
#include "Ifx_MDA_CurrentWaveAnalysis_F16_private.h"
#include "Ifx_MDA_CurrentWaveAnalysis_F16_Cfg.h"

/* C library */
#include "stddef.h"

/* Math library includes */
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_ExponentialSmoothing_F16.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */

/* Macros to define the component ID */
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_SOURCEID     \
    ((uint8_t) Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_LIBRARYID    \
    ((uint16_t) Ifx_ComponentID_LibraryID_mctrlDriveAlgorithm)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_MODULEID     (6U)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_COMPONENTID1 (1U)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_MAJOR   (2U)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_MINOR   (0U)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_PATCH   (0U)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_T       (4U)
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_REV     (0U)

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* Component ID */
static const Ifx_ComponentID      Ifx_MDA_CurrentWaveAnalysis_F16_componentID = {
    .sourceID     = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_SOURCEID,
    .libraryID    = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_MODULEID,
    .componentID1 = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_MDA_CurrentWaveAnalysis_F16_componentVersion = { 
    .major = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_MAJOR,
    .minor = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_MINOR,
    .patch = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_PATCH,
    .t     = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_T,
    .rev   = IFX_MDA_CURRENTWAVEANALYSIS_F16_COMPONENTVERSION_REV
};

/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
Ifx_MDA_CurrentWaveAnalysis_F16_Param Ifx_MDA_CurrentWaveAnalysis_F16_g_defaultParam = {
    .crossingEventDebounceThreshold_cycles        = 3,                           
    .syncStatusDebounceThreshold_cycles           = 3,                           
    .minimumSpeedQ15                              = 468,
    .timeout_cycles                               = 167,
    .currentAmplitudePiLowerLimitQ15              = 655,                         
    .currentAmplitudePiUpperLimitQ15              = 8192,                        
    .currentAmplitudePiPropGain                   = {.value=19115, .qFormat=Ifx_Math_FractQFormat_q18 },
    .currentAmplitudePiIntegGainSamplingTime      = {.value=16384, .qFormat=Ifx_Math_FractQFormat_q21 },
    .currentAmplitudePiAntiWindupGainSamplingTime = {.value=25166, .qFormat=Ifx_Math_FractQFormat_q25 },
    .minimumCurrentChangeQ15                      = 196,                         
    .speedSmoothingFactorQ15                      = 19660,                       
};
/* *INDENT-ON* */
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_MDA_CurrentWaveAnalysis_F16_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_MDA_CurrentWaveAnalysis_F16_componentID;
}


void Ifx_MDA_CurrentWaveAnalysis_F16_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_MDA_CurrentWaveAnalysis_F16_componentVersion;
}


void Ifx_MDA_CurrentWaveAnalysis_F16_init(
    Ifx_MDA_CurrentWaveAnalysis_F16       *self,
    Ifx_MDA_CurrentWaveAnalysis_F16_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize output */
    self->p_output.amplitudeQ15      = 0;
    self->p_output.estimatedSpeedQ15 = 0;
    self->p_output.voltageAngle      = 0;
    self->p_output.syncStatus        = Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_undefined;

    /* Initialize state */
    self->p_state                 = Ifx_MDA_CurrentWaveAnalysis_F16_State_init;
    self->p_vectorIndex           = 0;
    self->p_cyclesSinceLastUpdate = 0;
    Ifx_Math_ExponentialSmoothing_F16_init(&(self->p_speedSmoothingFilter), param->speedSmoothingFactorQ15);

    /* Init Math sub-components */
    Ifx_Math_Debouncing_init(&self->p_crossingEventDebouncer, param->crossingEventDebounceThreshold_cycles, false);
    Ifx_Math_Debouncing_init(&self->p_driftEventDebouncer, param->crossingEventDebounceThreshold_cycles, false);
    Ifx_Math_Debouncing_init(&self->p_syncStatusDebouncerInSync, param->syncStatusDebounceThreshold_cycles, false);
    Ifx_Math_Debouncing_init(&self->p_syncStatusDebouncerOutOfSync, param->syncStatusDebounceThreshold_cycles, false);
    Ifx_MDA_CurrentWaveAnalysis_F16_p_initCurrentAmplitudePi(self);
}


void Ifx_MDA_CurrentWaveAnalysis_F16_execute(
    Ifx_MDA_CurrentWaveAnalysis_F16                  *self,
    Ifx_Math_3PhaseFract16                            currentsUVW,
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection,
    Ifx_Math_Fract16                                  currentAmplitudeErrorQ14)
{
    Ifx_Math_Fract16                      analysisValue;
    Ifx_MDA_CurrentWaveAnalysis_F16_State nextState;

    /* Store input */
    self->p_rotationDirection = rotationDirection;

    /* Execute CWA */
    analysisValue = Ifx_MDA_CurrentWaveAnalysis_F16_p_calculateAnalysisValue(self, currentsUVW);
    nextState     = Ifx_MDA_CurrentWaveAnalysis_F16_p_stateMachine(self, analysisValue);

    /* Generate output */
    self->p_output.amplitudeQ15 = Ifx_Math_Pi_F16_execute(&(self->p_currentAmplitudePi),
        currentAmplitudeErrorQ14,
        Ifx_Math_Pi_F16_AntiWindupCtrl_no);

    /* Update internal states */
    self->p_previousAnalysisValueQ15 = analysisValue;
    self->p_state                    = nextState;
}


static inline Ifx_MDA_CurrentWaveAnalysis_F16_State Ifx_MDA_CurrentWaveAnalysis_F16_p_stateMachine(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_State nextState;

    switch (self->p_state)
    {
        /* Use the default case to handle state init to reduce memory footprint */
        default:
        case Ifx_MDA_CurrentWaveAnalysis_F16_State_init:
            nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent;
            break;

        case Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent:
            nextState = Ifx_MDA_CurrentWaveAnalysis_F16_p_stateFirstCrossingEvent(self, analysisValue);
            break;

        case Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForSecondCrossingEvent:
            nextState = Ifx_MDA_CurrentWaveAnalysis_F16_p_stateSecondCrossingEvent(self, analysisValue);
            break;
    }

    return nextState;
}


static void Ifx_MDA_CurrentWaveAnalysis_F16_p_updateVectorIndex(
    Ifx_MDA_CurrentWaveAnalysis_F16                  *self,
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection)
{
    /** Compared to the compare and reset on overflow variant
     *  this code produces branch free assembly
     */
    if (rotationDirection == Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_counterClockwise)
    {
        /* Increment vector index with positive overflow from 5 to 0 */
        self->p_vectorIndex = (self->p_vectorIndex + 1) % 6;
    }
    else
    {
        /* Decrement vector index with negative overflow from 0 to 5 */
        self->p_vectorIndex = (self->p_vectorIndex + 5) % 6;
    }
}


static uint32_t Ifx_MDA_CurrentWaveAnalysis_F16_p_angleFromVectorIndex(uint8_t vectorIndex)
{
    uint32_t angle = 0U;

    switch (vectorIndex)
    {
        /* 0 degree */
        default:
        case 0:
            angle = 0;
            break;

        /* 60 degree */
        case 1:
            angle = IFX_MATH_PI_BY_3;
            break;

        /* 120 degree */
        case 2:
            angle = IFX_MATH_2PI_BY_3;
            break;

        /* 180 degree */
        case 3:
            angle = IFX_MATH_PI_INDEX;
            break;

        /* 240 degree */
        case 4:
            angle = (IFX_MATH_PI_INDEX + IFX_MATH_PI_BY_3);
            break;

        /* 300 degree */
        case 5:
            angle = (IFX_MATH_PI_INDEX + IFX_MATH_2PI_BY_3);
            break;
    }

    return angle;
}


/* polyspace +4 GUIDELINE:SC18 [Justified:Low] "Same as VOCF." */

/* polyspace +2 CODE-METRIC:VOCF [Justified:Low] "Violation is accepted because splitting the switch-case would
 * compromise the readability and maintainability of the code." */
static Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_p_calculateAnalysisValue(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_3PhaseFract16           currentsUVW)
{
    Ifx_Math_Fract16 analysisValue;

    /* Calculate initial analysis value based on the vector index */
    switch (self->p_vectorIndex)
    {
        default:
        case 0:
            analysisValue = Ifx_Math_Sub_F16(currentsUVW.w, currentsUVW.v);
            break;

        case 1:
            analysisValue = Ifx_Math_Sub_F16(currentsUVW.u, currentsUVW.v);
            break;

        case 2:
            analysisValue = Ifx_Math_Sub_F16(currentsUVW.u, currentsUVW.w);
            break;

        case 3:
            analysisValue = Ifx_Math_Sub_F16(currentsUVW.v, currentsUVW.w);
            break;

        case 4:
            analysisValue = Ifx_Math_Sub_F16(currentsUVW.v, currentsUVW.u);
            break;

        case 5:
            analysisValue = Ifx_Math_Sub_F16(currentsUVW.w, currentsUVW.u);
            break;
    }

    /* Invert analysis value depending on rotation direction */
    if (self->p_rotationDirection == Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_clockwise)
    {
        analysisValue = Ifx_Math_Neg_F16(analysisValue);
    }

    return analysisValue;
}


static Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_p_calculateEstimatedSpeed(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    /** Calculate the estimated speed from cycles since last update and sampling time
     * the formula is:
     *   estimated_speed = rad(60deg) / time_passed_s
     *
     *   60deg = 2*pi/6 = pi/3
     *   time_passed = cycles_since_last_update * sampling_time_us * 1e-6
     *
     *   -> estimated_speed = pi/3 / (cycles_since_last_update * sampling_time_us * 1e-6)
     *   -> estimated_speed = pi/3 * 1000000 / (cycles_since_last_update * sampling_time)
     *   -> estimated_speed = (pi/3 / cycles_since_last_update) * (1000000 / sampling_time)
     *
     *  normalized_estimated_speed = estimated_speed / base_elec_speed_radps
     */
    int32_t estimatedSpeed = 0;

    if (self->p_cyclesSinceLastUpdate != 0)
    {
        int32_t const PI_BY_3_Q15 = 34314;
        estimatedSpeed = PI_BY_3_Q15 / self->p_cyclesSinceLastUpdate;
    }

    estimatedSpeed = estimatedSpeed * (1000000 / IFX_MDA_CURRENTWAVEANALYSIS_F16_CFG_SAMPLING_TIME_US);
    estimatedSpeed = estimatedSpeed / IFX_MDA_CURRENTWAVEANALYSIS_F16_CFG_BASE_ELEC_SPEED_RADPS;
    Ifx_Math_Fract16 estimatedSpeedQ15 = Ifx_Math_Sat_F16_F32(estimatedSpeed);

    if (self->p_rotationDirection == Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_clockwise)
    {
        estimatedSpeedQ15 = Ifx_Math_Neg_F16(estimatedSpeedQ15);
    }

    return Ifx_Math_ExponentialSmoothing_F16_execute(&(self->p_speedSmoothingFilter), estimatedSpeedQ15);
}


static Ifx_MDA_CurrentWaveAnalysis_F16_State Ifx_MDA_CurrentWaveAnalysis_F16_p_stateFirstCrossingEvent(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_State nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent;

    /* Increment timeout counter */
    self->p_cyclesSinceLastUpdate += 1;

    /* Debounce crossing event */
    bool crossingEvent = analysisValue < 0;
    Ifx_Math_Debouncing_execute(&self->p_crossingEventDebouncer, crossingEvent);

    /* Debounce drift event */
    bool driftEvent = Ifx_MDA_CurrentWaveAnalysis_F16_p_checkDriftEvent(self, analysisValue);
    Ifx_Math_Debouncing_execute(&self->p_driftEventDebouncer, driftEvent);

    /* Transition logic */
    if (Ifx_Math_Debouncing_getOutput(&self->p_driftEventDebouncer) == true)
    {
        nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent;
        Ifx_MDA_CurrentWaveAnalysis_F16_p_updateOutput(self, true);
    }
    else if (Ifx_Math_Debouncing_getOutput(&self->p_crossingEventDebouncer) == true)
    {
        nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForSecondCrossingEvent;
    }
    else if (self->p_cyclesSinceLastUpdate >= self->param->timeout_cycles)
    {
        nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent;
        Ifx_MDA_CurrentWaveAnalysis_F16_p_updateOutput(self, false);
    }
    else
    {
        /* Do nothing */
    }

    return nextState;
}


static bool Ifx_MDA_CurrentWaveAnalysis_F16_p_checkDriftEvent(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue)
{
    self->p_analysisValueDifferenceQ15 = Ifx_Math_Sub_F16(self->p_previousAnalysisValueQ15, analysisValue);

    return self->p_analysisValueDifferenceQ15 < self->param->minimumCurrentChangeQ15;
}


static Ifx_MDA_CurrentWaveAnalysis_F16_State Ifx_MDA_CurrentWaveAnalysis_F16_p_stateSecondCrossingEvent(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_State nextState =
        Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForSecondCrossingEvent;

    /* Increment timeout counter */
    self->p_cyclesSinceLastUpdate += 1;

    /* Debounce crossing event */
    bool crossingEvent = analysisValue < 0;
    Ifx_Math_Debouncing_execute(&self->p_crossingEventDebouncer, crossingEvent);

    /* Transition logic */
    if (Ifx_Math_Debouncing_getOutput(&self->p_crossingEventDebouncer) == false)
    {
        nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent;
        Ifx_MDA_CurrentWaveAnalysis_F16_p_updateOutput(self, true);
    }
    else if (self->p_cyclesSinceLastUpdate >= self->param->timeout_cycles)
    {
        nextState = Ifx_MDA_CurrentWaveAnalysis_F16_State_waitForFirstCrossingEvent;
        Ifx_MDA_CurrentWaveAnalysis_F16_p_updateOutput(self, false);
    }
    else
    {
        /* Do nothing */
    }

    return nextState;
}


static Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus Ifx_MDA_CurrentWaveAnalysis_F16_p_debounceSyncStatus(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    bool                             inSync)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus syncStatus = Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_undefined;

    /* We need the duplicate debouncing to enable the undefined state */
    Ifx_Math_Debouncing_execute(&self->p_syncStatusDebouncerInSync, inSync);
    Ifx_Math_Debouncing_execute(&self->p_syncStatusDebouncerOutOfSync, !inSync);

    if (Ifx_Math_Debouncing_getOutput(&self->p_syncStatusDebouncerInSync))
    {
        syncStatus = Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_inSync;
    }
    else if (Ifx_Math_Debouncing_getOutput(&self->p_syncStatusDebouncerOutOfSync))
    {
        syncStatus = Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_outOfSync;
    }
    else
    {
        /* Do nothing */
    }

    return syncStatus;
}


static void Ifx_MDA_CurrentWaveAnalysis_F16_p_updateOutput(Ifx_MDA_CurrentWaveAnalysis_F16 *self, bool inSync)
{
    /* Update sync status */
    self->p_output.syncStatus = Ifx_MDA_CurrentWaveAnalysis_F16_p_debounceSyncStatus(self, inSync);

    if (self->p_output.syncStatus == Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus_inSync)
    {
        /* Calculate the estimated speed */
        self->p_output.estimatedSpeedQ15 = Ifx_MDA_CurrentWaveAnalysis_F16_p_calculateEstimatedSpeed(self);
    }
    else
    {
        self->p_output.estimatedSpeedQ15 =
            Ifx_Math_ExponentialSmoothing_F16_getPreviousValue(&(self->p_speedSmoothingFilter));
    }

    /* Update the vector index */
    Ifx_MDA_CurrentWaveAnalysis_F16_p_updateVectorIndex(self, self->p_rotationDirection);
    self->p_output.voltageAngle = Ifx_MDA_CurrentWaveAnalysis_F16_p_angleFromVectorIndex(self->p_vectorIndex);

    /* Reset debouncers */
    Ifx_Math_Debouncing_init(&self->p_crossingEventDebouncer,
        self->param->crossingEventDebounceThreshold_cycles,
        false);
    Ifx_Math_Debouncing_init(&self->p_driftEventDebouncer, self->param->crossingEventDebounceThreshold_cycles, false);

    /* Set previous analysis value to max value to ensure the next diff is not triggering a drift event */
    self->p_previousAnalysisValueQ15 = IFX_MATH_FRACT16_MAX;

    /* Reset timeout */
    self->p_cyclesSinceLastUpdate = 0;
}


static void Ifx_MDA_CurrentWaveAnalysis_F16_p_initCurrentAmplitudePi(Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    Ifx_Math_Pi_F16_Qformats piCwaQFormat = {
        .qFormatError = Ifx_Math_FractQFormat_q14, .qFormatOutput = Ifx_Math_FractQFormat_q15
    };
    Ifx_Math_Pi_F16_init(&(self->p_currentAmplitudePi), piCwaQFormat);
    Ifx_Math_Pi_F16_setPropGain(&(self->p_currentAmplitudePi), self->param->currentAmplitudePiPropGain);
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->p_currentAmplitudePi),
        self->param->currentAmplitudePiIntegGainSamplingTime);
    Ifx_Math_Pi_F16_setAntiWindupGainSamplingTime(&(self->p_currentAmplitudePi),
        self->param->currentAmplitudePiAntiWindupGainSamplingTime);
    Ifx_Math_Pi_F16_setLowerLimit(&(self->p_currentAmplitudePi), self->param->currentAmplitudePiLowerLimitQ15);
    Ifx_Math_Pi_F16_setUpperLimit(&(self->p_currentAmplitudePi), self->param->currentAmplitudePiUpperLimitQ15);
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiLowerLimit(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 lowerLimitQ15)
{
    self->param->currentAmplitudePiLowerLimitQ15 = lowerLimitQ15;
    Ifx_Math_Pi_F16_setLowerLimit(&(self->p_currentAmplitudePi), lowerLimitQ15);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiUpperLimit(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 upperLimitQ15)
{
    self->param->currentAmplitudePiUpperLimitQ15 = upperLimitQ15;
    Ifx_Math_Pi_F16_setUpperLimit(&(self->p_currentAmplitudePi), upperLimitQ15);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiPropGain(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16Q                propGain)
{
    /* Set internal parameter */
    self->param->currentAmplitudePiPropGain = propGain;

    /* Call PI controller setter */
    Ifx_Math_Pi_F16_setPropGain(&(self->p_currentAmplitudePi), propGain);

    return Ifx_Result_NoError;
}


Ifx_Math_Fract16Q Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiPropGain(Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->currentAmplitudePiPropGain;
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiIntegGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16Q                integGainSamplingTime)
{
    /* Set internal parameter */
    self->param->currentAmplitudePiIntegGainSamplingTime = integGainSamplingTime;

    /* Call PI controller setter */
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->p_currentAmplitudePi), integGainSamplingTime);

    return Ifx_Result_NoError;
}


Ifx_Math_Fract16Q Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiIntegGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->currentAmplitudePiIntegGainSamplingTime;
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiAntiWindupGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16Q                antiWindupGainSamplingTime)
{
    /* Set internal parameter */
    self->param->currentAmplitudePiAntiWindupGainSamplingTime = antiWindupGainSamplingTime;

    /* Call PI controller setter */
    Ifx_Math_Pi_F16_setAntiWindupGainSamplingTime(&(self->p_currentAmplitudePi), antiWindupGainSamplingTime);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiIntegPreviousValue(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 integPreviousValueQ15)
{
    Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->p_currentAmplitudePi), integPreviousValueQ15);

    return Ifx_Result_NoError;
}


Ifx_Math_Fract16Q Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiAntiWindupGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->currentAmplitudePiAntiWindupGainSamplingTime;
}


void Ifx_MDA_CurrentWaveAnalysis_F16_setVectorIndex(
    Ifx_MDA_CurrentWaveAnalysis_F16                  *self,
    uint32_t                                          angle,
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection)
{
    uint8_t sector = Ifx_MDA_CurrentWaveAnalysis_F16_p_sectorFromAngle(angle);

    if (rotationDirection == Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_clockwise)
    {
        /* clock wise rotation use right sector border */
        self->p_vectorIndex = sector;
    }
    else
    {
        /* counter clock wise rotation use left sector border */
        self->p_vectorIndex = (sector + 1) % 6;
    }

    self->p_output.voltageAngle = Ifx_MDA_CurrentWaveAnalysis_F16_p_angleFromVectorIndex(self->p_vectorIndex);
}


static uint8_t Ifx_MDA_CurrentWaveAnalysis_F16_p_sectorFromAngle(uint32_t angle)
{
    return (uint8_t)((angle / IFX_MATH_PI_BY_3) % 6);
}


Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setSyncStatusDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    uint32_t                         syncStatusDebounceThreshold_cycles)
{
    self->param->syncStatusDebounceThreshold_cycles = syncStatusDebounceThreshold_cycles;
    bool syncStatusDebouncerInSync = Ifx_Math_Debouncing_getOutput(&self->p_syncStatusDebouncerInSync);
    Ifx_Math_Debouncing_init(&self->p_syncStatusDebouncerInSync,
        syncStatusDebounceThreshold_cycles,
        syncStatusDebouncerInSync);
    bool syncStatusDebouncerOutOfSync = Ifx_Math_Debouncing_getOutput(&self->p_syncStatusDebouncerOutOfSync);
    Ifx_Math_Debouncing_init(&self->p_syncStatusDebouncerOutOfSync,
        syncStatusDebounceThreshold_cycles,
        syncStatusDebouncerOutOfSync);

    return Ifx_Result_NoError;
}
