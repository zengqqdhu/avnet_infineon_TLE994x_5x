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
#include "Ifx_MS_FocSolution_F16_speedControl.h"

#include "Ifx_MS_FocSolution_F16.h"
#include "Ifx_MS_FocSolution_F16_Cfg.h"
#include "Ifx_MS_FocSolution_F16_private.h"
#include "Ifx_MS_FocSolution_F16_smoothTransition.h"

/* C library */
#include "stddef.h"

/* Math library includes */
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Clarke.h"
#include "Ifx_Math_Park.h"
#include "Ifx_Math_PolarToCart.h"
#include "Ifx_MDA_CurrentWaveAnalysis_F16.h"

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
static void        Ifx_MS_FocSolution_F16_stateMachine(Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16 speedQ15,
                                                       Ifx_Math_CmpFract16 currentsDqRef);

/* State functions called by Ifx_MS_FocSolution_F16_stateMachine function */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateInit(Ifx_MS_FocSolution_F16* self);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateOff(Ifx_MS_FocSolution_F16* self,
                                                                           bool faultStatus);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensing(
    Ifx_MS_FocSolution_F16* self, bool faultStatus);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFly(Ifx_MS_FocSolution_F16* self,
                                                                                     bool faultStatus);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateFault(Ifx_MS_FocSolution_F16* self);

/* Functions called by Ifx_MS_FocSolution_F16_stateOff */

static inline bool Ifx_MS_FocSolution_F16_checkTransitionOffToZeroVoltageCurrentSensing(Ifx_MS_FocSolution_F16* self);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleTransitionOffToZeroVoltageCurrentSensing(
    Ifx_MS_FocSolution_F16* self);

static inline bool Ifx_MS_FocSolution_F16_checkTransitionOffToCatchOnTheFly(Ifx_MS_FocSolution_F16* self);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleTransitionOffToCatchOnTheFly(
    Ifx_MS_FocSolution_F16* self);

static inline void Ifx_MS_FocSolution_F16_stateOffHandleEnable(Ifx_MS_FocSolution_F16* self,
                                                               bool enableDriverGroupModules,
                                                               bool enableDriverGroupModulesForBemfSensing,
                                                               bool enableModulator);

/* Functions called by Ifx_MS_FocSolution_F16_stateRun */

/* Apply the Math Limit and AccelLimit components on the input speed and set the rate limited speed accordingly */
static inline void Ifx_MS_FocSolution_F16_limitSpeed(Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16 speedQ15);

/* Execute the sub-state machine */
static inline void Ifx_MS_FocSolution_F16_subStateMachine(Ifx_MS_FocSolution_F16          * self,
                                                          Ifx_Math_CmpFract16               currentsDqRef);

/* State functions called by Ifx_MS_FocSolution_F16_subStateMachine function */
static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateOpenLoop(Ifx_MS_FocSolution_F16* self,
                                                                                      Ifx_MDA_IToFController_F16_Output
                                                                                      iToFOutput,
                                                                                      Ifx_Math_CmpFract16
                                                                                      currentsDqRef);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateOpenLoopExit(
    Ifx_MS_FocSolution_F16* self, uint32_t transitionMode);

/* API to initialize the iToF angle and to set the dq ref. currents, based on the ref. speed. The d current command is
 * directly set to the IToF reference d current, and the q current command is determined by calling setQCommand.
 * Additionally, update the previousQCommand variable. */
static inline void Ifx_MS_FocSolution_F16_setDqCommand(Ifx_MS_FocSolution_F16* self, Ifx_MDA_IToFController_F16_Output
                                                       iToFOutput);

/* API to set the q current command based on the rate limited speed. First executes the Math RateLimit component to
 * limit the rate of change of the q current command. Then it sets the q current command to the output of the RateLimit,
 * respectively to the negated output in case the rate limited speed is negative. Additionally, calls
 * detectQCommandZeroCross to check whether the Q command changed its sign. */
static inline void Ifx_MS_FocSolution_F16_setQCommand(Ifx_MS_FocSolution_F16* self, Ifx_MDA_IToFController_F16_Output
                                                      iToFOutput);

/* API to detect current Q command sign change */
static inline void Ifx_MS_FocSolution_F16_detectQCommandZeroCross(Ifx_MS_FocSolution_F16* self);

/* Check if qVoltage and/or torque are saturated */
static inline void Ifx_MS_FocSolution_F16_checkAntiWindupStatus(
    Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16 refTorque, Ifx_Math_Fract16 limitedRefTorque);

/* Check if torque is saturated */
static inline Ifx_Math_Pi_F16_AntiWindupCtrl Ifx_MS_FocSolution_F16_getTorqueSatStatus(Ifx_Math_Fract16
                                                                                       refTorque,
                                                                                       Ifx_Math_Fract16
                                                                                       limitedRefTorque);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoop(Ifx_MS_FocSolution_F16* self,
                                                                                        Ifx_Math_CmpFract16
                                                                                        currentsDqRef);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopHandleTransitions(
    Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16 estimatedSpeedAbsQ15);           

static inline bool Ifx_MS_FocSolution_F16_isInSmoothTransitionDownCalc(Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16
                                                                       estimatedSpeedAbsQ15);                  

static inline void Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisEntry(
    Ifx_MS_FocSolution_F16* self);

static inline void Ifx_MS_FocSolution_F16_initCurrentWaveAnalysisInternalState(Ifx_MS_FocSolution_F16* self);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysis(
    Ifx_MS_FocSolution_F16* self,
    Ifx_Math_CmpFract16 currentsDqRef);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisIdle(
    Ifx_MS_FocSolution_F16* self);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisToClosedLoop(
    Ifx_MS_FocSolution_F16* self);

static inline void Ifx_MS_FocSolution_F16_storeAndSetCalcModeForCurrentWaveAnalysis(Ifx_MS_FocSolution_F16* self);

static inline void Ifx_MS_FocSolution_F16_subStateClosedLoopEntry(
    Ifx_MS_FocSolution_F16* self);
/* Implements the transition from closedLoop to openLoopReset and sets/resets the following:
 *  - IToF previous angle to last flux estimator angle
 *  - Acceleration Limit state to the last estimated speed
 *  - Acceleration Limit ramp up/down rates to open loop
 * Additionally, it stores the last ref. q current to calculate the slope in subStateTransitDown, and resets the
 * transition counter. It returns the next state transitionDown in case smooth transition is enabled, or openLoop if
 * disabled. */
static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopExit(
    Ifx_MS_FocSolution_F16* self);

static inline void Ifx_MS_FocSolution_F16_configureAccelLimitAtClosedLoopExit(Ifx_MS_FocSolution_F16* self);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopExitByStartupAlgorithm(
    Ifx_MS_FocSolution_F16* self);

static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopExitToIToF(
    Ifx_MS_FocSolution_F16* self, uint32_t transitionMode);

/* Check if all modules are in the on state */
static inline bool Ifx_MS_FocSolution_F16_checkModulesStateOn(Ifx_MS_FocSolution_F16* self);

/**
 * \brief Check if all modules are in the correct state for BEMF sensing
 *
 * Checks if the components of driver group and modulator are in the correct state for BEMF sensing.
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * */
static inline bool Ifx_MS_FocSolution_F16_checkModulesStateForBemfSensing(Ifx_MS_FocSolution_F16* self);

/* Calculate the speed error and execute the PI controller */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_executeSpeedPi(Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16
                                                                     estimatedSpeedQ15);

/**
 * \brief Check and process clear fault requests
 *
 * Resets the clearFault request once it has been propagated to all underlying components and requests a clearFault
 * of FocSolution itself in case it is in fault state.
 *
 * Inputs and outputs of this API:
 *     [in] self->p_status.state
 *     [inout] self->p_clearFault
 *     [out] self->p_clearFaultIsRequested
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MS_FocSolution_F16_checkAndProcessClearFault(Ifx_MS_FocSolution_F16* self);

/* Calculate the reference torque from the output of the speed PI controller and the speed precontrol if is enabled.
 * If the speed precontrol is not enabled, just the output of the PI controller is used and the speed state of speed
 * precontrol is reset with the last reference speed. */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_calcRefTorque(Ifx_MS_FocSolution_F16* self, Ifx_Math_Fract16
                                                                    estimatedSpeedQ15);

/* State transition functions called by Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensing */

/* Implements the transition from ZeroVoltageWithCurrentSensing to Off. Calls localEnable to disable all underlying
 * modules, checkModulesStateOff to check whether all underlying modules are in off state and returns the nextState
 * accordingly. */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensingToOff(
    Ifx_MS_FocSolution_F16* self);

/**
 * \brief Check the transition from zeroVoltageWithCurrentSensing to run
 * 
 * \param [inout] self Reference to structure that contains instance data members
 * \return Boolean flag whether transition conditions are met
 */
