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
 * \file Ifx_MS_FocSolution_F16.h
 * \brief This component takes input from user, e.g. reference speed, and drives a motor according to the control mode
 * configuration, such as FOC.
 */

#ifndef IFX_MS_FOCSOLUTION_F16_H
#define IFX_MS_FOCSOLUTION_F16_H

#include "Ifx_MS_FocSolution_F16_types.h"
#include "Ifx_MS_FocSolution_F16_controlMode.h"
#include "Ifx_MS_FocSolution_F16_speedControl.h"

#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_MAS_Modulator_F16.h"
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
#include "Ifx_Math_MulShRSat.h"
#include "Ifx_Math_Neg.h"
#include "Ifx_Math_Pi_F16.h"
#include "Ifx_Math_RateLimit_F16.h"
#include "Ifx_Math_SpeedPreControl_F16.h"
#include "Ifx_MCLTypes.h"

/**
 * Global variable which holds default parameter values
 */
extern Ifx_MS_FocSolution_F16_Param Ifx_MS_FocSolution_F16_g_defaultParam;

/**
 * Global variable which holds the default parameter structures composition
 */
extern Ifx_MS_FocSolution_F16_ParamComposition Ifx_MS_FocSolution_F16_g_defaultParamComposition;

/**
 *  \brief Initializes the FocSolution with default values and configured parameters.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [inout] param Pointer to the parameter structure containing the configuration of the component
 *
 *  \param [inout] paramComposition Pointer to the composition of pointers to the parameter structures of the
 * underlying components
 */
void Ifx_MS_FocSolution_F16_init(
    Ifx_MS_FocSolution_F16                  *self,
    Ifx_MS_FocSolution_F16_Param            *param,
    Ifx_MS_FocSolution_F16_ParamComposition *paramComposition,
    mha_t                                   *mha);

/**
 *  \brief Clears all faults from the module
 *
 *  This API clears all faults from the module. The module will be set to off state
 *  in the next call to executeSpeedControl(). A new fault will lead the module to
 *  fault state again.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MS_FocSolution_F16_clearFault(Ifx_MS_FocSolution_F16 *self)
{
    self->speedControl.p_clearFault = true;
}


/**
 *  \brief Enables or disables the power stage based on the input parameter enable
 *
 *  This API enables or disables the power stage based on the input parameter
 *  enable. If the input parameter is TRUE and no fault is detected, then the module
 *  will be set to zeroVoltageWithCurrentSensing or tristateCatchOnTheFly in the next call of executeSpeedControl()
 *  depending on the configuration of standByMode.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] enable Parameter of boolean type to enable or disable the power stage
 */
static inline void Ifx_MS_FocSolution_F16_enablePowerStage(Ifx_MS_FocSolution_F16 *self, bool enable)
{
    self->speedControl.p_enablePowerStage = enable;
}


/**
 *  \brief Enables or disables the speed control based on the input parameter enable
 *
 *  This API enables or disables the speed control based on the input parameter
 *  enable. If the input parameter is TRUE and no fault is detected, then the module
 *  will start the speed control in the next call to executeSpeedControl().
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] enable Parameter of boolean type to enable or disable the power stage
 */
static inline void Ifx_MS_FocSolution_F16_enableControl(Ifx_MS_FocSolution_F16 *self, bool enable)
{
    self->speedControl.p_enableControl = enable;
}


/**
 *  \brief Enables or disables the direct currents(DQ) command based on the input parameter
 *  enable
 *
 *  This API enables or disables the direct currents(DQ) based on the input
 *  parameter enable. If the input parameter is TRUE currents will be set directly
 *  as per the user input.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] enable Parameter of boolean type to enable or disable the direct interface
 */
static inline void Ifx_MS_FocSolution_F16_enableDirectInterface(Ifx_MS_FocSolution_F16 *self, bool enable)
{
    self->p_enableDirectInterface = enable;
}


/**
 *  \brief Gets the module output variables, containing the estimated speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [out] output Structure containing the module ouput
 */
static inline void Ifx_MS_FocSolution_F16_getOutput(
    Ifx_MS_FocSolution_F16        *self,
    Ifx_MS_FocSolution_F16_Output *output)
{
    *output = self->p_output;
}


/**
 *  \brief Gets the status of the module, containing the state machine state, sub state and actualControlMode
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Module status
 */
