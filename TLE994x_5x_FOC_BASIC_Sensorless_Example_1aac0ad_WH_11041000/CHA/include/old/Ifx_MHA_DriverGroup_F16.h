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
 * \file Ifx_MHA_DriverGroup_F16.h
 * \brief Interface component, which provides a hardware agnostic interface to the hardware specific MHA components.
 */

#ifndef IFX_MHA_DRIVERGROUP_F16_H
#define IFX_MHA_DRIVERGROUP_F16_H
#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_MHA_BridgeDrv_F16_TLE994x_5x.h"
#include "Ifx_MHA_MeasurementADC_F16_TLE994x_5x.h"
#include "Ifx_MHA_PatternGen_F16_TLE994x_5x.h"
#include "Ifx_MHA_PatternGen_F16_TLE994x_5x_Cfg.h"
#include "Ifx_Math.h"
#include "Ifx_Math_BEMFADC_F16.h"
#include "Ifx_MHA_DriverGroup_F16_Cfg.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * \brief Contains the output variables of this component.
 */
typedef struct Ifx_MHA_DriverGroup_F16_Output
{
    /**
     * Three phase currents
     */
    Ifx_Math_3PhaseFract16 currentsUVW;

    /**
     * BEMF voltage scaled by the base voltage, represented in Q15
     */
    Ifx_Math_PolarFract16 bemfVoltage;

    /**
     * Shunt current measurements, scaled by the base current, represented in Q15
     */
    Ifx_Math_Fract16 shuntCurrentsQ15[2];

    /**
     * DC Link voltage, scaled by the base voltage, represented in Q15
     */
    Ifx_Math_Fract16 dcLinkVoltageQ15;

    /**
     * Flag to indicate that the initial speed angle is available
     */
    bool initialSpeedAngleAvailable;
} Ifx_MHA_DriverGroup_F16_Output;

/**
 * Steps for MHA clear fault
 */
typedef enum Ifx_MHA_DriverGroup_F16_ClearFaultSteps
{
    Ifx_MHA_DriverGroup_F16_ClearFaultSteps_clearFaultMeasurementADC = 0, /**<1st clear fault step of TLE994x_5x
                                                                           * variants
                                                                           * clearing MeasurementADC faults*/
    Ifx_MHA_DriverGroup_F16_ClearFaultSteps_clearFaultBridgeDrv      = 1, /**<2nd clear fault step of TLE994x_5x
                                                                           * variants
                                                                           * clearing BridgeDrv faults*/
} Ifx_MHA_DriverGroup_F16_ClearFaultSteps;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MHA_DriverGroup_F16
{
    /**
     * Instance of bridge driver for TLE994x_5x devices
     */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x bridgeDrv;

    /**
     * Instance of measurement ADC for TLE994x_5x devices
     */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x measurementADC;

    /**
     * Instance of pattern generator for TLE994x_5x devices
     */
    Ifx_MHA_PatternGen_F16_TLE994x_5x patternGen;

    /**
     * Instance of BEMFADC for TLE994x_5x devices
     */
    Ifx_Math_BEMFADC_F16 bemfAdc;

    /**
     * Output variables of the component
     */
    Ifx_MHA_DriverGroup_F16_Output p_output;

    /**
     * Steps for MHA clear fault
     */
    Ifx_MHA_DriverGroup_F16_ClearFaultSteps p_clearFaultSteps;

    /**
     * Counter for the PWM periods within one current control loop execution
     */
    uint8_t pwmPeriodCounter;
} Ifx_MHA_DriverGroup_F16;

/**
 *  \brief Clears fault status of all the underlying components on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Indicates whether the "ClearFault" request is propagated to all underlying
 *  components.
 */
static inline bool Ifx_MHA_DriverGroup_F16_clearFaults(Ifx_MHA_DriverGroup_F16 *self)
{
    /* Flag whether the clear fault request has been propagated to all underlying components. */
    bool clearFaultPropagated;
    clearFaultPropagated = false;

    /* Clear faults of potentially interdependent components in the following order:
     *  1) MeasurementADC
     *  2) BridgeDrv
     */
    if (self->p_clearFaultSteps == Ifx_MHA_DriverGroup_F16_ClearFaultSteps_clearFaultMeasurementADC)
    {
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFault(&self->measurementADC);
        self->p_clearFaultSteps = Ifx_MHA_DriverGroup_F16_ClearFaultSteps_clearFaultBridgeDrv;
    }
    else if (self->p_clearFaultSteps == Ifx_MHA_DriverGroup_F16_ClearFaultSteps_clearFaultBridgeDrv)
    {
        if (Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFaultIsPending(&(self->measurementADC)) == false)
        {
            Ifx_MHA_BridgeDrv_F16_TLE994x_5x_clearFault(&self->bridgeDrv);
            self->p_clearFaultSteps = Ifx_MHA_DriverGroup_F16_ClearFaultSteps_clearFaultMeasurementADC;
            clearFaultPropagated    = true;
        }
    }
    else
    {
        /* Do nothing. */
    }

    /* Clear fault of patternGen in parallel. */
    Ifx_MHA_PatternGen_F16_TLE994x_5x_clearFault(&self->patternGen);

    return clearFaultPropagated;
}


