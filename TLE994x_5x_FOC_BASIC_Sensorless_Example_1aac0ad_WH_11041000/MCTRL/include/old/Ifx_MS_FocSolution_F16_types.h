/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/**
 * \file Ifx_MS_FocSolution_F16_types.h
 * \brief This header file contains data type definitions and macros for the FocSolution.
 */

#ifndef IFX_MS_FOCSOLUTION_F16_TYPES_H
#define IFX_MS_FOCSOLUTION_F16_TYPES_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MAS_Modulator_F16.h"
#include "Ifx_MDA_CurrentWaveAnalysis_F16_types.h"
#include "Ifx_MDA_FluxEstimator_F16.h"
#include "Ifx_MDA_FocController_F16.h"
#include "Ifx_MDA_IToFController_F16.h"
#include "Ifx_MDA_RefCurrentGen_F16.h"
#include "Ifx_MDA_VToFController_F16.h"
// #include "Ifx_MHA_DriverGroup_F16.h"
#include "Ifx_MS_FocSolution_F16_Cfg.h"
#include "Ifx_Math.h"
#include "Ifx_Math_AccelLimit_F16.h"
#include "Ifx_Math_Limit_F16.h"
#include "Ifx_Math_RateLimit_F16.h"
#include "Ifx_Math_SpeedPreControl_F16.h"

#include "mha.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/** Macro for transition mode when mode is direct transition */
#define IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_DIRECT_TRANSITION (0)

/** Macro for transition mode when mode is smooth transition */
#define IFX_MS_FOCSOLUTION_F16_TRANSITION_MODE_SMOOTH_TRANSITION (1)

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/

/**
 * Contains the module output variables.
 */
typedef struct Ifx_MS_FocSolution_F16_Output
{
    /**
     * Estimated speed by the flux estimator, represented in Q15 and normalized by the base speed
     */
    Ifx_Math_Fract16 estimatedSpeedQ15;
} Ifx_MS_FocSolution_F16_Output;

/**
 * Operating modes of the speed controller
 */
typedef enum Ifx_MS_FocSolution_F16_SpeedControlMode
{
    Ifx_MS_FocSolution_F16_SpeedControlMode_normal  = 0,              /**<Speed controller is in normal operating mode*/
    Ifx_MS_FocSolution_F16_SpeedControlMode_noBrake = 1,              /**<Speed controller does not apply negative
                                                                       * torque with respect to the current rotation
                                                                       * direction*/
} Ifx_MS_FocSolution_F16_SpeedControlMode;

/**
 * Standby modes of the FOC state machine
 */
typedef enum Ifx_MS_FocSolution_F16_StandbyMode
{
    Ifx_MS_FocSolution_F16_StandbyMode_zeroVoltageCurrentSensing = 0, /**<Standby mode is zero voltage current
                                                                       * sensing*/
    Ifx_MS_FocSolution_F16_StandbyMode_tristateCatchOnTheFly     = 1, /**<Standby mode is tristate catch on the fly*/
} Ifx_MS_FocSolution_F16_StandbyMode;

/**
 * Standby modes of the FOC state machine
 */