static inline bool Ifx_MS_FocSolution_F16_checkTransitionZeroVoltageWithCurrentSensingToRun(
    Ifx_MS_FocSolution_F16* self);

/* Implements the transition from ZeroVoltageWithCurrentSensing to Run. Updates the control mode using getControlMode,
 * sets the open loop ramp up/down rates of the Math AccelLimit component, initializes the substate machine to openLoop,
 * enables the FluxEstimator component and returns the nextState run. */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensingToRun(
    Ifx_MS_FocSolution_F16* self);

/**
 * \brief Decrement the braking cycles with underflow check
 * 
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MS_FocSolution_F16_decrementBrakingCycles(Ifx_MS_FocSolution_F16* self);

/* State transition functions called by Ifx_MS_FocSolution_F16_stateRampDown */

/* Implement the check for the transition condition from state RampDown to state ZeroVoltageCurrentSensing. */
static inline bool Ifx_MS_FocSolution_F16_checkTransitionRampDownToZeroVoltageCurrentSensing(
    Ifx_MS_FocSolution_F16* self);

/* Implement the check for the transition condition from state RampDown to state CatchOnTheFly. */
static inline bool Ifx_MS_FocSolution_F16_checkTransitionRampDownToCatchOnTheFly(Ifx_MS_FocSolution_F16* self);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleTransitionRampDownToCatchOnTheFly(
    Ifx_MS_FocSolution_F16* self);


/* State transition functions called by Ifx_MS_FocSolution_F16_stateCatchOnTheFly */

/* Implements the transition from CatchOnTheFly to Off. Calls localEnable to disable all underlying
 * modules, checkModulesStateOff to check whether all underlying modules are in off state and returns the nextState
 * accordingly. */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToOff(
    Ifx_MS_FocSolution_F16* self);

/* Implements the transition from CatchOnTheFly to Run. It disables the BEMF components, enables
 * the Modulator, and prepares the transition to Run state. */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToRun(
    Ifx_MS_FocSolution_F16* self);

/* Implements the transition from the CatchOnTheFly to ZeroVoltageWithCurrentSensing, 
 * in case the absolute value of estimated speed is less or equal with the catchOnTheFlySpeedThreshold. 
 * It disables the BEMF components, enables the modulator and 
 * initializes the braking counter to the statically configured value. */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToZeroVoltageWithCurrentSensing(
    Ifx_MS_FocSolution_F16* self);

/* Implements the entry actions of state Run. It resets the speed PI controller, the FOC controller and sectorNumber. */
static inline void Ifx_MS_FocSolution_F16_stateRunEntry(Ifx_MS_FocSolution_F16* self);

/* Handles the subState before transitioning from the CatchOnTheFly or ZeroVoltageWithCurrentSensing to the Run state. */
static inline void Ifx_MS_FocSolution_F16_handleSubstateOnRunEntry(Ifx_MS_FocSolution_F16* self);

/* The Q current PI should be aligned with the BEMF voltage, only in case the DQ decoupling is disabled. */
static inline void Ifx_MS_FocSolution_F16_alignQCurrentPi(Ifx_MS_FocSolution_F16* self, bool dqDecouplingEnable);

/* Sets the acceleration limits based on the subState. */
static inline void Ifx_MS_FocSolution_F16_setAccelLimitsBySubState(Ifx_MS_FocSolution_F16* self);

/* Implements the entry actions of state CatchOnTheFly. It enables the flux estimator. */
static inline void Ifx_MS_FocSolution_F16_stateCatchOnTheFlyEntry(Ifx_MS_FocSolution_F16* self);

static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateRun(Ifx_MS_FocSolution_F16* self,
                                                                           Ifx_Math_Fract16 speedQ15,
                                                                           bool faultStatus,
                                                                           Ifx_Math_CmpFract16 currentsDqRef);
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateRampDown(Ifx_MS_FocSolution_F16* self,
                                                                                bool faultStatus,
                                                                                Ifx_Math_CmpFract16 currentsDqRef);

/* Functions called by Ifx_MS_FocSolution_F16_stateFault */

/* Check if all faults of the underlying module are successfully cleared */
static inline bool Ifx_MS_FocSolution_F16_faultSuccessfullyCleared(Ifx_MS_FocSolution_F16* self);

/* Returns true if any module has a clear fault pending and false otherwise */
static inline bool Ifx_MS_FocSolution_F16_anyClearFaultIsPending(Ifx_MS_FocSolution_F16* self);

/* Check if all modules are in the off state */
static inline bool Ifx_MS_FocSolution_F16_checkModulesStateOff(Ifx_MS_FocSolution_F16* self);

/* Reset the previous values of this component and underlying components to their initial values. Reset the rate limited
 * input speed and the previous current reconstruction info directly and reset the Q current command to the initial
 * startup current. Reset the underlying components by calling their respective APIs, this includes:
 *  - Low Pass Filters of the flux estimator
 *  - PLL of the flux estimator
 *  - Speed PI controller
 *  - FocController
 *  - Acceleration Limiter
 *  - Rate Limiter (reset to the initial startup current) */
static void Ifx_MS_FocSolution_F16_reset(Ifx_MS_FocSolution_F16* self);

/* API to enable / disable all the modules */
static void Ifx_MS_FocSolution_F16_localEnable(Ifx_MS_FocSolution_F16* self, bool enable);

/* Fault check for all the modules */
static bool Ifx_MS_FocSolution_F16_faultStatus(Ifx_MS_FocSolution_F16* self);

/* Functions called by Ifx_MS_FocSolution_F16_stateFault() */
/* Requests a clear fault of the underlying modules */
static inline bool Ifx_MS_FocSolution_F16_clearModuleFaults(Ifx_MS_FocSolution_F16* self);
static inline bool Ifx_MS_FocSolution_F16_clearModuleFaultsMHA(Ifx_MS_FocSolution_F16* self);
static inline void Ifx_MS_FocSolution_F16_clearModuleFaultsMAS(Ifx_MS_FocSolution_F16* self);

/* Increment the "catchOnTheFlyTimer", until the maximum value is reached */
static inline void Ifx_MS_FocSolution_F16_incrementCatchOnTheFlyTimer(Ifx_MS_FocSolution_F16* self);
/* Determine the next state from "CatchOnTheFly" state, when the "enableControl" is set to true */
static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleCatchOnTheFlyEnableControl(
    Ifx_MS_FocSolution_F16* self);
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
void Ifx_MS_FocSolution_F16_executeSpeedControl(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        speedQ15,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_MS_FocSolution_F16_checkAndProcessClearFault(self);
    // Ifx_MHA_DriverGroup_F16_executeBridgeDriver(self->driverGroup);
    Ifx_MS_FocSolution_F16_stateMachine(self, speedQ15, currentsDqRef);
}


static inline void Ifx_MS_FocSolution_F16_checkAndProcessClearFault(Ifx_MS_FocSolution_F16 *self)
{
    if (self->speedControl.p_clearFault == true)
    {
        /* Request to clear the faults of the underlying components  no matter whether FocSolution is in fault state or
         * not to make sure that the fault bits of the underlying components can be cleared */
        bool clearFaultPropagated = Ifx_MS_FocSolution_F16_clearModuleFaults(self);

        if (self->p_status.state == Ifx_MS_FocSolution_F16_State_fault)
        {
            /* Request to clear the fault state of FocSolution itself */
            self->speedControl.p_clearFaultIsRequested = true;
        }

        /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "False positive, the controlling expression is not invariant,
         * depending on the target platform MHA the if condition can be true or false." */
        if (clearFaultPropagated == true)
        {
            self->speedControl.p_clearFault = false;
        }
    }
}


/* polyspace +2 CODE-METRIC:CALLS [Justified:Low] "Violation is accepted because splitting the switch-case for calling
 * the different state-specific functions would compromise the readability and maintainability of the code." */