/**
 *  \brief Enables or disables all the underlying components on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \param [in] enable Flag for required operation
 */
void Ifx_MHA_DriverGroup_F16_enableModules(Ifx_MHA_DriverGroup_F16 *self, bool enable);

/**
 *  \brief Enables or disables BEMF sensing and conversion on TLE994x_5x.
 *
 *  Uses pattern generator IDLE mode and enables or disables the BEMF ADC
 *  to control BEMF sensing and conversion.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \param [in] enable Flag for required operation
 */
void Ifx_MHA_DriverGroup_F16_enableModulesForBemfSensing(Ifx_MHA_DriverGroup_F16 *const self, bool enable);

/**
 *  \brief Returns the component ID.
 *
 *  \param [out] componentID Pointer to a pointer to store the address of the component ID.
 */
void Ifx_MHA_DriverGroup_F16_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Initializes all the underlying components on TLE994x_5x.
 *  This API calls the init functions of the underlying components and configures
 *  the T6 timer of the GPT12 peripheral according to the statically configured
 *  speed loop period.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *  \param [inout] param Pointer to parameter structure containing configuration of the underlying component.
 */
void Ifx_MHA_DriverGroup_F16_initModules(
    Ifx_MHA_DriverGroup_F16 *const    self,
    Ifx_Math_BEMFADC_F16_Param *const param);

/**
 * \brief Executes fast task operations for the BEMF voltage calculation.
 *
 * - Executes the BEMF ADC state machine and its BEMF signal processing.
 * - Determines the initial speed available flag, based on the the BEMF ADC state.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 * \param [in] speedQ15 Motor speed, normalized represented in Q15
 */
void Ifx_MHA_DriverGroup_F16_calculateBEMFVoltageFastTask(
    Ifx_MHA_DriverGroup_F16 *const self,
    Ifx_Math_Fract16               speedQ15);

/**
 * \brief Executes slow task operations for the BEMF voltage calculation.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 * \param [in] speedQ15 Input speed, normalized
 */
void Ifx_MHA_DriverGroup_F16_calculateBEMFVoltageSlowTask(
    Ifx_MHA_DriverGroup_F16 *const self,
    Ifx_Math_Fract16               speedQ15);

/**
 *  \brief Checks if all the underlying components are in on state and not idle on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \return Indicates whether all of the underlying components are in on state and not idle.
 */
static inline bool Ifx_MHA_DriverGroup_F16_checkStateOn(Ifx_MHA_DriverGroup_F16 *self)
{
    bool measurementADCStateOn;
    bool patternGenStateOn;
    bool patternGenIdle;
    bool bridgeDrvStateOn;
    measurementADCStateOn = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_isInStateOn(&self->measurementADC);
    patternGenStateOn     = Ifx_MHA_PatternGen_F16_TLE994x_5x_isInStateOn(&self->patternGen);
    patternGenIdle        = Ifx_MHA_PatternGen_F16_TLE994x_5x_getIdle(&self->patternGen);
    bridgeDrvStateOn      = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_isInStateOn(&self->bridgeDrv);

    return measurementADCStateOn
           && patternGenStateOn
           && (!patternGenIdle)
           && bridgeDrvStateOn;
}


/**
 *  \brief Checks if the underlying components are in correct state for usage of BEMF comparators on TLE994x_5x.
 *
 *  The measurement ADC must be in on state, but pattern generator in off state to allow BEMF sensing.
 *  Also the bridge driver must be in on state. Due to the usage of the internal comparators for BEMF sensing,
 *  the components state should be one of the three operational states.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \return Indicates whether the underlying components are in on state.
 */
static inline bool Ifx_MHA_DriverGroup_F16_checkStatesCorrectForBemfSensing(Ifx_MHA_DriverGroup_F16 *self)
{
    bool measurementADCStateOn;
    bool patternGenStateOn;
    bool patternGenIdle;
    bool bridgeDrvStateOn;

    /* Get and check the status of all relevant components */
    measurementADCStateOn = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_isInStateOn(&self->measurementADC);
    patternGenStateOn     = Ifx_MHA_PatternGen_F16_TLE994x_5x_isInStateOn(&self->patternGen);
    patternGenIdle        = Ifx_MHA_PatternGen_F16_TLE994x_5x_getIdle(&self->patternGen);
    bridgeDrvStateOn      = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_isInStateOn(&self->bridgeDrv);

    return measurementADCStateOn
           && patternGenStateOn
           && patternGenIdle
           && bridgeDrvStateOn;
}