static inline Ifx_MS_FocSolution_F16_Status Ifx_MS_FocSolution_F16_getStatus(Ifx_MS_FocSolution_F16 *self)
{
    return self->p_status;
}


/**
 *  \brief Returns the component ID
 *
 *  \param [out] *componentID Variable to store the address of the component ID
 */
void Ifx_MS_FocSolution_F16_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Sets the tolerance between iToF angle and flux estimator angle while using IToF start up
 *
 *  This API sets the tolerance between iToF angle and flux estimator angle while using IToF start up. If the angle
 *  error between iToF and flux estimator is smaller than angle tolerance, a transition from transition up to close loop
 *  state is triggered.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] transitionAngleTolerance Angle error to perform the transition, greater or equal to 0, normalized by
 * 2*pi, in signed 32-bit format
 */
static inline void Ifx_MS_FocSolution_F16_setTransitionAngleTolerance(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract32        transitionAngleTolerance)
{
    self->param->transitionAngleTolerance = transitionAngleTolerance;
}


/**
 *  \brief Gets the tolerance between iToF angle and flux estimator angle while using IToF start up
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return angle tolerance
 */
static inline Ifx_Math_Fract32 Ifx_MS_FocSolution_F16_getTransitionAngleTolerance(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->transitionAngleTolerance;
}


/**
 *  \brief Returns the component version
 *
 *  \param [out] *componentVersion Variable to store the address of the component version
 */
void Ifx_MS_FocSolution_F16_getVersion(const Ifx_ComponentVersion **componentVersion);

/**
 *  \brief Sets the maximum transition time limit from transition up to close loop or from
 *  transition down to open loop state
 *
 *  This API sets the maximum time limit to do the transition from transition up state to close
 *  loop state and from transition down state to open loop state. In addition, it sets the slope
 *  needed for ramping the currents during smooth transition down.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] transitionTimeLimit_cycles Time limit to do the transition, in number of execution cycles
 */
void Ifx_MS_FocSolution_F16_setTransitionTimeLimit(Ifx_MS_FocSolution_F16 *self, uint16_t transitionTimeLimit_cycles);

/**
 *  \brief Gets the maximum transition time limit from transition up to close loop or from
 *  transition down to open loop state
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return transition time limit
 */
static inline uint16_t Ifx_MS_FocSolution_F16_getTransitionTimeLimit(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->transitionTimeLimit_cycles;
}


/**
 *  \brief Sets the absolute value of the quadrature current that will be applied when
 *  transitioning from open to closed loop when using a direct transition
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] qCurrentQ15 Quadrature current at transition, greater or equal to 0, normalized by the base
 * current, in Q15 format
 */
static inline void Ifx_MS_FocSolution_F16_setQCurrentAtTransition(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        qCurrentQ15)
{
    self->param->qCurrentAtTransitionQ15 = qCurrentQ15;
}


/**
 *  \brief Gets the absolute value of quadrature current that is applied when transitioning
 *  from open to closed loop when using a direct transition
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Quadrature current value
 */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getQCurrentAtTransition(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->qCurrentAtTransitionQ15;
}


/**
 *  \brief Enables or disables the speed precontrol based on the input parameter enable
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] enable Parameter of boolean type to enable or disable speed precontrol
 */
static inline void Ifx_MS_FocSolution_F16_enableSpeedPreControl(Ifx_MS_FocSolution_F16 *self, bool enable)
{
    self->speedControl.p_enableSpeedPreControl = enable;
}


/**
 *  \brief Sets the motor control mode to one of the Ifx_MS_FocSolution_F16_ControlMode
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] controlMode Parameter of enumeration type to set the control mode
 */
static inline void Ifx_MS_FocSolution_F16_setControlMode(
    Ifx_MS_FocSolution_F16            *self,
    Ifx_MS_FocSolution_F16_ControlMode controlMode)
{
    self->p_controlMode = controlMode;
}


/**
 *  \brief Gets the motor control mode
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
static inline Ifx_MS_FocSolution_F16_ControlMode Ifx_MS_FocSolution_F16_getControlMode(Ifx_MS_FocSolution_F16 *self)
{
    return self->p_controlMode;
}


/**
 *  \brief Checks if a clear fault request is pending
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return True if a clear fault request was made but still not processed by the module and
 * False otherwise
 */
static inline bool Ifx_MS_FocSolution_F16_clearFaultIsPending(Ifx_MS_FocSolution_F16 *self)
{
    return self->speedControl.p_clearFault;
}


