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
#include "Ifx_MHA_DriverGroup_F16.h"
#include "Ifx_MHA_DriverGroup_F16_Cfg.h"

/* Math library */
#include "Ifx_Math_CurrentReconstruction.h"

/* SDK */
#include "ifx_pdl.h"
#include "mha.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Macros to define the component ID */
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTID_SOURCEID \
    ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTID_LIBRARYID \
    ((uint16_t)Ifx_ComponentID_LibraryID_mctrlHardwareAbstraction)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTID_MODULEID     (3U)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTID_COMPONENTID1 (2U)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_MAJOR   (0U)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_MINOR   (1U)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_PATCH   (0U)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_T       (4U)
#define IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_REV     (0U)

/* Value when a 16 bit timer (e.g. GPT12T6) overflows */
#define IFX_MHA_DRIVERGROUP_F16_GPT12_TIMER_OVERFLOW     (UINT16_MAX + 1)

/* 10MHz due to fPer/4 as GPT12 prescaler */
#define IFX_MHA_DRIVERGROUP_F16_GPT2_T6_CLK              (10)

/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Request to enable/disable MeasurementADC.
 *
 *  \param [inout]  self Reference to structure that contains instance data members.
 *
 *  \param [in] enable Flag for required operation
 */
static void Ifx_MHA_DriverGroup_F16_enableMeasurementADC(Ifx_MHA_DriverGroup_F16 *self, bool enable);

/**
 * \brief Request to enable/disable PatternGen.
 *
 *  \param [inout]  self Reference to structure that contains instance data members.
 *
 *  \param [in] enable Flag for required operation
 */
static void Ifx_MHA_DriverGroup_F16_enablePatternGen(Ifx_MHA_DriverGroup_F16 *self, bool enable);

/**
 * \brief Request to enable/disable BridgeDrv.
 *
 *  \param [inout]  self Reference to structure that contains instance data members.
 *
 *  \param [in] enable Flag for required operation
 */
static void Ifx_MHA_DriverGroup_F16_enableBridgeDrv(Ifx_MHA_DriverGroup_F16 *self, bool enable);

/**
 * \brief Set the speed loop period in us.
 *
 * Calculates and sets the needed reload value for GPT2 T6.
 * In case speed loop period is too long, the reload value is limited to the minimum of 0. This causes the longest
 * possible speed loop period with the configured GPT2 T6 clock frequency.
 *
 * \param speedLoopPeriod_us A period in us that is in range of the 16bit timer GPT2_T6. Range:
 * [1..UINT16_MAX/IFX_MHA_DRIVERGROUP_F16_GPT2_T6_CLK]
 *
 */
static void Ifx_MHA_DriverGroup_F16_setSpeedLoopPeriod(uint16_t speedLoopPeriod_us);

/**
 * \brief Checks if the transition of the BEMFADC's state machine, from state 'initialize angle
 * estimation' to 'continuous estimation', has taken place.
 * For this decision, it checks the provided parameters.
 *
 * \param [in] stateBeforeSmExecution BEMFADC's state, before its state machine was executed.
 * \param [in] stateAfterSmExecution BEMFADC's state, after its state machine was executed.
 * \return true: state transition was done
 *         false: state transition was not done
 */
static inline bool Ifx_MHA_DriverGroup_F16_isTransitionToContinuousEstimationDone(
    Ifx_Math_BEMFADC_F16_State stateBeforeSmExecution,
    Ifx_Math_BEMFADC_F16_State stateAfterSmExecution);

/**
 * \brief Executes the state machine of the BEMFADC and sets the initialSpeedAngleAvailable flag, if its
 * transition to continuous estimation is done.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 * \param [in] speedQ15 Motor speed, normalized represented in Q15
 */
static inline void Ifx_MHA_DriverGroup_F16_executeBemfAdc(
    Ifx_MHA_DriverGroup_F16 *const self,
    Ifx_Math_Fract16               speedQ15);

/**
 * \brief Provides the rotation direction to the BEMFADC.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 * \param [inout] bemfComparatorsState State of the BEMF comparators component
 *
 */