/**
 *  \brief Returns the component version.
 *
 *  \param [out] componentVersion Pointer to a pointer to store the address of the component version.
 */
void Ifx_MHA_DriverGroup_F16_getVersion(const Ifx_ComponentVersion **componentVersion);

/**
 *  \brief Checks if all the underlying components are in off state on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \return Indicates whether all of the underlying components are in off state.
 */
static inline bool Ifx_MHA_DriverGroup_F16_checkStateOff(Ifx_MHA_DriverGroup_F16 *self)
{
    /* Variable declaration */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status measurementADCStatus;
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status      bridgeDrvStatus;
    Ifx_MHA_PatternGen_F16_TLE994x_5x_Status     patternGenStatus;
    bool                                         returnValue;

    /* Get the status of all components. */
    measurementADCStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getStatus(&self->measurementADC);
    bridgeDrvStatus      = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getStatus(&self->bridgeDrv);
    patternGenStatus     = Ifx_MHA_PatternGen_F16_TLE994x_5x_getStatus(&self->patternGen);

    /* Check if all components are in the off state */
    if ((measurementADCStatus.state == Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off)
        && (bridgeDrvStatus.state == Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off)
        && (patternGenStatus.state == Ifx_MHA_PatternGen_F16_TLE994x_5x_State_off))
    {
        returnValue = true;
    }
    else
    {
        returnValue = false;
    }

    return returnValue;
}


/**
 *  \brief Fault check for all the underlying components on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \return Indicates whether any of the underlying components are in fault state.
 */
bool Ifx_MHA_DriverGroup_F16_checkFaults(Ifx_MHA_DriverGroup_F16 *self);

/**
 *  \brief Checks if any of the underlying components are in FaultIsPending state on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \return Indicates whether any of the underlying components are in ClearFaultIsPending state.
 */
static inline bool Ifx_MHA_DriverGroup_F16_anyClearFaultIsPending(Ifx_MHA_DriverGroup_F16 *self)
{
    /* Holds the overall result of the underlying components clearFaultIsPending. */
    bool clearFaultIsPending = false;

    /* MHA components fault is pending. */
    if (Ifx_MHA_BridgeDrv_F16_TLE994x_5x_clearFaultIsPending(&(self->bridgeDrv)) == true)
    {
        clearFaultIsPending = true;
    }
    else if (Ifx_MHA_PatternGen_F16_TLE994x_5x_clearFaultIsPending(&(self->patternGen)) == true)
    {
        clearFaultIsPending = true;
    }
    else
    {
        /* Do nothing. */
    }

    /* Return whether clear fault of any underlying component is still pending. */
    return clearFaultIsPending;
}


/**
 *  \brief Sets function for comparator values on TLE994x_5x.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \param [in] compareValues_tick Pointer to compare values for the switches: first three up count, second three down
 *  count.
 *
 *  \param [in] triggerTime_tick Pointer to first and second time trigger, in clock ticks.
 */
static inline void Ifx_MHA_DriverGroup_F16_setCompVal(
    Ifx_MHA_DriverGroup_F16 *self,
    uint16_t                *compareValues_tick,
    uint16_t                *triggerTime_tick)
{
    Ifx_MHA_PatternGen_F16_TLE994x_5x_execute(&(self->patternGen), compareValues_tick, triggerTime_tick);
}


/**
 *  \brief Executes the BridgeDriver cyclic functions to detect and react to potential
 *  hardware faults.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 */
static inline void Ifx_MHA_DriverGroup_F16_executeBridgeDriver(Ifx_MHA_DriverGroup_F16 *self)
{
    /* Execute state machine. */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_execute(&(self->bridgeDrv));
}


/**
 *  \brief Executes the ADC state machine. The phase currents and DC Link voltage measured
 *  in the last cycle are retrieved from the ADC and then the 3 phase currents are
 *  reconstructed.
 *
 *  Note 1: This implementation variant is for TLE994x_5x with single shunt topology.
 *  Note 2: This API must be called after the ADC measurements of one measurement
 *  cycle are completed.
 *  Note 3: It must be ensured that the reconstruction info fits to the current
 *  measurement point.
 *  Note 4: The ADC state machine must be in state on for valid measurements. See
 *  Ifx_MHA_MeasurementADC_F16_[platform]_execute for details.
 *
 *  Inputs and outputs of this API with [valid ranges]:
 *  <ul>
 *  <li>[inout] .measurementADC Reference to measurement ADC instance [!= null]</li>
 *  <li>[inout] .measurementADC.p_status.state [== State_on]</li>
 *  <li>[out] .p_output.currentsUVW Reconstructed three phase currents, when ADC is
 *  on</li>
 *  <li>[out] .p_output.dcLinkVoltageQ15 Measured DC Link voltage, when ADC is
 *  on</li>
 *  <li>[out] .p_output.shuntCurrentsQ15 Measured shunt currents, when ADC is
 *  on</li>
 *  </ul>
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \param [in] currentReconstructionInfo Current reconstruction info for last cycle.
 */