typedef enum Ifx_MS_FocSolution_F16_StartupAlgorithm
{
    Ifx_MS_FocSolution_F16_StartupAlgorithm_iToF                = 0, /**<Use iToF as startup algorithm*/
    Ifx_MS_FocSolution_F16_StartupAlgorithm_currentWaveAnalysis = 1, /**<Use currentWaveAnalysis as startup algorithm*/
} Ifx_MS_FocSolution_F16_StartupAlgorithm;

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MS_FocSolution_F16_Param
{
    /**
     * Angle error value to do the transition.
     */
    Ifx_Math_Fract32 transitionAngleTolerance;

    /**
     * Acceleration limit of speed ramp in open-loop represented in Q30
     */
    Ifx_Math_Fract32 speedRampUpRateOpenLoopQ30;

    /**
     * Deceleration limit of speed ramp in open-loop represented in Q30
     */
    Ifx_Math_Fract32 speedRampDownRateOpenLoopQ30;

    /**
     * Acceleration limit of speed ramp in closed-loop represented in Q30
     */
    Ifx_Math_Fract32 speedRampUpRateClosedLoopQ30;

    /**
     * Deceleration limit of speed ramp in closed-loop represented in Q30
     */
    Ifx_Math_Fract32 speedRampDownRateClosedLoopQ30;

    /**
     * Speed PI proportional gain
     */
    Ifx_Math_Fract16Q speedPiPropGain;

    /**
     * Speed PI integral gain * sampling time
     */
    Ifx_Math_Fract16Q speedPiIntegGainSamplingTime;

    /**
     * Speed PI antiwindup gain * sampling time
     */
    Ifx_Math_Fract16Q speedPiAntiWindupGainSamplingTime;

    /**
     * Speed PreControl J/Ts static configuration
     */
    Ifx_Math_Fract16Q rotorInertiaOverSamplingTime;

    /**
     * Sector hysteresis band during startup
     */
    uint32_t startupSectorHysteresisBand;

    /**
     * Time required to do the smooth transition, in number of execution cycles.
     */
    uint16_t transitionTimeLimit_cycles;

    /**
     * Reference imaginary current in open loop
     */
    Ifx_Math_Fract16 startUpCurrentQ15;

    /**
     * Initial reference startup current
     */
    Ifx_Math_Fract16 initStartupCurrentQ15;

    /**
     * Ratio between the target D current for smooth transition and the startup current
     */
    Ifx_Math_Fract16 transitionDownDCurrentScalingQ14;

    /**
     * Startup current ramp up rate
     */
    Ifx_Math_Fract16 startUpCurrentRampUpRateQ15;

    /**
     * Quadrature current that will be applied when transitioning from open to closed loop if Direct Transition is
     * selected
     */
    Ifx_Math_Fract16 qCurrentAtTransitionQ15;

    /**
     * Minimum speed below which state machine goes into a standby mode (freewheeling)
     */
    Ifx_Math_Fract16 minimumSpeedThresholdQ15;

    /**
     * Minimum speed in catch on the fly mode, below which state machine stops the drive before it switches to run
     */
    Ifx_Math_Fract16 catchOnTheFlySpeedThresholdQ15;

    /**
     * Time delay before transitioning from "CatchOnTheFly" state to either "ZeroVoltageWithCurrentSensing" or "Run"
     * state
     */
    uint16_t catchOnTheFlyTimeout;

    /**
     * Transition speed for going from open to close loop
     */
    Ifx_Math_Fract16 transitionSpeedUpQ15;

    /**
     * Transition speed band
     */
    Ifx_Math_Fract16 transitionSpeedBandQ15;

    /**
     * Reference torque upper limit
     */
    Ifx_Math_Fract16 refTorqueUpperLimitQ15;

    /**
     * Reference torque lower limit
     */
    Ifx_Math_Fract16 refTorqueLowerLimitQ15;

    /**
     * Reference speed upper limit
     */
    Ifx_Math_Fract16 refSpeedUpperLimitQ15;

    /**
     * Reference speed lower limit
     */
    Ifx_Math_Fract16 refSpeedLowerLimitQ15;

    /**
     * Friction constant for speed precontrol
     */
    Ifx_Math_Fract16 frictionConstant;

    /**
     * Standby control mode
     */
    Ifx_MS_FocSolution_F16_StandbyMode standbyMode;

    /**
     * Startup algorithm to be used
     */
    Ifx_MS_FocSolution_F16_StartupAlgorithm startupAlgorithm;
} Ifx_MS_FocSolution_F16_Param;

/**
 * Composition of pointers to the parameter structures of the underlying components
 */
