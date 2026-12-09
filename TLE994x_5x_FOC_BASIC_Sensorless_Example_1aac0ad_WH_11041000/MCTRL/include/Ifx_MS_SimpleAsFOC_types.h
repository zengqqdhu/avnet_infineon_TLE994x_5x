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
 * \file Ifx_MS_SimpleAsFOC_types.h
 * \brief This header file contains data type definitions and macros for the SimpleAsFOC.
 */

#ifndef IFX_MS_SIMPLE_AS_FOC_TYPES_H
#define IFX_MS_SIMPLE_AS_FOC_TYPES_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"
#include "Modulator.h"
#include "Ifx_MDA_FluxEstimator_F16.h"
#include "Ifx_MDA_SpeedEstimator_F16.h"
#include "Ifx_MDA_FocController_F16.h"
#include "Ifx_MDA_IToFController_F16.h"
#include "Ifx_MDA_RefCurrentGen_F16.h"
#include "PowerLimitation.h"
#include "Ifx_Math_AccelLimit_F16.h"
#include "mha.h"
#include "srv_state_machine.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
typedef enum Ifx_MS_SimpleAsFOC_ErrorState
{
    MC_ERRSTATE_NO_ERROR,       /* no error */
    MC_ERRSTATE_ERROR_OCCURRED, /* error occurred */
} Ifx_MS_SimpleAsFOC_ErrorState;
typedef struct Ifx_MS_SimpleAsFOC_ControlInput
{
    /**
     * Enable flag for MS state machine
     */
    bool enable;

    /**
     * Reference speed in RPM, used for rate limiting and transition to FOC
     */
    Ifx_Math_Fract16 referenceSpeed_rpm;
}Ifx_MS_SimpleAsFOC_ControlInput;

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MS_SimpleAsFOC_Param
{
    /**
     * Transition speed for going from open to closed loop
     */
    Ifx_Math_Fract16 transitionSpeedUpQ15;

    /**
     * Transition speed for going from closed to open loop
     */
    Ifx_Math_Fract16 transitionSpeedDownQ15;

    /**
     * Reference speed upper limit
     */
    Ifx_Math_Fract16 refSpeedUpperLimitQ15;

    /**
     * Reference speed lower limit
     */
    Ifx_Math_Fract16 refSpeedLowerLimitQ15;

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
     * Initial reference startup current
     */
    Ifx_Math_Fract16 initStartupCurrentQ15;

    /**
     * Reference imaginary current in open loop
     */
    Ifx_Math_Fract16 startUpCurrentQ15;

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
     * Reference torque upper limit
     */
    Ifx_Math_Fract16 refTorqueUpperLimitQ15;

    /**
     * Reference torque lower limit
     */
    Ifx_Math_Fract16 refTorqueLowerLimitQ15;

    /**
     * Speed PI proportional gain
     */
    Ifx_Math_Fract16Q speedPiPropGain;

    /**
     * Speed PI integral gain * sampling time
     */
    Ifx_Math_Fract16Q speedPiIntegGainSamplingTime;

    /**
     * Minimum speed below which state machine goes into a standby mode (freewheeling)
     */
    Ifx_Math_Fract16 minimumSpeedThresholdQ15;
} Ifx_MS_SimpleAsFOC_Param;
typedef struct Ifx_SimpleAssFOC_ParamComposition
{
    /**
     * Pointer to the parameter struct of the Modulator
     */
    Modulator_Param *const modulatorParam;

    /**
     * Pointer to the parameter struct of the FluxEstimator
     */
    Ifx_MDA_FluxEstimator_F16_Param *const fluxEstimatorParam;

    /**
     * Pointer to the parameter struct of the FluxEstimator
     */
    Ifx_MDA_SpeedEstimator_F16_Param *const speedEstimatorParam;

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
     * Pointer to the parameter struct of the PowerLimitation
     */
    PowerLimitation_Param *const powerLimitationParam;
} Ifx_MS_SimpleAsFOC_ParamComposition;
typedef struct
{
    t_stm_structure state_machine;

    /**
     * Pointer to the mha instance
     */
    mha_t *mha;

    /**
     * Pointer to the parameter composition
     */
    Ifx_MS_SimpleAsFOC_ParamComposition *paramComposition;

    /**
     * Parameter structure
     */
    Ifx_MS_SimpleAsFOC_Param *param;

    /**
     * Control input for the FOC
     */
    Ifx_MS_SimpleAsFOC_ControlInput controlInput;

    /**
     * Instance of modulator
     */
    Modulator modulator;

    /**
     * Instance of flux estimator
     */
    Ifx_MDA_FluxEstimator_F16 fluxEstimator;

    /**
     * Instance of speed estimator
     */
    Ifx_MDA_SpeedEstimator_F16 speedEstimator;

    /**
     * Instance of field oriented controller
     */
    Ifx_MDA_FocController_F16 focController;

    /**
     * Instance of the Reference Current Generator
     *
     */
    Ifx_MDA_RefCurrentGen_F16 refCurrentGen;

    /**
     * Instance of iToF
     */
    Ifx_MDA_IToFController_F16 iToF;
    PowerLimitation            powerLimitation;

    /* -------------- inputs from speedloop ------------------ */

    /**
     * Command for the d-q current
     */
    volatile Ifx_Math_CmpFract16 dqCommand;

    /**
     * Normalized rate limited speed
     */
    volatile Ifx_Math_Fract16 rateLimitInSpeedQ15;

    /* --------  end inputs from speedloop --------------------*/

    /**
     * Current in UVW form
     */
    Ifx_Math_3PhaseFract16 currentsUVW;

    /**
     * Current in alpha-beta form
     */
    Ifx_Math_CmpFract16 currentsAlphaBeta;

    /**
     * Current in d-q form
     */
    Ifx_Math_CmpFract16 currentsDQ;

    /**
     * DC Link voltage
     */
    Ifx_Math_Fract16 dcLinkVoltageQ15;

    /**
     * Current reconstruction variables
     */
    Ifx_Math_CurrentReconstruction_info p_nextCurrentReconstructionInfo;

    /**
     * Current reconstruction variables for the next cycle
     */
    Ifx_Math_CurrentReconstruction_info p_appliedCurrentReconstructionInfo;

    /**
     * Current reconstruction variables for the last cycle
     */
    Ifx_Math_CurrentReconstruction_info p_previousCurrentReconstructionInfo;

    /**
     * Voltage in d-q form
     */
    Ifx_Math_CmpFract16 voltageDQ;

    /**
     * Voltage in alpha-beta form
     */
    Ifx_Math_CmpFract16 voltageAlphaBeta;

    /**
     * Previous voltage in alpha-beta form
     */
    Ifx_Math_CmpFract16 previousVoltageAlphaBeta;

    /**
     * Instance of the limiter module for limiting the reference speed
     */
    Ifx_Math_Limit_F16 speedLimit;

    /**
     * Instance of the acceleration limiter module
     */
    Ifx_Math_AccelLimit_F16 accelerationLimit;

    /**
     * Instance of the limiter module for limiting the reference torque
     */
    Ifx_Math_Limit_F16 torqueLimit;

    /**
     * Instance of Pi for speed control
     */
    Ifx_Math_Pi_F16 speedPi;

    /**
     * AntiWindup signal for speed controller
     */
    Ifx_Math_Pi_F16_AntiWindupCtrl antiWindupCtrl;

    /**
     * Sine and cosine of the electrical angle
     */
    SinCos sinCos;

    /**
     * Estimated electrical speed
     */
    Ifx_Math_Fract16 estimatedSpeed;

    /**
     * Reference torque
     */
    Ifx_Math_Fract16 referenceTorque;

    /**
     * DC input current
     */
    Ifx_Math_Fract16 dcInputCurrent;

    /**
     * Error state
     */
    Ifx_MS_SimpleAsFOC_ErrorState errorState;
    bool closedLoopDirectionRejected;
    bool closedLoopDirectionLost;
    uint8_t observerTrackingSamples;
    uint8_t observerWaitSamples;
    uint8_t reverseSpeedSamples;
}Ifx_MS_SimpleAsFOC;

#endif /* IFX_MS_SIMPLE_AS_FOC_TYPES_H */