static inline void Ifx_MS_FocSolution_F16_stateMachine(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        speedQ15,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_MS_FocSolution_F16_State previousState = self->p_status.state;
    Ifx_MS_FocSolution_F16_State nextState;
    bool                         faultStatus   = Ifx_MS_FocSolution_F16_faultStatus(self);

    switch (previousState)
    {
        default:
        case Ifx_MS_FocSolution_F16_State_init:
            nextState = Ifx_MS_FocSolution_F16_stateInit(self);
            break;

        case Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing:
            nextState = Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensing(self, faultStatus);
            break;

        case Ifx_MS_FocSolution_F16_State_catchOnTheFly:
            nextState = Ifx_MS_FocSolution_F16_stateCatchOnTheFly(self, faultStatus);
            break;

        case Ifx_MS_FocSolution_F16_State_run:
            nextState = Ifx_MS_FocSolution_F16_stateRun(self, speedQ15, faultStatus, currentsDqRef);
            break;

        case Ifx_MS_FocSolution_F16_State_off:
            nextState = Ifx_MS_FocSolution_F16_stateOff(self, faultStatus);
            break;

        case Ifx_MS_FocSolution_F16_State_fault:
            nextState = Ifx_MS_FocSolution_F16_stateFault(self);
            break;

        case Ifx_MS_FocSolution_F16_State_rampDown:
            nextState = Ifx_MS_FocSolution_F16_stateRampDown(self, faultStatus, currentsDqRef);
            break;
    }

    self->p_status.state = nextState;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateInit(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState;

    if (Ifx_MS_FocSolution_F16_checkModulesStateOff(self) == true)
    {
        nextState = Ifx_MS_FocSolution_F16_State_off;
    }
    else
    {
        nextState = Ifx_MS_FocSolution_F16_State_init;
    }

    return nextState;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateOff(
    Ifx_MS_FocSolution_F16 *self,
    bool                    faultStatus)
{
    Ifx_MS_FocSolution_F16_State nextState;

    /* Reset previous values */
    Ifx_MS_FocSolution_F16_reset(self);

    /* Use flags instead of calling the functions directly to ensure that the modules to be enabled will be disabled
     * again in case the conditions for transition to zeroVoltageWithCurrentSensing are valid for one cycle but become
     * invalid again in the next execution cycle */
    bool enableDriverGroupModules               = false;
    bool enableDriverGroupModulesForBemfSensing = false;
    bool enableModulator                        = false;

    if (faultStatus == true)
    {
        Ifx_MDA_FluxEstimator_F16_configMode(&(self->fluxEstimator), Ifx_MDA_FluxEstimator_F16_Mode_disable);
        nextState = Ifx_MS_FocSolution_F16_State_fault;
    }
    else if (Ifx_MS_FocSolution_F16_checkTransitionOffToZeroVoltageCurrentSensing(self))
    {
        enableDriverGroupModules = true;
        enableModulator          = true;
        nextState                = Ifx_MS_FocSolution_F16_handleTransitionOffToZeroVoltageCurrentSensing(self);
    }
    else if (Ifx_MS_FocSolution_F16_checkTransitionOffToCatchOnTheFly(self))
    {
        enableDriverGroupModules               = true;
        enableDriverGroupModulesForBemfSensing = true;
        nextState                              = Ifx_MS_FocSolution_F16_handleTransitionOffToCatchOnTheFly(self);
    }
    else
    {
        nextState = Ifx_MS_FocSolution_F16_State_off;
    }

    Ifx_MS_FocSolution_F16_stateOffHandleEnable(self,
        enableDriverGroupModules,
        enableDriverGroupModulesForBemfSensing,
        enableModulator);

    return nextState;
}


static inline bool Ifx_MS_FocSolution_F16_checkTransitionOffToZeroVoltageCurrentSensing(Ifx_MS_FocSolution_F16 *self)
{
    bool conditionsOK;

    if ((self->speedControl.p_enablePowerStage == true)
        && (self->param->standbyMode == Ifx_MS_FocSolution_F16_StandbyMode_zeroVoltageCurrentSensing))
    {
        conditionsOK = true;
    }
    else
    {
        conditionsOK = false;
    }

    return conditionsOK;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleTransitionOffToZeroVoltageCurrentSensing(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState = Ifx_MS_FocSolution_F16_State_off;

    if (Ifx_MS_FocSolution_F16_checkModulesStateOn(self) == true)
    {
        /* reset the braking cycles in order to be able to transit from "off" to "zeroVoltage" state without having
         * unintended remaining braking cycles, which could potentially prevent the transition from "zeroVoltage" to the
         * "run" state */
        self->p_catchOnTheFlyBrakingCycles = 0U;
        nextState                          = Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing;
    }

    return nextState;
}


static inline bool Ifx_MS_FocSolution_F16_checkTransitionOffToCatchOnTheFly(Ifx_MS_FocSolution_F16 *self)
{
    bool conditionsOK;

    if ((self->speedControl.p_enablePowerStage == true)
        && (self->param->standbyMode == Ifx_MS_FocSolution_F16_StandbyMode_tristateCatchOnTheFly))
    {
        conditionsOK = true;
    }
    else
    {
        conditionsOK = false;
    }

    return conditionsOK;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleTransitionOffToCatchOnTheFly(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState = Ifx_MS_FocSolution_F16_State_off;

    if (Ifx_MS_FocSolution_F16_checkModulesStateForBemfSensing(self) == true)
    {
        nextState = Ifx_MS_FocSolution_F16_State_catchOnTheFly;
        Ifx_MS_FocSolution_F16_stateCatchOnTheFlyEntry(self);
    }

    return nextState;
}


static inline void Ifx_MS_FocSolution_F16_stateOffHandleEnable(
    Ifx_MS_FocSolution_F16 *self,
    bool                    enableDriverGroupModules,
    bool                    enableDriverGroupModulesForBemfSensing,
    bool                    enableModulator)
{
    bool          driverGroupIsInOnState;
    // Init PWM
    const percent pwm_off = {0, 0, 0, 0, 0, 0};
    Ifx_MHA_setPWM(self->mha, &pwm_off);
    Ifx_MHA_setBridgeDriverMode(self->mha, enableDriverGroupModules ? BDRV_MODE_ON : BDRV_MODE_OFF);

#if IFX_MHA_FEATURE_BEMF_COMP == IFX_MHA_FEATURE_ENABLED
    Ifx_MHA_enableBemfComparators(self->mha, enableDriverGroupModulesForBemfSensing);
#endif
    Ifx_MAS_Modulator_F16_enable(&(self->modulator), enableModulator);
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateRun(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        speedQ15,
    bool                    faultStatus,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_MS_FocSolution_F16_State nextState;

    /* Perform speed and acceleration limit */
    Ifx_MS_FocSolution_F16_limitSpeed(self, speedQ15);

    if (faultStatus == true)
    {
        Ifx_MDA_FluxEstimator_F16_configMode(&(self->fluxEstimator), Ifx_MDA_FluxEstimator_F16_Mode_disable);
        nextState = Ifx_MS_FocSolution_F16_State_fault;
    }
    else if ((self->speedControl.p_enableControl == false)
             || (self->speedControl.p_enablePowerStage == false))
    {
#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)

        self->p_transitionCounter_cycles = 0U;
#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
        nextState                        = Ifx_MS_FocSolution_F16_State_rampDown;
    }
    else
    {
        Ifx_MS_FocSolution_F16_subStateMachine(self, currentsDqRef);
        nextState = Ifx_MS_FocSolution_F16_State_run;
    }

    return nextState;
}


static inline void Ifx_MS_FocSolution_F16_limitSpeed(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16 speedQ15)
{
    Ifx_Math_Fract16 limSpeed;

    /* Limit input speed */
    limSpeed = Ifx_Math_Limit_F16_execute(&(self->speedControl.speedLimit), speedQ15);

    /* Limit acceleration */
    self->rateLimitInSpeedQ15 = Ifx_Math_AccelLimit_F16_execute(&(self->accelerationLimit), limSpeed);
}


static inline void Ifx_MS_FocSolution_F16_subStateMachine(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_MS_FocSolution_F16_SubState   previousSubState = self->p_status.subState;
    Ifx_MS_FocSolution_F16_SubState   nextSubState;
    Ifx_MDA_IToFController_F16_Output iToFOutput;
    Ifx_MDA_IToFController_F16_getOutput(&(self->iToF), &iToFOutput);

    switch (previousSubState)
    {
        default:
        case Ifx_MS_FocSolution_F16_SubState_openLoop:
            nextSubState = Ifx_MS_FocSolution_F16_subStateOpenLoop(self, iToFOutput, currentsDqRef);
            break;

#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)

        case Ifx_MS_FocSolution_F16_SubState_transitionUp:
            nextSubState = Ifx_MS_FocSolution_F16_subStateTransitUp(self, iToFOutput, currentsDqRef);
            break;

#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
        case Ifx_MS_FocSolution_F16_SubState_closedLoop:
            nextSubState = Ifx_MS_FocSolution_F16_subStateClosedLoop(self, currentsDqRef);
            break;

#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)

        case Ifx_MS_FocSolution_F16_SubState_transitionDown:
            nextSubState = Ifx_MS_FocSolution_F16_subStateTransitDown(self, iToFOutput, currentsDqRef);
            break;

#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
        case Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle:
            nextSubState = Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisIdle(self);
            break;

        case Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis:
            nextSubState = Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysis(self, currentsDqRef);
            break;
    }

    self->p_status.subState = nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateOpenLoop(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput,
    Ifx_Math_CmpFract16               currentsDqRef)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState;

    if (self->p_enableDirectInterface == true)
    {
        self->dqCommand = currentsDqRef;
    }
    else
    {
        /* Set dq ref current and iToF angle */
        Ifx_MS_FocSolution_F16_setDqCommand(self, iToFOutput);
    }

    if ((Ifx_Math_Abs_F16(self->rateLimitInSpeedQ15) > self->param->transitionSpeedUpQ15)
        && (self->p_status.actualControlMode == Ifx_MS_FocSolution_F16_ControlMode_foc))
    {
        nextSubState = Ifx_MS_FocSolution_F16_subStateOpenLoopExit(self, IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE);
    }
    else
    {
        nextSubState = Ifx_MS_FocSolution_F16_SubState_openLoop;
    }

    return nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateOpenLoopExit(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                transitionMode)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState;

    if (transitionMode == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)
    {
        self->p_transitionCounter_cycles = 0U;
        nextSubState                     = Ifx_MS_FocSolution_F16_SubState_transitionUp;
    }
    else
    {
        Ifx_MS_FocSolution_F16_subStateClosedLoopEntry(self);
        nextSubState = Ifx_MS_FocSolution_F16_SubState_closedLoop;
    }

    Ifx_MAS_Modulator_F16_setSectorHysteresisBand(&self->modulator, 0);

    return nextSubState;
}


static inline void Ifx_MS_FocSolution_F16_subStateClosedLoopEntry(Ifx_MS_FocSolution_F16 *self)
{
    /* Set reference currents according to configured transition q current */
    Ifx_Math_CmpFract16 refCurrents;
    refCurrents.real = 0;
    refCurrents.imag = self->param->qCurrentAtTransitionQ15;

    /* Calculate the corresponding reference torque */
    Ifx_Math_Fract16 refTorque = Ifx_MDA_RefCurrentGen_F16_calcLimitedTorque(&(self->refCurrentGen), refCurrents);

    /* Set the integral previous value for speed PI controller */
    if (self->rateLimitInSpeedQ15 > 0)
    {
        Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), refTorque);
    }
    else
    {
        Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), Ifx_Math_Neg_F16(refTorque));
    }

    /* Set closed loop ramp up/down rates */
    Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit),
        self->param->speedRampUpRateClosedLoopQ30);
    Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit),
        self->param->speedRampDownRateClosedLoopQ30);
    self->speedControl.p_speedControlMode = Ifx_MS_FocSolution_F16_SpeedControlMode_normal;
    Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(&(self->speedControl.speedPreControl), self->rateLimitInSpeedQ15);
}