/**
 *  \brief Sets the startup current and recalculates the target D current for smooth transition
 *
 *  This API sets the startup current and recalculates the transition down target D current as
 *  the product of the transition down D current scaling factor and the startup
 *  current. The target D current is the value to which the D current is ramped up
 *  to before entering the transition down state from the closed loop state.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] startUpCurrentQ15 startup current, greater or equal to 0, normalized by the base current, in Q15
 * format
 */
void Ifx_MS_FocSolution_F16_setStartUpCurrent(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16 startUpCurrentQ15);

/**
 *  \brief Gets the startup current
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return startup current
 */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getStartUpCurrent(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->startUpCurrentQ15;
}


/**
 *  \brief Sets the acceleration rate of the speed ramp in open-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] speedRampUpRateOpenLoopQ30 acceleration rate open-loop, greater or equal to zero, represented in Q30
 */
static inline void Ifx_MS_FocSolution_F16_setSpeedRampUpRateOpenLoop(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract32        speedRampUpRateOpenLoopQ30)
{
    self->param->speedRampUpRateOpenLoopQ30 = speedRampUpRateOpenLoopQ30;

    if ((self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_openLoop)
        || (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_transitionUp))
    {
        Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&self->accelerationLimit, speedRampUpRateOpenLoopQ30);
    }
}


/**
 *  \brief Gets the acceleration rate of the speed ramp in open-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return acceleration rate open-loop represented in Q30
 */
static inline Ifx_Math_Fract32 Ifx_MS_FocSolution_F16_getSpeedRampUpRateOpenLoop(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->speedRampUpRateOpenLoopQ30;
}


/**
 *  \brief Sets the deceleration rate of the speed ramp in open-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] speedRampDownRateOpenLoopQ30 deceleration rate open-loop, greater or equal to 0, represented in Q30
 */
static inline void Ifx_MS_FocSolution_F16_setSpeedRampDownRateOpenLoop(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract32        speedRampDownRateOpenLoopQ30)
{
    self->param->speedRampDownRateOpenLoopQ30 = speedRampDownRateOpenLoopQ30;

    if ((self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_openLoop)
        || (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_transitionDown))
    {
        Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&self->accelerationLimit, speedRampDownRateOpenLoopQ30);
    }
}


/**
 *  \brief Gets the deceleration rate of the speed ramp in open-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return deceleration rate open-loop represented in Q30
 */
static inline Ifx_Math_Fract32 Ifx_MS_FocSolution_F16_getSpeedRampDownRateOpenLoop(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->speedRampDownRateOpenLoopQ30;
}


/**
 *  \brief Sets the acceleration rate of the speed ramp in closed-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] speedRampUpRateClosedLoopQ30 acceleration rate closed-loop, greater or equal to 0, represented in Q30
 */
static inline void Ifx_MS_FocSolution_F16_setSpeedRampUpRateClosedLoop(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract32        speedRampUpRateClosedLoopQ30)
{
    self->param->speedRampUpRateClosedLoopQ30 = speedRampUpRateClosedLoopQ30;

    if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_closedLoop)
    {
        Ifx_Math_AccelLimit_F16_setSpeedStepUpLimit(&self->accelerationLimit, speedRampUpRateClosedLoopQ30);
    }
}


/**
 *  \brief Gets the acceleration rate of the speed ramp in closed-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return acceleration rate closed-loop, represented in Q30.
 */
static inline Ifx_Math_Fract32 Ifx_MS_FocSolution_F16_getSpeedRampUpRateClosedLoop(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->speedRampUpRateClosedLoopQ30;
}


/**
 *  \brief Sets the deceleration rate of the speed ramp in closed-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] speedRampDownRateClosedLoopQ30 deceleration rate closed-loop, greater or equal to 0, represented in Q30
 */
static inline void Ifx_MS_FocSolution_F16_setSpeedRampDownRateClosedLoop(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract32        speedRampDownRateClosedLoopQ30)
{
    self->param->speedRampDownRateClosedLoopQ30 = speedRampDownRateClosedLoopQ30;

    if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_closedLoop)
    {
        Ifx_Math_AccelLimit_F16_setSpeedStepDownLimit(&self->accelerationLimit, speedRampDownRateClosedLoopQ30);
    }
}


/**
 *  \brief Gets the deceleration rate of the speed ramp in closed-loop
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return deceleration rate closed-loop, represented in Q30
 */