/**
 * \brief Convert a period in microseconds to GPT2 T6 timer ticks based on a given GPT2 frequency.
 *
 * \param period_us The period in microseconds to convert to ticks.
 * \param frequencyGPT2_Mhz The frequency of the GPT2 timer in MHz. Range: [1...60]
 *
 * \return The number of timer ticks required to achieve the specified period.
 */
static uint32_t Ifx_MHA_DriverGroup_F16_convertPeriodUsToGPT2T6Ticks(uint16_t period_us, uint8_t frequencyGPT2_Mhz);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Component ID */
static const Ifx_ComponentID      Ifx_MHA_DriverGroup_F16_componentID = {
    .sourceID     = IFX_MHA_DRIVERGROUP_F16_COMPONENTID_SOURCEID,
    .libraryID    = IFX_MHA_DRIVERGROUP_F16_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_MHA_DRIVERGROUP_F16_COMPONENTID_MODULEID,
    .componentID1 = IFX_MHA_DRIVERGROUP_F16_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_MHA_DRIVERGROUP_F16_COMPONENTID_COMPONENTID2,
};


/* Component Version */
static const Ifx_ComponentVersion Ifx_MHA_DriverGroup_F16_componentVersion = {
    .major = IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_MAJOR,
    .minor = IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_MINOR,
    .patch = IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_PATCH,
    .t     = IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_T,
    .rev   = IFX_MHA_DRIVERGROUP_F16_COMPONENTVERSION_REV
};
/* *INDENT-ON* */
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
/* Function to get the component ID */
void Ifx_MHA_DriverGroup_F16_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_MHA_DriverGroup_F16_componentID;
}


/* Function to get the component version */
void Ifx_MHA_DriverGroup_F16_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_MHA_DriverGroup_F16_componentVersion;
}


void Ifx_MHA_DriverGroup_F16_initModules(Ifx_MHA_DriverGroup_F16 *const self, Ifx_Math_BEMFADC_F16_Param *const param)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_init(&(self->measurementADC));
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_init(&(self->bridgeDrv));
    Ifx_MHA_PatternGen_F16_TLE994x_5x_init(&(self->patternGen));
    Ifx_MHA_DriverGroup_F16_setSpeedLoopPeriod(IFX_MHA_DRIVERGROUP_F16_CFG_SPEED_LOOP_PERIOD_US);
    Ifx_Math_BEMFADC_F16_init(&(self->bemfAdc), param);
}


void Ifx_MHA_DriverGroup_F16_calculateBEMFVoltageFastTask(
    Ifx_MHA_DriverGroup_F16 *const self,
    Ifx_Math_Fract16               speedQ15)
{
    Ifx_MHA_DriverGroup_F16_executeBemfAdc(self, speedQ15);
    Ifx_Math_BEMFADC_F16_Output bemfAdcOutput;
    Ifx_Math_BEMFADC_F16_getOutput(&(self->bemfAdc), &bemfAdcOutput);

    /* Set the BEMF voltage in the output structure */
    self->p_output.bemfVoltage.angle     = bemfAdcOutput.bemfVoltage.angle;
    self->p_output.bemfVoltage.amplitude = bemfAdcOutput.bemfVoltage.amplitude;
}


static inline void Ifx_MHA_DriverGroup_F16_executeBemfAdc(
    Ifx_MHA_DriverGroup_F16 *const self,
    Ifx_Math_Fract16               speedQ15)
{
    /* Get the state of the BEMFADC state machine right before its execution */
    Ifx_Math_BEMFADC_F16_State bemfAdcStateBeforeExecution = Ifx_Math_BEMFADC_F16_getState(&(self->bemfAdc));

    /* Execute the BEMFADC state machine */
    Ifx_Math_BEMFADC_F16_execute(&(self->bemfAdc), self->measurementADC.p_output.bemfVoltagesQ15, speedQ15);

    /* Get the state of the BEMFADC state machine right after its execution */
    Ifx_Math_BEMFADC_F16_State bemfAdcState = Ifx_Math_BEMFADC_F16_getState(&(self->bemfAdc));

    /* The initial speed is ready to be initialized in upper level software */
    if (Ifx_MHA_DriverGroup_F16_isTransitionToContinuousEstimationDone(bemfAdcStateBeforeExecution, bemfAdcState))
    {
        self->p_output.initialSpeedAngleAvailable = true;
    }
}