static inline void Ifx_MS_FocSolution_F16_setDqCommand(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput)
{
    /* Set ref. d current to iToF */
    self->dqCommand.real = iToFOutput.refCurrent.real;

    /* Set ref. q current to iToF depending on current and previous reference speed */
    Ifx_MS_FocSolution_F16_setQCommand(self, iToFOutput);

    /* Update previous ref. current */
    self->p_previousQCommand = self->dqCommand.imag;
}


static inline void Ifx_MS_FocSolution_F16_setQCommand(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_IToFController_F16_Output iToFOutput)
{
    /* Effective Q command current */
    Ifx_Math_Fract16 effectiveRefQCurrent;
    effectiveRefQCurrent = Ifx_Math_RateLimit_F16_execute(&(self->speedControl.p_startCurrentRateLimit),
        iToFOutput.refCurrent.imag);

    /* Set ref. q current to iToF depending on current and previous reference speed */
    if (self->rateLimitInSpeedQ15 >= 0)
    {
        self->dqCommand.imag = effectiveRefQCurrent;
    }
    else
    {
        self->dqCommand.imag = Ifx_Math_Neg_F16(effectiveRefQCurrent);
    }

    /* Detect if the current Q command changed sign */
    Ifx_MS_FocSolution_F16_detectQCommandZeroCross(self);
}


static inline void Ifx_MS_FocSolution_F16_detectQCommandZeroCross(Ifx_MS_FocSolution_F16 *self)
{
    if (self->p_previousQCommand < 0)
    {
        if (self->dqCommand.imag > 0)
        {
            self->p_qCommandZeroCrossing = true;
        }
    }

    /* self->p_previousQCommand >= 0 */
    else
    {
        if (self->dqCommand.imag < 0)
        {
            self->p_qCommandZeroCrossing = true;
        }
    }
}


Ifx_Math_CmpFract16 Ifx_MS_FocSolution_F16_generateRefCurrents(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedQ15,
    Ifx_Math_CmpFract16     directRefCurrents)
{
    Ifx_Math_CmpFract16 refCurrents;

    if (self->p_enableDirectInterface == true)
    {
        Ifx_Math_Fract16 torqueOutSpeedPi;

        /* Set the integrator state of the speed PI controller to the torque calculated from the direct reference
         * currents */
        refCurrents      = directRefCurrents;
        torqueOutSpeedPi = Ifx_MDA_RefCurrentGen_F16_calcLimitedTorque(&(self->refCurrentGen), refCurrents);
        Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), torqueOutSpeedPi);
    }
    else
    {
        Ifx_Math_Fract16                 torqueOutSpeedControl;
        Ifx_Math_Fract16                 torqueOutTorqueLimit;
        Ifx_Math_Fract16                 torqueOutRefCurrentGen;
        Ifx_MDA_RefCurrentGen_F16_Output refCurrentGenOutput;

        /* Get reference torque from speed PI controller and speed pre control, and limit it. */
        torqueOutSpeedControl = Ifx_MS_FocSolution_F16_calcRefTorque(self, estimatedSpeedQ15);
        torqueOutTorqueLimit  = Ifx_Math_Limit_F16_execute(&(self->speedControl.torqueLimit), torqueOutSpeedControl);

        /* Calculate reference currents for reference torque */
        refCurrentGenOutput = Ifx_MS_FocSolution_F16_executeRefCurrentGen(self,
            torqueOutTorqueLimit,
            estimatedSpeedQ15);
        refCurrents = refCurrentGenOutput.refCurrents;

        /* Check anti windup status */
        torqueOutRefCurrentGen = refCurrentGenOutput.limitedRefTorque;
        Ifx_MS_FocSolution_F16_checkAntiWindupStatus(self, torqueOutSpeedControl, torqueOutRefCurrentGen);

        /* Assign variable to self struct for testing */
        self->speedControl.torqueOutTorqueLimit = torqueOutTorqueLimit;
    }

    return refCurrents;
}


static inline Ifx_MDA_RefCurrentGen_F16_Output Ifx_MS_FocSolution_F16_executeRefCurrentGen(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refTorque,
    Ifx_Math_Fract16        estimatedSpeedQ15)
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
        self->controlMode.dcLinkVoltageQ15,
        unlimitedVoltagePolar.amplitude);
    Ifx_MDA_RefCurrentGen_F16_getOutput(&(self->refCurrentGen), &refCurrentGenOutput);

    return refCurrentGenOutput;
}


static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_calcRefTorque(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedQ15)
{
    Ifx_Math_Fract16 torqueOutSpeedPi;
    Ifx_Math_Fract16 torqueOutSpeedPreControl;
    Ifx_Math_Fract16 torqueOutSpeedControl;
    torqueOutSpeedPi = Ifx_MS_FocSolution_F16_executeSpeedPi(self, estimatedSpeedQ15);

    if (self->speedControl.p_enableSpeedPreControl == true)
    {
        /* Execute speed precontrol and add to output of PI controller */
        torqueOutSpeedPreControl = Ifx_Math_SpeedPreControl_F16_execute(&(self->speedControl.speedPreControl),
            self->rateLimitInSpeedQ15);
        torqueOutSpeedControl    = Ifx_Math_AddSat_F16(torqueOutSpeedPi, torqueOutSpeedPreControl);
    }
    else
    {
        /* Reset state of SpeedPreControl with the last reference speed */
        Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(&(self->speedControl.speedPreControl),
            self->rateLimitInSpeedQ15);
        torqueOutSpeedPreControl = 0;
        torqueOutSpeedControl    = torqueOutSpeedPi;
    }

    /* Assign variables to self struct for testing */
    self->speedControl.torqueOutSpeedPi         = torqueOutSpeedPi;
    self->speedControl.torqueOutSpeedPreControl = torqueOutSpeedPreControl;
    self->speedControl.torqueOutSpeedControl    = torqueOutSpeedControl;

    return torqueOutSpeedControl;
}


static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_executeSpeedPi(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedQ15)
{
    Ifx_MS_FocSolution_F16_p_setSpeedPiLimits(self);

    /* Calculate speed error */
    Ifx_Math_Fract16 rateLimitInSpeedQ14 = Ifx_Math_ShR_F16(self->rateLimitInSpeedQ15, 1U);
    Ifx_Math_Fract16 estimatedSpeedQ14   = Ifx_Math_ShR_F16(estimatedSpeedQ15, 1U);
    Ifx_Math_Fract16 speedErrorQ14       = Ifx_Math_Sub_F16(rateLimitInSpeedQ14, estimatedSpeedQ14);

    /* Execute speed controller */
    Ifx_Math_Fract16 speedPiOut = Ifx_Math_Pi_F16_execute(&(self->speedPi),
        speedErrorQ14,
        self->speedControl.antiWindupCtrl);

    return speedPiOut;
}