void Ifx_MHA_DriverGroup_F16_measureAndReconstruct(
    Ifx_MHA_DriverGroup_F16            *self,
    Ifx_Math_CurrentReconstruction_info currentReconstructionInfo);

/**
 *  \brief Gets the output variables of the component.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \param [out] output Structure containing the output of the component.
 */
static inline void Ifx_MHA_DriverGroup_F16_getOutput(
    Ifx_MHA_DriverGroup_F16        *self,
    Ifx_MHA_DriverGroup_F16_Output *output)
{
    *output = self->p_output;
}


/**
 *  \brief Current control callback to trigger new period.
 *
 *  \param [inout] self Reference to structure that contains instance data members.
 *
 *  \return Notification to trigger fast control-loop.
 */
static inline bool Ifx_MHA_DriverGroup_F16_onPeriodMatchCallback(Ifx_MHA_DriverGroup_F16 *self)
{
    bool retVal = false;

    /* Store values */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_onPeriodMatch(&(self->measurementADC));

#if (IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR > 1)

    /* Synchronize ADC measurement and output of PWM pattern within current control loop and PWM period. */
    if (self->pwmPeriodCounter == 0)
    {
        /* Swap ADC measurement write index directly at the beginning of the first PWM period of current control loop to
         * ensure stored measurement values from previous current control loop are not overwritten in actual current
         * control loop. */
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_swapCurrentMeasurementWriteIndex(&(self->measurementADC));

        /* Disable update of PWM pattern at the beginning of a new current control loop. */
        Ifx_MHA_PatternGen_F16_TLE994x_5x_prepareForNewCurrentLoop(&(self->patternGen));

        /* Trigger current control loop*/
        retVal = true;
    }
    else if (self->pwmPeriodCounter == (uint8_t)(IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR - 1))
    {
        /* Enable update of PWM pattern at the beginning of the last PWM period of current control loop. */
        Ifx_MHA_PatternGen_F16_TLE994x_5x_updateIfReady(&(self->patternGen));
    }

    self->pwmPeriodCounter++;

    if (self->pwmPeriodCounter >= IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR)
    {
        /* Reset the counter */
        self->pwmPeriodCounter = 0u;
    }

#else

    /* Swap ADC measurement write index directly at the beginning of the first PWM period of current control loop to
     * ensure stored measurement values from previous current control loop are not overwritten in actual current
     * control loop. */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_swapCurrentMeasurementWriteIndex(&(self->measurementADC));
    retVal = true;
#endif /* (IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR > 1) */

    return retVal;
}


/**
 * \brief Returns if initial speed and angle are available.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 * \return True if initial speed and angle are available, false otherwise.
 */
static inline bool Ifx_MHA_DriverGroup_F16_isInitialSpeedAngleAvailable(Ifx_MHA_DriverGroup_F16 *self)
{
    return self->p_output.initialSpeedAngleAvailable;
}


/**
 * \brief Clears the initial speed and angle are available flag.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 */
static inline void Ifx_MHA_DriverGroup_F16_clearInitialSpeedAngleAvailable(Ifx_MHA_DriverGroup_F16 *self)
{
    self->p_output.initialSpeedAngleAvailable = false;
}


/**
 * \brief Returns the initial speed estimated by the BEMFADC based on the BEMF voltage signals.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 *
 * \return Initial estimated speed in Q15 format.
 */
static inline Ifx_Math_Fract16 Ifx_MHA_DriverGroup_F16_getInitialSpeed(Ifx_MHA_DriverGroup_F16 *const self)
{
    return Ifx_Math_BEMFADC_F16_getInitialSpeed(&self->bemfAdc);
}


/**
 * \brief Returns whether the speed signal of the BEMF speed estimation is stable.
 *
 * \param [inout] self Reference to structure that contains instance data members.
 *
 * \return Flag which indicates if the BEMF speed estimation signal is stable or not.
 */
static inline bool Ifx_MHA_DriverGroup_F16_BEMFSpeedEstimationIsStable(Ifx_MHA_DriverGroup_F16 *self)
{
    Ifx_Math_BEMFADC_F16_State bemfAdcState = Ifx_Math_BEMFADC_F16_getState(&self->bemfAdc);

    return bemfAdcState == Ifx_Math_BEMFADC_F16_State_continuousEstimation;
}


#endif /*IFX_MHA_DRIVERGROUP_F16_H*/