static inline Ifx_Math_Fract32 Ifx_MS_FocSolution_F16_getSpeedRampDownRateClosedLoop(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->speedRampDownRateClosedLoopQ30;
}


/**
 *  \brief Sets the previous value of speed ramp.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] speedRampPreviousValue Previous value of the speed ramp
 */
static inline void Ifx_MS_FocSolution_F16_setSpeedRampPreviousValue(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        speedRampPreviousValue)
{
    Ifx_Math_AccelLimit_F16_setSpeedStepPreviousValue(&self->accelerationLimit, speedRampPreviousValue);
}


/**
 *  \brief Gets the previous value of the speed ramp
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return previous value of the speed ramp
 */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getSpeedRampPreviousValue(Ifx_MS_FocSolution_F16 *self)
{
    return Ifx_Math_AccelLimit_F16_getSpeedStepPreviousValue(&self->accelerationLimit);
}


/**
 *  \brief Sets the transition down D current scaling factor and recalculates the target D current
 *
 *  This API sets the internal variable which stores the transition down D current
 *  scaling factor which is the ratio between the target D current for smooth
 *  transition and the startup current. The target D current is the value to which
 *  the D current is ramped up to before entering the transition down state from the
 *  closed loop state. In addition, it also recalculates the transition down target D
 *  current as the product of the transition down D current scaling factor and the
 *  startup current. The transition down D current scaling factor shall be between 0
 *  and 2-2^(-14), in Q14. If the input parameter is less than zero, then the
 *  internal parameter will be set to zero.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] transitionDownDCurrentScalingQ14 Scaling factor by which the startup current is multiplied to
 * determine the target D current during smooth transition down,
 * between 0 and 2-2^(-14), in Q14
 */
void Ifx_MS_FocSolution_F16_setTransitionDownDCurrentScalingQ14(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        transitionDownDCurrentScalingQ14);

/**
 *  \brief Gets the transition down D current scaling factor
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return internal variable transitionDownDCurrentScalingQ14
 */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getTransitionDownDCurrentScalingQ14(
    Ifx_MS_FocSolution_F16 *self)
{
    return self->param->transitionDownDCurrentScalingQ14;
}


/**
 *  \brief Sets the startup current ramp up rate
 *
 *  This API sets the ramp up rate of the startup current at the beginning of the IToF start up.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] startUpCurrentRampUpRateQ15 Startup current ramp up rate, greater or equal to 0, in Q15
 */
static inline void Ifx_MS_FocSolution_F16_setStartUpCurrentRampUpRate(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        startUpCurrentRampUpRateQ15)
{
    self->param->startUpCurrentRampUpRateQ15 = startUpCurrentRampUpRateQ15;

    /* Set rate limiter rates symmetrically */
    Ifx_Math_RateLimit_F16_setUpRate(&(self->speedControl.p_startCurrentRateLimit),
        self->param->startUpCurrentRampUpRateQ15);
    Ifx_Math_RateLimit_F16_setDownRate(&(self->speedControl.p_startCurrentRateLimit),
        self->param->startUpCurrentRampUpRateQ15);
}


/**
 *  \brief Sets the transition speed up
 *
 *  This API sets the transition speed up, above which a transition from startup algorithm like IToF to closed-loop
 *  control is initiated.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] transitionSpeedUpQ15 Speed threshold to transition from open to closed loop, greater than 0,
 * normalized by the base speed, in Q15
 */
void Ifx_MS_FocSolution_F16_setTransitionSpeedUp(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16 transitionSpeedUpQ15);

/**
 *  \brief Sets the transition speed band
 *
 *  This API sets the transition speed band, which is the hysteresis band between the transition speed up and the
 *  transition speed down. If the motor speed drops below transition speed down, a transition from closed-loop control
 * to
 *  startup algorithm like IToF is initiated.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] transitionSpeedBandQ15 Difference between up and down transition speeds, greater than 0, normalized by
 * the base speed, in Q15
 */
void Ifx_MS_FocSolution_F16_setTransitionSpeedBand(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        transitionSpeedBandQ15);

/**
 *  \brief Sets the upper limit of the reference torque
 *
 *  This API sets the reference torque upper limit of the speed PI controller output.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] refTorqueUpperLimitQ15 Reference torque upper limit, normalized by the mechanical base torque, in Q15
 */