void Ifx_MS_FocSolution_F16_p_setSpeedPiLimits(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_Fract16 lowerLimit;
    Ifx_Math_Fract16 upperLimit;

    if (self->speedControl.p_speedControlMode == Ifx_MS_FocSolution_F16_SpeedControlMode_noBrake)
    {
        if (self->rateLimitInSpeedQ15 < 0)
        {
            lowerLimit = self->param->refTorqueLowerLimitQ15;
            upperLimit = 0;
        }
        else
        {
            lowerLimit = 0;
            upperLimit = self->param->refTorqueUpperLimitQ15;
        }
    }
    else
    {
        lowerLimit = self->param->refTorqueLowerLimitQ15;
        upperLimit = self->param->refTorqueUpperLimitQ15;
    }

    Ifx_Math_Limit_F16_setLowerLimit(&(self->speedControl.torqueLimit), lowerLimit);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->speedControl.torqueLimit), upperLimit);
}


static inline void Ifx_MS_FocSolution_F16_checkAntiWindupStatus(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refTorque,
    Ifx_Math_Fract16        limitedRefTorque)
{
    Ifx_Math_Pi_F16_AntiWindupCtrl qAntiWindupCtrl;
    Ifx_Math_Pi_F16_AntiWindupCtrl torqueAntiWindupCtrl;
    qAntiWindupCtrl      = Ifx_MDA_FocController_F16_getQVoltageSatStatus(&(self->focController));
    torqueAntiWindupCtrl = Ifx_MS_FocSolution_F16_getTorqueSatStatus(refTorque, limitedRefTorque);

    if ((qAntiWindupCtrl == Ifx_Math_Pi_F16_AntiWindupCtrl_no)
        && (torqueAntiWindupCtrl == Ifx_Math_Pi_F16_AntiWindupCtrl_no))
    {
        self->speedControl.antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_no;
    }
    else if ((qAntiWindupCtrl == Ifx_Math_Pi_F16_AntiWindupCtrl_neg)
             || (torqueAntiWindupCtrl == Ifx_Math_Pi_F16_AntiWindupCtrl_neg))
    {
        self->speedControl.antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_neg;
    }
    else
    {
        self->speedControl.antiWindupCtrl = Ifx_Math_Pi_F16_AntiWindupCtrl_pos;
    }
}


static inline Ifx_Math_Pi_F16_AntiWindupCtrl Ifx_MS_FocSolution_F16_getTorqueSatStatus(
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


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoop(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    /* Store estimated speed and absolute estimated speed in local variables for further processing */
    Ifx_Math_Fract16                estimatedSpeedQ15 = self->p_output.estimatedSpeedQ15;

    /* Calculate d and q reference currents */
    self->dqCommand = Ifx_MS_FocSolution_F16_generateRefCurrents(self, estimatedSpeedQ15, currentsDqRef);
    Ifx_Math_Fract16                estimatedSpeedAbsQ15 = Ifx_Math_AbsSat_F16(estimatedSpeedQ15);
    Ifx_MS_FocSolution_F16_SubState nextSubState         = Ifx_MS_FocSolution_F16_subStateClosedLoopHandleTransitions(
        self,
        estimatedSpeedAbsQ15);

    /* Return the substate for the next cycle */
    return nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopHandleTransitions(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedAbsQ15)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState = Ifx_MS_FocSolution_F16_SubState_closedLoop;

    if (estimatedSpeedAbsQ15 < self->speedControl.transitionSpeedDownQ15)
    {
        /* Perform all required actions for exit from closedLoop and determine next subState */
        nextSubState = Ifx_MS_FocSolution_F16_subStateClosedLoopExit(self);
    }

#if (IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)

    else if (Ifx_MS_FocSolution_F16_isInSmoothTransitionDownCalc(self, estimatedSpeedAbsQ15))
    {
        Ifx_MS_FocSolution_F16_smoothTransitionDownCalc(self, estimatedSpeedAbsQ15);
    }

#endif /*(IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION) */
    else
    {
        /* Stay in substate closedLoop. */
    } return nextSubState;
}


static inline bool Ifx_MS_FocSolution_F16_isInSmoothTransitionDownCalc(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        estimatedSpeedAbsQ15)
{
    return (estimatedSpeedAbsQ15 < self->transitionSpeedMidQ15)
           && (self->param->startupAlgorithm != Ifx_MS_FocSolution_F16_StartupAlgorithm_currentWaveAnalysis);
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopExit(
    Ifx_MS_FocSolution_F16 *self)
{
    /* Reset the iToF previous angle to last flux estimator angle */
    Ifx_MDA_FluxEstimator_F16_Output fluxEstimator;
    Ifx_MDA_FluxEstimator_F16_getOutput(&(self->fluxEstimator), &fluxEstimator);
    Ifx_MDA_IToFController_F16_setAnglePreviousValue(&(self->iToF), fluxEstimator.anglePLL);

    /* Set internal states and parameters of acceleration limiter for open loop operation */
    Ifx_MS_FocSolution_F16_configureAccelLimitAtClosedLoopExit(self);

    /* Store last ref. q current to calculate the slope in subStateTransitDown */
    self->p_previousQCommand = self->dqCommand.imag;

    /* Set the modulator sector hysteresis band to the startup sector hysteresis band */
    Ifx_MAS_Modulator_F16_setSectorHysteresisBand(&self->modulator, self->param->startupSectorHysteresisBand);
    Ifx_MS_FocSolution_F16_SubState nextSubState = Ifx_MS_FocSolution_F16_subStateClosedLoopExitByStartupAlgorithm(
        self);

    return nextSubState;
}


static inline void Ifx_MS_FocSolution_F16_configureAccelLimitAtClosedLoopExit(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_Fract16 speedStepPreviousValue;

    /* Reset the acceleration limit state to the transition speed down if the closed loop is left unintentionally
     * (through sudden braking/ blockage instead of ramp down) */
    if (self->rateLimitInSpeedQ15 > self->speedControl.transitionSpeedDownQ15)
    {
        speedStepPreviousValue = self->speedControl.transitionSpeedDownQ15;
    }
    else if (self->rateLimitInSpeedQ15 < Ifx_Math_Neg_F16(self->speedControl.transitionSpeedDownQ15))
    {
        speedStepPreviousValue = Ifx_Math_Neg_F16(self->speedControl.transitionSpeedDownQ15);
    }
    else
    {
        speedStepPreviousValue = self->rateLimitInSpeedQ15;
    }

    Ifx_Math_AccelLimit_F16_setSpeedStepPreviousValue(&(self->accelerationLimit), speedStepPreviousValue);

    /* Set open loop ramp up/down rates */
    Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit), self->param->speedRampUpRateOpenLoopQ30);
    Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit),
        self->param->speedRampDownRateOpenLoopQ30);
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopExitByStartupAlgorithm(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState;

    if (self->param->startupAlgorithm == Ifx_MS_FocSolution_F16_StartupAlgorithm_iToF)
    {
        nextSubState = Ifx_MS_FocSolution_F16_subStateClosedLoopExitToIToF(self,
            IFX_MS_FOCSOLUTION_F16_CFG_TRANSITION_MODE);
    }
    else
    {
        self->speedControl.p_speedControlMode = Ifx_MS_FocSolution_F16_SpeedControlMode_noBrake;
        nextSubState                          = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis;
        Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisEntry(self);
    }

    return nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateClosedLoopExitToIToF(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                transitionMode)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState;

    if (transitionMode == IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION)
    {
        self->p_transitionCounter_cycles = 0U;
        nextSubState                     = Ifx_MS_FocSolution_F16_SubState_transitionDown;
    }
    else
    {
        nextSubState = Ifx_MS_FocSolution_F16_SubState_openLoop;
    }

    return nextSubState;
}


static inline void Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisEntry(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_storeAndSetCalcModeForCurrentWaveAnalysis(self);
    Ifx_MDA_CurrentWaveAnalysis_F16_init(&(self->currentWaveAnalysis), self->currentWaveAnalysis.param);
    Ifx_MS_FocSolution_F16_initCurrentWaveAnalysisInternalState(self);

    /* Ensure a valid dq command before it is calculated in the following speed control cycle */
    Ifx_Math_CmpFract16 currentsDqRef = {0, 0};
    self->dqCommand =
        Ifx_MS_FocSolution_F16_generateRefCurrents(self, self->p_output.estimatedSpeedQ15, currentsDqRef);
}