static inline bool Ifx_MHA_DriverGroup_F16_isTransitionToContinuousEstimationDone(
    Ifx_Math_BEMFADC_F16_State stateBeforeSmExecution,
    Ifx_Math_BEMFADC_F16_State stateAfterSmExecution)
{
    bool transitionDone;

    if ((stateBeforeSmExecution == Ifx_Math_BEMFADC_F16_State_measureDeltaAngleOverTime)
        && (stateAfterSmExecution == Ifx_Math_BEMFADC_F16_State_continuousEstimation))
    {
        transitionDone = true;
    }
    else
    {
        transitionDone = false;
    }

    return transitionDone;
}


void Ifx_MHA_DriverGroup_F16_calculateBEMFVoltageSlowTask(
    Ifx_MHA_DriverGroup_F16 *const self,
    Ifx_Math_Fract16               speedQ15)
{
    /* Function is empty when underlying BEMFADC component is used. */
    (void)self;
    (void)speedQ15;
}


static void Ifx_MHA_DriverGroup_F16_setSpeedLoopPeriod(uint16_t speedLoopPeriod_us)
{
    uint16_t reloadValue           = 0U;
    uint32_t speedLoopPeriod_ticks = Ifx_MHA_DriverGroup_F16_convertPeriodUsToGPT2T6Ticks(speedLoopPeriod_us,
        IFX_MHA_DRIVERGROUP_F16_GPT2_T6_CLK);

    if (speedLoopPeriod_ticks < IFX_MHA_DRIVERGROUP_F16_GPT12_TIMER_OVERFLOW)
    {
        /* Calculate GPT12 T6 reload value in ticks for up counting timer configuration. Interrupt for T6 is generated
         * when the timer overflows from 0xFFFF to 0x0000. */
        reloadValue = (uint16_t)((uint32_t)IFX_MHA_DRIVERGROUP_F16_GPT12_TIMER_OVERFLOW - speedLoopPeriod_ticks);
    }

    ifx_gpt12_timer_val_set(GPT12, IFX_GPT12_TIMER_CAPREL, reloadValue);
}


void Ifx_MHA_DriverGroup_F16_enableModules(Ifx_MHA_DriverGroup_F16 *self, bool enable)
{
    Ifx_MHA_DriverGroup_F16_enablePatternGen(self, enable);
    Ifx_MHA_DriverGroup_F16_enableMeasurementADC(self, enable);
    Ifx_MHA_DriverGroup_F16_enableBridgeDrv(self, enable);
}


void Ifx_MHA_DriverGroup_F16_enableModulesForBemfSensing(Ifx_MHA_DriverGroup_F16 *const self, bool enable)
{
    Ifx_MHA_PatternGen_F16_TLE994x_5x_setIdle(&(self->patternGen), enable);
    Ifx_Math_BEMFADC_F16_enable(&(self->bemfAdc), enable);
}


static void Ifx_MHA_DriverGroup_F16_enableMeasurementADC(Ifx_MHA_DriverGroup_F16 *self, bool enable)
{
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status  bridgeDrvStatus;
    Ifx_MHA_PatternGen_F16_TLE994x_5x_Status patternGenStatus;
    bridgeDrvStatus  = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getStatus(&(self->bridgeDrv));
    patternGenStatus = Ifx_MHA_PatternGen_F16_TLE994x_5x_getStatus(&self->patternGen);

    if ((enable == true)
        && (patternGenStatus.state == Ifx_MHA_PatternGen_F16_TLE994x_5x_State_on))
    {
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_enable(&(self->measurementADC), true);
    }
    else if ((enable == false)
             && (bridgeDrvStatus.state == Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off))
    {
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_enable(&(self->measurementADC), false);
    }
    else
    {
        /* Do nothing */
    }
}