static inline void Ifx_MS_FocSolution_F16_setRefTorqueUpperLimit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refTorqueUpperLimitQ15)
{
    self->param->refTorqueUpperLimitQ15 = refTorqueUpperLimitQ15;
    Ifx_Math_Limit_F16_setUpperLimit(&(self->speedControl.torqueLimit), refTorqueUpperLimitQ15);
}


/**
 *  \brief Sets the lower limit of the reference torque
 *
 *  This API sets the reference torque lower limit of the speed PI controller output.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] refTorqueLowerLimitQ15 Reference torque lower limit, normalized by the mechanical base torque, in Q15
 */
static inline void Ifx_MS_FocSolution_F16_setRefTorqueLowerLimit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refTorqueLowerLimitQ15)
{
    self->param->refTorqueLowerLimitQ15 = refTorqueLowerLimitQ15;
    Ifx_Math_Limit_F16_setLowerLimit(&(self->speedControl.torqueLimit), refTorqueLowerLimitQ15);
}


/**
 *  \brief Sets the proportional gain of the speed PI controller
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] propGain Proportional gain
 *
 *  \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MS_FocSolution_F16_setSpeedPiPropGain(Ifx_MS_FocSolution_F16 *self, Ifx_Math_Fract16Q propGain);

/**
 *  \brief Gets the speed PI proportional gain
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Speed PI proportional gain
 */
Ifx_Math_Fract16Q Ifx_MS_FocSolution_F16_getSpeedPiPropGain(Ifx_MS_FocSolution_F16 *self);

/**
 *  \brief Sets the product of integral gain and sample time of the speed PI controller
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] integGainSamplingTime Product of integral gain and sample time
 *
 *  \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MS_FocSolution_F16_setSpeedPiIntegGainSamplingTime(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16Q       integGainSamplingTime);

/**
 *  \brief Gets the speed PI product of integral gain and sampling time
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Speed PI product of integral gain and sampling time
 */
Ifx_Math_Fract16Q Ifx_MS_FocSolution_F16_getSpeedPiIntegGainSamplingTime(Ifx_MS_FocSolution_F16 *self);

/**
 *  \brief Sets the upper limit of the reference speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] refSpeedUpperLimitQ15 Upper speed limit
 */
void Ifx_MS_FocSolution_F16_setRefSpeedUpperLimit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refSpeedUpperLimitQ15);

/**
 *  \brief Sets the lower limit of the reference speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] refSpeedLowerLimitQ15
 */
void Ifx_MS_FocSolution_F16_setRefSpeedLowerLimit(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        refSpeedLowerLimitQ15);

/**
 *  \brief Gets the lower limit of the reference speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return refSpeedLowerLimitQ15
 */
Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getRefSpeedLowerLimit(Ifx_MS_FocSolution_F16 *self);

/**
 *  \brief Gets the upper limit of the reference speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return refSpeedUpperLimitQ15
 */
Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getRefSpeedUpperLimit(Ifx_MS_FocSolution_F16 *self);

/**
 * \brief Sets the startup sector hysteresis band parameter, between 0 and 30 degrees
 *
 * This function sets the startup sector hysteresis band parameter to a value between 0 and 30 degrees. In
 * addition, it sets the sector hysteresis band parameter of the Modulator if the FocSolution substate is in open loop.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] startupSectorHysteresisBand Startup sector hysteresis band
 */
void Ifx_MS_FocSolution_F16_setStartupSectorHysteresisBand(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                startupSectorHysteresisBand);

/**
 * \brief Gets the startup sector hysteresis band parameter
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Startup sector hysteresis band parameter
 */
static inline uint32_t Ifx_MS_FocSolution_F16_getStartupSectorHysteresisBand(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->startupSectorHysteresisBand;
}


/**
 * \brief Sets the standby mode
 *
 * This function sets the standby mode parameter to one of its enumeration values.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] standbyMode parameter enumeration value
 */
void Ifx_MS_FocSolution_F16_setStandbyMode(
    Ifx_MS_FocSolution_F16            *self,
    Ifx_MS_FocSolution_F16_StandbyMode standbyMode);

/**
 * \brief Gets the standby mode
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Standby mode parameter value
 */
static inline Ifx_MS_FocSolution_F16_StandbyMode Ifx_MS_FocSolution_F16_getStandbyMode(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->standbyMode;
}


/**
 * \brief Sets the catch-on-the-fly speed threshold
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] catchOnTheFlySpeedThresholdQ15 speed threshold in Q15 format (only positive values are allowed)
 */