static inline void Ifx_MS_FocSolution_F16_initCurrentWaveAnalysisInternalState(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection =
        Ifx_MDA_CurrentWaveAnalysis_F16_rotationDirectionFromSpeed(self->p_output.estimatedSpeedQ15);

    /* Set internal states for transition */
    Ifx_MDA_CurrentWaveAnalysis_F16_setEstimatedSpeed(&(self->currentWaveAnalysis), self->p_output.estimatedSpeedQ15);
    (void)Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiIntegPreviousValue(&(self->currentWaveAnalysis),
        self->p_voltageCommandPolar.amplitude);
    Ifx_MDA_CurrentWaveAnalysis_F16_setVectorIndex(&(self->currentWaveAnalysis),
        self->p_voltageCommandPolar.angle,
        rotationDirection);
}


static inline void Ifx_MS_FocSolution_F16_storeAndSetCalcModeForCurrentWaveAnalysis(Ifx_MS_FocSolution_F16 *self)
{
    self->p_previousCalcMode = Ifx_MDA_RefCurrentGen_F16_getCalcMode(&(self->refCurrentGen));
    (void)Ifx_MDA_RefCurrentGen_F16_setCalcMode(&(self->refCurrentGen),
        Ifx_MDA_RefCurrentGen_F16_CalcMode_zeroDCurrent);
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysis(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState   = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis;
    Ifx_Math_Fract16                cwaMinSpeedQ15 =
        Ifx_MDA_CurrentWaveAnalysis_F16_getMinimumSpeed(&(self->currentWaveAnalysis));

    /* Calculate d and q reference currents */
    self->dqCommand =
        Ifx_MS_FocSolution_F16_generateRefCurrents(self, self->p_output.estimatedSpeedQ15, currentsDqRef);
    Ifx_Math_Fract16 estimatedSpeedAbsQ15   = Ifx_Math_Abs_F16(self->p_output.estimatedSpeedQ15);
    Ifx_Math_Fract16 rateLimitInSpeedAbsQ15 = Ifx_Math_Abs_F16(self->rateLimitInSpeedQ15);

    if ((estimatedSpeedAbsQ15 > self->param->transitionSpeedUpQ15)
        && (rateLimitInSpeedAbsQ15 >= cwaMinSpeedQ15))
    {
        nextSubState = Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisToClosedLoop(self);
    }
    else if (Ifx_Math_Abs_F16(self->rateLimitInSpeedQ15) < cwaMinSpeedQ15)
    {
        nextSubState = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle;
    }
    else
    {
        /* Stay in CWA substate */
    }

    /* Return the substate for the next cycle */
    return nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisIdle(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_SubState nextSubState   = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle;
    Ifx_Math_Fract16                cwaMinSpeedQ15 =
        Ifx_MDA_CurrentWaveAnalysis_F16_getMinimumSpeed(&(self->currentWaveAnalysis));

    /* Reset speed PI integral value while CWA is in idle mode */
    Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), 0);
    self->p_output.estimatedSpeedQ15 = 0;

    if (Ifx_Math_AbsSat_F16(self->rateLimitInSpeedQ15) >= cwaMinSpeedQ15)
    {
        Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisEntry(self);
        nextSubState = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis;
    }

    return nextSubState;
}


static inline Ifx_MS_FocSolution_F16_SubState Ifx_MS_FocSolution_F16_subStateCurrentWaveAnalysisToClosedLoop(
    Ifx_MS_FocSolution_F16 *self)
{
    (void)Ifx_MDA_RefCurrentGen_F16_setCalcMode(&(self->refCurrentGen), self->p_previousCalcMode);
    Ifx_MS_FocSolution_F16_subStateClosedLoopEntry(self);

    return Ifx_MS_FocSolution_F16_SubState_closedLoop;
}


static inline bool Ifx_MS_FocSolution_F16_checkModulesStateOn(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MAS_Modulator_F16_Status modulatorStatus  = Ifx_MAS_Modulator_F16_getStatus(&self->modulator);
    bridgeDriverMode             bridgeDriverMode = Ifx_MHA_getBridgeDriverMode(self->mha);

    /* Check if all modules are in the on state */
    return (bridgeDriverMode == BDRV_MODE_ON)
           && (modulatorStatus.state == Ifx_MAS_Modulator_F16_State_on);
}