static void Ifx_MHA_DriverGroup_F16_enablePatternGen(Ifx_MHA_DriverGroup_F16 *self, bool enable)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status measurementADCStatus;
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status      bridgeDrvStatus;
    measurementADCStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getStatus(&self->measurementADC);
    bridgeDrvStatus      = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getStatus(&(self->bridgeDrv));

    if (enable == true)
    {
        Ifx_MHA_PatternGen_F16_TLE994x_5x_enable(&(self->patternGen), true);
    }
    else if ((bridgeDrvStatus.state == Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off)
             && (measurementADCStatus.state == Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off))
    {
        Ifx_MHA_PatternGen_F16_TLE994x_5x_enable(&(self->patternGen), false);
    }
    else
    {
        /* Do nothing */
    }
}


static void Ifx_MHA_DriverGroup_F16_enableBridgeDrv(Ifx_MHA_DriverGroup_F16 *self, bool enable)
{
    Ifx_MHA_PatternGen_F16_TLE994x_5x_Status     patternGenStatus;
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status measurementADCStatus;
    patternGenStatus     = Ifx_MHA_PatternGen_F16_TLE994x_5x_getStatus(&self->patternGen);
    measurementADCStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getStatus(&self->measurementADC);

    if (enable == false)
    {
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_enable(&(self->bridgeDrv), false);
    }
    else if ((enable == true)
             && (patternGenStatus.state == Ifx_MHA_PatternGen_F16_TLE994x_5x_State_on)
             && (measurementADCStatus.state == Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_on))
    {
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_enable(&(self->bridgeDrv), true);
    }
    else
    {
        /* Do nothing */
    }
}


bool Ifx_MHA_DriverGroup_F16_checkFaults(Ifx_MHA_DriverGroup_F16 *self)
{
    bool faultStatusRet = false;

    if (Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getStatus(&(self->bridgeDrv)).state ==
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_fault)
    {
        faultStatusRet = true;
    }
    else if (Ifx_MHA_PatternGen_F16_TLE994x_5x_getStatus(&(self->patternGen)).state ==
             Ifx_MHA_PatternGen_F16_TLE994x_5x_State_fault)
    {
        faultStatusRet = true;
    }
    else if (Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getStatus(&(self->measurementADC)).state ==
             Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault)
    {
        faultStatusRet = true;
    }
    else
    {
        faultStatusRet = false;
    }

    return faultStatusRet;
}


void Ifx_MHA_DriverGroup_F16_measureAndReconstruct(
    Ifx_MHA_DriverGroup_F16            *self,
    Ifx_Math_CurrentReconstruction_info currentReconstructionInfo)
{
    /* Variable declaration */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Output measurementADCOutput;

    /* Get measured shunt currents and DC link voltage */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_execute(&(self->measurementADC));
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getOutput(&(self->measurementADC), &measurementADCOutput);
    self->p_output.dcLinkVoltageQ15    = measurementADCOutput.dcLinkVoltageQ15;
    self->p_output.shuntCurrentsQ15[0] = measurementADCOutput.shuntCurrentsQ15[0];
    self->p_output.shuntCurrentsQ15[1] = measurementADCOutput.shuntCurrentsQ15[1];

    /* Reconstruct three phase currents from measured shunt currents */
    self->p_output.currentsUVW = Ifx_Math_CurrentReconstruction_F16(currentReconstructionInfo,
        measurementADCOutput.shuntCurrentsQ15);
}


static uint32_t Ifx_MHA_DriverGroup_F16_convertPeriodUsToGPT2T6Ticks(uint16_t period_us, uint8_t frequencyGPT2_Mhz)
{
    uint8_t  prescalerGPT12T6      = 1U << GPT12->T6CON.bit.T6I;
    uint32_t speedLoopPeriod_ticks = (uint32_t)frequencyGPT2_Mhz * (uint32_t)period_us;
    speedLoopPeriod_ticks = speedLoopPeriod_ticks / (uint32_t)prescalerGPT12T6;

    return speedLoopPeriod_ticks;
}