void Ifx_MS_FocSolution_F16_setCatchOnTheFlySpeedThreshold(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        catchOnTheFlySpeedThresholdQ15);

/**
 * \brief Gets the catch-on-the-fly speed threshold
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Catch on the fly speed threshold parameter in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getCatchOnTheFlySpeedThreshold(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->catchOnTheFlySpeedThresholdQ15;
}


/**
 * \brief Sets the catch-on-the-fly timeout parameter
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] catchOnTheFlyTimeout Time delay before transitioning from "CatchOnTheFly" state to either
 * "ZeroVoltageWithCurrentSensing" or "Run" state
 */
static inline void Ifx_MS_FocSolution_F16_setCatchOnTheFlyTimeout(
    Ifx_MS_FocSolution_F16 *self,
    uint16_t                catchOnTheFlyTimeout)
{
    self->param->catchOnTheFlyTimeout = catchOnTheFlyTimeout;
}


/**
 * \brief Gets the catch-on-the-fly timeout parameter
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Time delay before transitioning from "CatchOnTheFly" state to either "ZeroVoltageWithCurrentSensing" or "Run"
 *  state
 */
static inline uint16_t Ifx_MS_FocSolution_F16_getCatchOnTheFlyTimeout(Ifx_MS_FocSolution_F16 *self)
{
    return self->param->catchOnTheFlyTimeout;
}


/**
 * \brief Sets the startup algorithm
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] startupAlgorithm Startup algorithm to be used
 *
 *  \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MS_FocSolution_F16_setStartupAlgorithm(
    Ifx_MS_FocSolution_F16                 *self,
    Ifx_MS_FocSolution_F16_StartupAlgorithm startupAlgorithm);

/**
 * \brief Gets the startup algorithm
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Startup algorithm currently in use
 */
static inline Ifx_MS_FocSolution_F16_StartupAlgorithm Ifx_MS_FocSolution_F16_getStartupAlgorithm(
    Ifx_MS_FocSolution_F16 *self)
{
    return self->param->startupAlgorithm;
}


/**
 * \brief Set the rotor inertia over sampling time
 *
 * This function sets the rotor inertia over sampling time within FocSolution and SpeedPreControl.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] rotorInertiaOverSamplingTime Rotor inertia over sampling time
 * \return Result code for setting the new parameter value
 */
static inline Ifx_Result Ifx_MS_FocSolution_F16_setRotorInertiaOverSamplingTime(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16Q       rotorInertiaOverSamplingTime)
{
    Ifx_Result result;
    result = Ifx_Math_SpeedPreControl_F16_setRotorInertiaOverSamplingTime(&(self->speedControl.speedPreControl),
        rotorInertiaOverSamplingTime);

    if (result == Ifx_Result_NoError)
    {
        self->param->rotorInertiaOverSamplingTime = rotorInertiaOverSamplingTime;
    }

    return result;
}


/**
 * \brief Get the rotor inertia over sampling time
 *
 * \param [in] self Reference to structure that contains instance data members
 *
 * \return Rotor inertia over sampling time
 */
static inline Ifx_Math_Fract16Q Ifx_MS_FocSolution_F16_getRotorInertiaOverSamplingTime(
    const Ifx_MS_FocSolution_F16 *self)
{
    return self->param->rotorInertiaOverSamplingTime;
}


/**
 * \brief Set the friction constant
 *
 * This function sets the friction constant within FocSolution and SpeedPreControl.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] frictionConstant Friction constant
 * \return Result code for setting the new parameter value
 */
static inline Ifx_Result Ifx_MS_FocSolution_F16_setFrictionConstant(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_Fract16        frictionConstant)
{
    Ifx_Result result;
    result =
        Ifx_Math_SpeedPreControl_F16_setFrictionConstant(&(self->speedControl.speedPreControl), frictionConstant);

    if (result == Ifx_Result_NoError)
    {
        self->param->frictionConstant = frictionConstant;
    }

    return result;
}


/**
 * \brief Get the friction constant
 *
 * \param [in] self Reference to structure that contains instance data members
 *
 * \return Friction constant
 */
static inline Ifx_Math_Fract16 Ifx_MS_FocSolution_F16_getFrictionConstant(const Ifx_MS_FocSolution_F16 *self)
{
    return self->param->frictionConstant;
}


#endif /*IFX_MS_FOCSOLUTION_F16_H*/