static inline bool Ifx_MS_FocSolution_F16_checkModulesStateForBemfSensing(Ifx_MS_FocSolution_F16 *self)
{

    //TODO: implement this properly....
    return false;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensing(
    Ifx_MS_FocSolution_F16 *self,
    bool                    faultStatus)
{
    Ifx_MS_FocSolution_F16_State nextState;

    if (faultStatus == true)
    {
        nextState = Ifx_MS_FocSolution_F16_State_fault;
    }
    else if (self->speedControl.p_enablePowerStage == false)
    {
        nextState = Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensingToOff(self);
    }
    else if (Ifx_MS_FocSolution_F16_checkTransitionZeroVoltageWithCurrentSensingToRun(self))
    {
        nextState = Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensingToRun(self);
    }
    else
    {
        Ifx_MS_FocSolution_F16_decrementBrakingCycles(self);
        nextState = Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing;
    }

    /* Always reset FocCtrl module in Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing */
    Ifx_MS_FocSolution_F16_reset(self);

    return nextState;
}


static inline void Ifx_MS_FocSolution_F16_decrementBrakingCycles(Ifx_MS_FocSolution_F16 *self)
{
    if (self->p_catchOnTheFlyBrakingCycles > 0U)
    {
        self->p_catchOnTheFlyBrakingCycles--;
    }
}


static inline bool Ifx_MS_FocSolution_F16_checkTransitionZeroVoltageWithCurrentSensingToRun(
    Ifx_MS_FocSolution_F16 *self)
{
    return (self->speedControl.p_enableControl == true)
           && (self->p_catchOnTheFlyBrakingCycles == 0U);
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensingToOff(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState;

    /* Disable all underlying modules */
    Ifx_MS_FocSolution_F16_localEnable(self, false);

    /* Check if underlying modules are in the off state */
    if (Ifx_MS_FocSolution_F16_checkModulesStateOff(self) == true)
    {
        nextState = Ifx_MS_FocSolution_F16_State_off;
    }
    else
    {
        nextState = Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing;
    }

    return nextState;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateZeroVoltageWithCurrentSensingToRun(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState;

    /* Enable flux estimator */
    Ifx_MDA_FluxEstimator_F16_configMode(&(self->fluxEstimator), Ifx_MDA_FluxEstimator_F16_Mode_enable);

    if (self->param->startupAlgorithm == Ifx_MS_FocSolution_F16_StartupAlgorithm_iToF)
    {
        self->p_status.subState = Ifx_MS_FocSolution_F16_SubState_openLoop;
    }
    else
    {
        self->p_status.subState = Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle;
    }

    /* Handle the entry to Run state */
    Ifx_MS_FocSolution_F16_stateRunEntry(self);

    /* Go to run state */
    nextState = Ifx_MS_FocSolution_F16_State_run;

    return nextState;
}


static inline void Ifx_MS_FocSolution_F16_incrementCatchOnTheFlyTimer(Ifx_MS_FocSolution_F16 *self)
{
    if (self->catchOnTheFlyTimer < (uint16_t)(UINT16_MAX))
    {
        self->catchOnTheFlyTimer++;
    }
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleCatchOnTheFlyEnableControl(
    Ifx_MS_FocSolution_F16 *self)
{

    //TODO: implement this properly....
    return Ifx_MS_FocSolution_F16_State_catchOnTheFly;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFly(
    Ifx_MS_FocSolution_F16 *self,
    bool                    faultStatus)
{
    Ifx_MS_FocSolution_F16_State nextState;
    Ifx_MS_FocSolution_F16_incrementCatchOnTheFlyTimer(self);

    if (faultStatus == true)
    {
        nextState = Ifx_MS_FocSolution_F16_State_fault;
    }
    else if (self->speedControl.p_enablePowerStage == false)
    {
        nextState = Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToOff(self);
    }
    else if (self->speedControl.p_enableControl == true)
    {
        nextState = Ifx_MS_FocSolution_F16_handleCatchOnTheFlyEnableControl(self);
    }
    else
    {
        Ifx_MDA_FluxEstimator_F16_Output fluxEstimatorOutput;
        Ifx_MDA_FluxEstimator_F16_getOutput(&(self->fluxEstimator), &fluxEstimatorOutput);
        // Ifx_MHA_DriverGroup_F16_calculateBEMFVoltageSlowTask(self->driverGroup, fluxEstimatorOutput.speedQ15);
        //TODO: transform bemf measurements (maybe?)
        nextState = Ifx_MS_FocSolution_F16_State_catchOnTheFly;
    }

    return nextState;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToZeroVoltageWithCurrentSensing(
    Ifx_MS_FocSolution_F16 *self)
{

    //TODO: implement this properly....
    return Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing;
}


static inline void Ifx_MS_FocSolution_F16_stateCatchOnTheFlyEntry(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MDA_FluxEstimator_F16_configMode(&(self->fluxEstimator), Ifx_MDA_FluxEstimator_F16_Mode_enable);
    self->catchOnTheFlyTimer = 0U;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToOff(
    Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState;

    /* Disable all underlying modules */
    Ifx_MS_FocSolution_F16_localEnable(self, false);

    /* Check if underlying modules are in the off state */
    if (Ifx_MS_FocSolution_F16_checkModulesStateOff(self) == true)
    {
        nextState = Ifx_MS_FocSolution_F16_State_off;
    }
    else
    {
        nextState = Ifx_MS_FocSolution_F16_State_catchOnTheFly;
    }

    return nextState;
}


static inline void Ifx_MS_FocSolution_F16_stateRunEntry(Ifx_MS_FocSolution_F16 *self)
{
    /* Reset speed PI */
    Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), 0);

    /* Reset field oriented controller */
    Ifx_MDA_FocController_F16_reset(&(self->focController));

    /* Reset sector number */
    self->previousCurrentReconstructionInfo.sector = 0;

    /* Reset the acceleration limit state to the last estimated speed */
    Ifx_Math_AccelLimit_F16_setSpeedStepPreviousValue(&(self->accelerationLimit), self->p_output.estimatedSpeedQ15);
    self->rateLimitInSpeedQ15 = self->p_output.estimatedSpeedQ15;
    Ifx_MS_FocSolution_F16_handleSubstateOnRunEntry(self);
}


static inline void Ifx_MS_FocSolution_F16_handleSubstateOnRunEntry(Ifx_MS_FocSolution_F16 *self)
{
    /* Update control mode */
    self->p_status.actualControlMode = Ifx_MS_FocSolution_F16_getControlMode(self);

    if (self->p_status.actualControlMode == Ifx_MS_FocSolution_F16_ControlMode_vToF)
    {
        self->p_status.subState = Ifx_MS_FocSolution_F16_SubState_openLoop;
    }
    else
    {
        /* In case of transitioning from the "ZeroVoltageWithCurrentSensing" state to the "Run" state */
        if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_openLoop)
        {
            /* Set the modulator sector hysteresis band to the startup sector hysteresis band for open loop FOC */
            Ifx_MAS_Modulator_F16_setSectorHysteresisBand(&self->modulator, self->param->startupSectorHysteresisBand);
        }

        /* In case of transitioning from the "CatchOnTheFly" state to the "Run" state */
        else if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_closedLoop)
        {
            /* Set the modulator sector hysteresis band to zero for closed loop FOC */
            Ifx_MAS_Modulator_F16_setSectorHysteresisBand(&self->modulator, 0);

            /* Reset the dq command to zero so that the current loop does not try to set a wrong current until the first
             * valid dq command will be calculated by the next iteration of the speed loop */
            self->dqCommand.imag = 0;
            self->dqCommand.real = 0;
            Ifx_MS_FocSolution_F16_alignQCurrentPi(self, IFX_MDA_FOCCONTROLLER_F16_CFG_DQDECOUPLINGENABLE);
            Ifx_Math_SpeedPreControl_F16_setPreviousSpeed(&(self->speedControl.speedPreControl),
                self->rateLimitInSpeedQ15);
        }
        else
        {
            /* Do nothing */
        }
    }

    Ifx_MS_FocSolution_F16_setAccelLimitsBySubState(self);
}


static inline void Ifx_MS_FocSolution_F16_alignQCurrentPi(Ifx_MS_FocSolution_F16 *self, bool dqDecouplingEnable)
{
    // if (!dqDecouplingEnable)
    // {
    //     /* In case the DQ decoupling is disabled, make sure that the Q current PI is aligned with the actual
    // estimated
    //      * BEMF voltage and thus produces zero torque, otherwise the FocController may introduce a wrong torque for
    // the
    //      * first few cycles causing a larger speed bump */
    //     Ifx_MHA_DriverGroup_F16_Output driverGroupOutput;
    //     Ifx_MHA_DriverGroup_F16_getOutput(self->driverGroup, &driverGroupOutput);
    //     if (self->p_output.estimatedSpeedQ15 >= 0)
    //     {
    //         Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->focController.currentQPi),
    //             driverGroupOutput.bemfVoltage.amplitude);
    //     }
    //     else
    //     {
    //         /* When the speed is negative, the BEMF voltage in q-axis, is also negative. For this reason, the output
    //          * of the Q current PI is set to the negative value of the BEMF voltage amplitude */
    //         Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->focController.currentQPi),
    //             Ifx_Math_NegSat_F16(driverGroupOutput.bemfVoltage.amplitude));
    //     }
    // }
    //TODO: bemf initialization of PI current controller
}


static inline void Ifx_MS_FocSolution_F16_setAccelLimitsBySubState(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_Fract32 rampUpRate;
    Ifx_Math_Fract32 rampDownRate;

    if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_openLoop)
    {
        /* Set open loop ramp up/down rates */
        rampUpRate   = self->param->speedRampUpRateOpenLoopQ30;
        rampDownRate = self->param->speedRampDownRateOpenLoopQ30;
    }
    else
    {
        /* Set closed loop ramp up/down rates */
        rampUpRate   = self->param->speedRampUpRateClosedLoopQ30;
        rampDownRate = self->param->speedRampDownRateClosedLoopQ30;
    }

    Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&(self->accelerationLimit), rampUpRate);
    Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&(self->accelerationLimit), rampDownRate);
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateCatchOnTheFlyToRun(
    Ifx_MS_FocSolution_F16 *self)
{
    /* There is always a transition from the "CatchOnTheFly" state to the closed-loop "Run" state */
    self->p_status.subState = Ifx_MS_FocSolution_F16_SubState_closedLoop;
    Ifx_MS_FocSolution_F16_stateRunEntry(self);

    /* disable the BEMF components */
#if IFX_MHA_FEATURE_BEMF_COMP == IFX_MHA_FEATURE_ENABLED
    Ifx_MHA_enableBemfComparators(self->mha, false);
#endif

    Ifx_MAS_Modulator_F16_enable(&(self->modulator), true);

    return Ifx_MS_FocSolution_F16_State_run;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateFault(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MS_FocSolution_F16_State nextState;
    bool                         faultCleared;

    /* Check whether clear fault state is requested */
    if (self->speedControl.p_clearFaultIsRequested == true)
    {
        /* Check whether all faults in the underlying modules have been successfully cleared */
        faultCleared = Ifx_MS_FocSolution_F16_faultSuccessfullyCleared(self);

        if (faultCleared == true)
        {
            /* Disable underlying modules and go to off state */
            Ifx_MS_FocSolution_F16_localEnable(self, false);
            nextState = Ifx_MS_FocSolution_F16_State_off;
        }
        else
        {
            /* Fault of an underlying module has not been successfully cleared, stay in fault state */
            nextState = Ifx_MS_FocSolution_F16_State_fault;
        }
    }
    else
    {
        /* No clear fault requested, stay in fault state */
        nextState = Ifx_MS_FocSolution_F16_State_fault;
    }

    return nextState;
}


static inline bool Ifx_MS_FocSolution_F16_faultSuccessfullyCleared(Ifx_MS_FocSolution_F16 *self)
{
    bool faultCleared;

    /* Check that none of the clear fault requests in the underlying modules are pending */
    if (Ifx_MS_FocSolution_F16_anyClearFaultIsPending(self) == false)
    {
        /* Check for faults in underlying modules */
        if (Ifx_MS_FocSolution_F16_faultStatus(self) == true)
        {
            faultCleared = false;
        }

        /* No faults detected any more, fault(s) successfully cleared */
        else
        {
            faultCleared = true;
        }

        /* Reset the clear fault requested flag */
        self->speedControl.p_clearFaultIsRequested = false;
    }
    else
    {
        /* Clear fault has not finished execution in every module yet */
        faultCleared = false;
    }

    return faultCleared;
}


static inline bool Ifx_MS_FocSolution_F16_anyClearFaultIsPending(Ifx_MS_FocSolution_F16 *self)
{
    /* Holds the overall result of the underlying modules clearFaultIsPending */
    bool clearFaultIsPending = false;

    /* MHA modules fault is pending */
    //TODO: handle clear fault in MHA
    // clearFaultIsPending = Ifx_MHA_DriverGroup_F16_anyClearFaultIsPending(self->driverGroup);

    /* Modulator fault is pending */
    if (Ifx_MAS_Modulator_F16_clearFaultIsPending(&(self->modulator)) == true)
    {
        clearFaultIsPending = true;
    }
    else
    {
        /* No operation */
    }

    /* Return whether clear fault of any underlying module is still pending */
    return clearFaultIsPending;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_stateRampDown(
    Ifx_MS_FocSolution_F16 *self,
    bool                    faultStatus,
    Ifx_Math_CmpFract16     currentsDqRef)
{
    Ifx_MS_FocSolution_F16_State nextState = Ifx_MS_FocSolution_F16_State_rampDown;

    /* Perform speed and acceleration limit */
    Ifx_MS_FocSolution_F16_limitSpeed(self, 0);
    Ifx_MS_FocSolution_F16_subStateMachine(self, currentsDqRef);

    /* Use flag instead of calling the function directly to ensure that the modules required for BEMF sensing will
     * be disabled again in case the conditions for transition to catchOnTheFly are valid for one cycle but become
     * invalid again in the next execution cycle */
    bool enableModulesForBemfSensing = false;

    if (faultStatus == true)
    {
        Ifx_MDA_FluxEstimator_F16_configMode(&(self->fluxEstimator), Ifx_MDA_FluxEstimator_F16_Mode_disable);
        nextState = Ifx_MS_FocSolution_F16_State_fault;
    }
    else if (Ifx_MS_FocSolution_F16_checkTransitionRampDownToZeroVoltageCurrentSensing(self))
    {
        Ifx_MDA_FluxEstimator_F16_configMode(&(self->fluxEstimator), Ifx_MDA_FluxEstimator_F16_Mode_disable);
        nextState = Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing;
    }
    else if (Ifx_MS_FocSolution_F16_checkTransitionRampDownToCatchOnTheFly(self))
    {
        enableModulesForBemfSensing = true;
        nextState                   = Ifx_MS_FocSolution_F16_handleTransitionRampDownToCatchOnTheFly(self);
    }
    else
    {
        /* Do nothing */
    }

#if IFX_MHA_FEATURE_BEMF_COMP == IFX_MHA_FEATURE_ENABLED
    Ifx_MHA_enableBemfComparators(self->mha, enableDriverGroupModulesForBemfSensing);
#endif

    return nextState;
}


static inline bool Ifx_MS_FocSolution_F16_checkTransitionRampDownToZeroVoltageCurrentSensing(
    Ifx_MS_FocSolution_F16 *self)
{
    bool                             conditionsOK;
    Ifx_MDA_RefCurrentGen_F16_Output refCurrentGenOutput;

    /* Get output of RefCurrentGen for turn-off behavior */
    Ifx_MDA_RefCurrentGen_F16_getOutput(&(self->refCurrentGen), &refCurrentGenOutput);

    if (Ifx_MS_FocSolution_F16_isLimitedInSpeedBelowThreshold(self)
        && (self->param->standbyMode == Ifx_MS_FocSolution_F16_StandbyMode_zeroVoltageCurrentSensing)
        && (refCurrentGenOutput.turnOffBehavior == Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe))
    {
        conditionsOK = true;
    }
    else
    {
        conditionsOK = false;
    }

    return conditionsOK;
}


static inline bool Ifx_MS_FocSolution_F16_checkTransitionRampDownToCatchOnTheFly(Ifx_MS_FocSolution_F16 *self)
{
    bool                             conditionsOK;
    Ifx_MDA_RefCurrentGen_F16_Output refCurrentGenOutput;

    /* Get output of RefCurrentGen for turn-off behavior */
    Ifx_MDA_RefCurrentGen_F16_getOutput(&(self->refCurrentGen), &refCurrentGenOutput);

    if (Ifx_MS_FocSolution_F16_isLimitedInSpeedBelowThreshold(self)
        && (self->param->standbyMode == Ifx_MS_FocSolution_F16_StandbyMode_tristateCatchOnTheFly)
        && (refCurrentGenOutput.turnOffBehavior == Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe))
    {
        conditionsOK = true;
    }
    else
    {
        conditionsOK = false;
    }

    return conditionsOK;
}


static inline Ifx_MS_FocSolution_F16_State Ifx_MS_FocSolution_F16_handleTransitionRampDownToCatchOnTheFly(
    Ifx_MS_FocSolution_F16 *self)
{

    //TODO: implement this properly....
    return Ifx_MS_FocSolution_F16_State_rampDown;
}


static inline bool Ifx_MS_FocSolution_F16_checkModulesStateOff(Ifx_MS_FocSolution_F16 *self)
{
    bool                         returnValue;
    Ifx_MAS_Modulator_F16_Status modulatorStatus = Ifx_MAS_Modulator_F16_getStatus(&self->modulator);

    /* Check if all modules are in the off state */
    return (Ifx_MHA_getBridgeDriverMode(self->mha) == BDRV_MODE_OFF)
           && (modulatorStatus.state == Ifx_MAS_Modulator_F16_State_off);
}


static void Ifx_MS_FocSolution_F16_reset(Ifx_MS_FocSolution_F16 *self)
{
    /* Flux estimator */
    Ifx_Math_LowPass1st_F16_setPreviousValue(&(self->fluxEstimator.p_alphaFilter), 0);
    Ifx_Math_LowPass1st_F16_setPreviousValue(&(self->fluxEstimator.p_betaFilter), 0);
    Ifx_Math_LowPass1st_F16_setPreviousValue(&(self->fluxEstimator.p_speedFilter), 0);
    Ifx_Math_PLL_F16_resetBuffer(&self->fluxEstimator.p_pllFilter);
    Ifx_Math_PLL_F16_setPreviousValue(&self->fluxEstimator.p_pllFilter, 0);

    /* PI controller */
    Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->speedPi), 0);

    /* Field oriented controller */
    Ifx_MDA_FocController_F16_reset(&(self->focController));

    /* Acceleration limiter and iToF */
    Ifx_Math_AccelLimit_F16_setSpeedStepPreviousValue(&(self->accelerationLimit), 0);
    Ifx_Math_RateLimit_F16_setPreviousValue(&(self->speedControl.p_startCurrentRateLimit),
        self->param->initStartupCurrentQ15);

    /* Set the initial startup current to the statically configured value */
    self->dqCommand.imag = self->param->initStartupCurrentQ15;

    /* Speed and sector number */
    self->rateLimitInSpeedQ15                      = 0;
    self->previousCurrentReconstructionInfo.sector = 0;
}


static void Ifx_MS_FocSolution_F16_localEnable(Ifx_MS_FocSolution_F16 *self, bool enable)
{
    Ifx_MHA_setBridgeDriverMode(self->mha, enable ? BDRV_MODE_ON : BDRV_MODE_OFF);
    Ifx_MAS_Modulator_F16_enable(&(self->modulator), enable);
}


static bool Ifx_MS_FocSolution_F16_faultStatus(Ifx_MS_FocSolution_F16 *self)
{
    bool faultStatusRet = false;

    //TODO: error handling in MHA
    // faultStatusRet = Ifx_MHA_DriverGroup_F16_checkFaults(self->driverGroup);
    if (Ifx_MAS_Modulator_F16_getStatus(&(self->modulator)).state == Ifx_MAS_Modulator_F16_State_fault)
    {
        faultStatusRet = true;
    }
    else
    {
        /* No operation */
    }

    return faultStatusRet;
}


static inline bool Ifx_MS_FocSolution_F16_clearModuleFaults(Ifx_MS_FocSolution_F16 *self)
{
    /* Flag whether the clear fault request has been propagated to all underlying modules */
    bool clearFaultPropagated;

    /* Clear faults of MHA modules */
    clearFaultPropagated = Ifx_MS_FocSolution_F16_clearModuleFaultsMHA(self);

    /* Clear faults of MAS modules */
    Ifx_MS_FocSolution_F16_clearModuleFaultsMAS(self);

    return clearFaultPropagated;
}


static inline bool Ifx_MS_FocSolution_F16_clearModuleFaultsMHA(Ifx_MS_FocSolution_F16 *self)
{
    /* Flag whether the clear fault request has been propagated to all underlying modules */
    bool clearFaultPropagated = false;

    /* Clear faults of modules */
    clearFaultPropagated = true;
    //TODO: handle clear fault in MHA

    // Ifx_MHA_DriverGroup_F16_clearFaults(self->driverGroup);
    return clearFaultPropagated;
}


static inline void Ifx_MS_FocSolution_F16_clearModuleFaultsMAS(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MAS_Modulator_F16_Status modulatorStatus = Ifx_MAS_Modulator_F16_getStatus(&self->modulator);

    /* Clear faults of modules */
    if ((modulatorStatus.maxAmplitudeFlag != false)
        || (modulatorStatus.overmodulationFlag != false))
    {
        Ifx_MAS_Modulator_F16_clearFault(&self->modulator);
    }
}


bool Ifx_MS_FocSolution_F16_isLimitedInSpeedBelowThreshold(Ifx_MS_FocSolution_F16 *self)
{
    bool speedIsBelowThreshold;

    if (Ifx_Math_AbsSat_F16(self->rateLimitInSpeedQ15) <= self->param->minimumSpeedThresholdQ15)
    {
        speedIsBelowThreshold = true;
    }
    else
    {
        speedIsBelowThreshold = false;
    }

    return speedIsBelowThreshold;
}