typedef struct Ifx_MS_FocSolution_F16_ParamComposition
{
    /**
     * Pointer to the parameter struct for the CurrentWaveAnalysis
     */
    Ifx_MDA_CurrentWaveAnalysis_F16_Param *const currentWaveAnalysisParam;

    /**
     * Pointer to the parameter struct of the FluxEstimator
     */
    Ifx_MDA_FluxEstimator_F16_Param *const fluxEstimatorParam;

    /**
     * Pointer to the parameter struct of the FocController
     */
    Ifx_MDA_FocController_F16_Param *const focControllerParam;

    /**
     * Pointer to the parameter struct of the IToFController
     */
    Ifx_MDA_IToFController_F16_Param *const iToFControllerParam;

    /**
     * Pointer to the parameter struct of the refCurrentGen
     */
    Ifx_MDA_RefCurrentGen_F16_Param *const refCurrentGenParam;

    /**
     * Pointer to the parameter struct of the VToFController
     */
    Ifx_MDA_VToFController_F16_Param *const vToFControllerParam;
} Ifx_MS_FocSolution_F16_ParamComposition;

/**
 * Control modes of the module
 */
typedef enum Ifx_MS_FocSolution_F16_ControlMode
{
    Ifx_MS_FocSolution_F16_ControlMode_vToF = 0, /**<Executes voltage-to-frequency control*/
    Ifx_MS_FocSolution_F16_ControlMode_foc  = 1, /**<Executes field oriented control*/
} Ifx_MS_FocSolution_F16_ControlMode;

/**
 * States of the FOC state machine
 */
typedef enum Ifx_MS_FocSolution_F16_State
{
    Ifx_MS_FocSolution_F16_State_init                          = 0, /**<FOC is in init state*/
    Ifx_MS_FocSolution_F16_State_off                           = 1, /**<FOC is in off state*/
    Ifx_MS_FocSolution_F16_State_zeroVoltageWithCurrentSensing = 2, /**<FOC is in zeroVoltageWithCurrentSensing state*/
    Ifx_MS_FocSolution_F16_State_catchOnTheFly                 = 3, /**<FOC is in catchOnTheFly state*/
    Ifx_MS_FocSolution_F16_State_fault                         = 4, /**<FOC is in fault state*/
    Ifx_MS_FocSolution_F16_State_run                           = 5, /**<FOC is in run state*/
    Ifx_MS_FocSolution_F16_State_rampDown                      = 6, /**<FOC is in ramp down state*/
} Ifx_MS_FocSolution_F16_State;

/**
 * States of the FOC substate machine
 */
typedef enum Ifx_MS_FocSolution_F16_SubState
{
    Ifx_MS_FocSolution_F16_SubState_openLoop                = 0, /**<Substate machine is open loop*/
    Ifx_MS_FocSolution_F16_SubState_transitionUp            = 1, /**<Substate machine is in transition up*/
    Ifx_MS_FocSolution_F16_SubState_closedLoop              = 2, /**<Substate machine is in closed loop*/
    Ifx_MS_FocSolution_F16_SubState_transitionDown          = 3, /**<Substate machine is in transition down*/
    Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle = 4, /**<Substate machine is in current wave analysis idle*/
    Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis     = 5, /**<Substate machine is in current wave analysis*/
} Ifx_MS_FocSolution_F16_SubState;

/**
 * Status of the FOC solution, containing the information about the control mode and state machine state
 */
typedef struct Ifx_MS_FocSolution_F16_Status
{
    /**
     * State of the FOC controller
     */
    Ifx_MS_FocSolution_F16_State state;

    /**
     * State of the substate machine
     */
    Ifx_MS_FocSolution_F16_SubState subState;

    /**
     * Status of the control mode
     */
    Ifx_MS_FocSolution_F16_ControlMode actualControlMode;
} Ifx_MS_FocSolution_F16_Status;

/**
 * Data for control mode execution
 */
typedef struct Ifx_MS_FocSolution_F16_ControlModeExecution
{
    /**
     * Current in UVW form
     */
    Ifx_Math_3PhaseFract16 currentsUVW;

    /**
     * Current in alpha-beta form
     */
    Ifx_Math_CmpFract16 currentsAlphaBeta;

    /**
     * BEMF voltage in UVW form
     */
    Ifx_Math_3PhaseFract16 bemfVoltageUVW;

    /**
     * DC Link voltage
     */
    Ifx_Math_Fract16 dcLinkVoltageQ15;

    /**
     * Voltage in alpha-beta form
     */
    Ifx_Math_CmpFract16 voltageAlphaBeta;

    /**
     * Previous voltage in alpha-beta form
     */
    Ifx_Math_CmpFract16 previousVoltageAlphaBeta;

    /**
     * FOC angle, coming from iToF in open loop and from the flux estimator in closed loop
     */
    uint32_t angle;
} Ifx_MS_FocSolution_F16_ControlModeExecution;

/**
 * Speed control mode data for the FOC solution
 */
typedef struct Ifx_MS_FocSolution_F16_SpeedControl
{
    /**
     * Instance of the speed precontrol module
     */
    Ifx_Math_SpeedPreControl_F16 speedPreControl;

    /**
     * Instance of the limiter module for limiting the reference speed
     */
    Ifx_Math_Limit_F16 speedLimit;

    /**
     * Instance of the limiter module for limiting the reference torque
     */
    Ifx_Math_Limit_F16 torqueLimit;

    /**
     * Instance of a rate limiter that limits the startup current rate for the foc controller in iToF.
     */
    Ifx_Math_RateLimit_F16 p_startCurrentRateLimit;

    /**
     * Transition speed for going close to open loop
     */
    Ifx_Math_Fract16 transitionSpeedDownQ15;

    /**
     * Control mode of the speed controller
     */
    Ifx_MS_FocSolution_F16_SpeedControlMode p_speedControlMode;

    /**
     * Torque output of the speed PI module
     */
    Ifx_Math_Fract16 torqueOutSpeedPi;

    /**
     * Torque output of the speed precontrol module
     */
    Ifx_Math_Fract16 torqueOutSpeedPreControl;

    /**
     * Torque output of the speed controller (PI controller & precontrol)
     */
    Ifx_Math_Fract16 torqueOutSpeedControl;

    /**
     * Torque output of the limiter module for limiting the reference torque
     */
    Ifx_Math_Fract16 torqueOutTorqueLimit;

    /**
     * Dynamic parameter of boolean type to enable or disable speed precontrol
     */
    bool p_enableSpeedPreControl;

    /**
     * Enables or disables the power stage
     */
    bool p_enablePowerStage;

    /**
     * Enables or disables the control
     */
    bool p_enableControl;

    /**
     * State machine fault clear setting
     */
    bool p_clearFault;

    /**
     * True if a clear fault was requested to the underlying modules
     */
    bool p_clearFaultIsRequested;

    /**
     * AntiWindup signal for speed controller
     */
    Ifx_Math_Pi_F16_AntiWindupCtrl antiWindupCtrl;
} Ifx_MS_FocSolution_F16_SpeedControl;

/**
 * Smooth transition data for the FOC solution
 */
typedef struct Ifx_MS_FocSolution_SmoothTransition
{
    /**
     * Half the speed band
     */
    Ifx_Math_Fract16 p_transitionSpeedBandHalfQ15;

    /**
     * Target  to ramp up D current to for smooth transition down
     */
    Ifx_Math_Fract16 p_transitionDownTargetDCurrentQ15;

    /**
     * Internal variable which holds the slope value needed to ramp up the Q current and ramp down the D current in
     * smooth transition down
     */
    Ifx_Math_Fract16 p_transitionDeltaQ15;
} Ifx_MS_FocSolution_SmoothTransition;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MS_FocSolution_F16
{
    /**
     * Instance of current wave analysis
     */
    Ifx_MDA_CurrentWaveAnalysis_F16 currentWaveAnalysis;

    /**
     * Instance of flux estimator
     */
    Ifx_MDA_FluxEstimator_F16 fluxEstimator;

    /**
     * Pointer to mha
     */
    mha_t *mha;

    /**
     * Instance of field oriented controller
     */
    Ifx_MDA_FocController_F16 focController;

    /**
     * Instance of modulator
     */
    Ifx_MAS_Modulator_F16 modulator;

    /**
     * Instance of the refCurrentGen module
     */
    Ifx_MDA_RefCurrentGen_F16 refCurrentGen;

    /**
     * Speed control related data
     */
    Ifx_MS_FocSolution_F16_SpeedControl speedControl;

    /**
     * Instance of Pi for speed control
     */
    Ifx_Math_Pi_F16 speedPi;

    /**
     * Control mode execution related data
     */
    Ifx_MS_FocSolution_F16_ControlModeExecution controlMode;

    /**
     * Instance of iToF
     */
    Ifx_MDA_IToFController_F16 iToF;

    /**
     * Instance of VToF
     */
    Ifx_MDA_VToFController_F16 vToF;

    /**
     * Instance of the acceleration limiter module
     */
    Ifx_Math_AccelLimit_F16 accelerationLimit;

    /**
     * Smooth transition related data
     */
    Ifx_MS_FocSolution_SmoothTransition smoothTransition;

    /**
     * Command for the d-q current
     */
    Ifx_Math_CmpFract16 dqCommand;

    /**
     * Parameter structure
     */
    Ifx_MS_FocSolution_F16_Param *param;

    /**
     * Status variable  for  FOC state
     */
    volatile Ifx_MS_FocSolution_F16_Status p_status;

    /**
     * Contains the module output variables
     */
    Ifx_MS_FocSolution_F16_Output p_output;

    /**
     * Previous reference Q current
     */
    Ifx_Math_Fract16 p_previousQCommand;

    /**
     * Transition counter, in number of cycles.
     */
    uint16_t p_transitionCounter_cycles;

    /**
     * Normalized rate limited speed
     */
    volatile Ifx_Math_Fract16 rateLimitInSpeedQ15;

    /**
     * Mid point between transition speed up and transition speed down, which are relevant for going from closed loop to
     * open loop and vice versa
     */
    Ifx_Math_Fract16 transitionSpeedMidQ15;

    /**
     * sets the control mode either FOC control or VToF control
     */
    Ifx_MS_FocSolution_F16_ControlMode p_controlMode;

    /**
     * Current reconstruction variables
     */
    Ifx_Math_CurrentReconstruction_info p_currentReconstructionInfo;

    /**
     * Enables or disables the direct interface
     */
    bool p_enableDirectInterface;

    /**
     * Flag to signal command Q current sign change
     */
    bool p_qCommandZeroCrossing;

    /**
     * Current reconstruction variables from the previous cycle
     */
    Ifx_Math_CurrentReconstruction_info previousCurrentReconstructionInfo;

    /**
     * Counter in cycles, which starts counting down after transitioning from the "CatchOnTheFly" state to the
     * "ZeroVoltageWithCurrentSensing" state, in case the speed is less than or equal to
     *  the "catchOnTheFlySpeedThreshold" and "enableControl" is true.
     */
    uint16_t p_catchOnTheFlyBrakingCycles;

    /**
     * Timer in cycles, which is reset every time before entering the "CatchOnTheFly" state and increments until it
     * reaches the "catchOnTheFlyTimeout" value
     */
    uint16_t catchOnTheFlyTimer;

    /**
     * Previous calc mode of reference current generator
     */
    Ifx_MDA_RefCurrentGen_F16_CalcMode p_previousCalcMode;

    /**
     * Voltage command in polar form
     */
    Ifx_Math_PolarFract16 p_voltageCommandPolar;
} Ifx_MS_FocSolution_F16;

#endif /*IFX_MS_FOCSOLUTION_F16_TYPES_H*/
