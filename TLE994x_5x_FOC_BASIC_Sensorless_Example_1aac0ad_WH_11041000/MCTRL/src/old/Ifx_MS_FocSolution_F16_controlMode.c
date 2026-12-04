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
#include "Ifx_MS_FocSolution_F16_controlMode.h"

#include "Ifx_MS_FocSolution_F16_Cfg.h"
#include "Ifx_MS_FocSolution_F16_private.h"

/* C library */
#include "stddef.h"

/* Motor control library */
#include "Ifx_MDA_CurrentWaveAnalysis_F16.h"
#include "Ifx_MDA_FluxEstimator_F16.h"
// #include "Ifx_MHA_DriverGroup_F16.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Clarke.h"
#include "Ifx_Math_Park.h"
#include "Ifx_Math_PolarToCart.h"
#include "Ifx_Math_CurrentReconstruction.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Calls the DriverGroup APIs to measure and to get the reconstructed currents and DC-Link voltage, stores the current
 * reconstruction information for the next cycle, calls the Math API to perform the Clarke transformation from UVW to
 * alpha-beta and returns the reconstructed currents and DC-Link voltage */
static inline Ifx_Math_3PhaseFract16 Ifx_MS_FocSolution_F16_measureAndReconstruct(Ifx_MS_FocSolution_F16* self);

/* Calls the FluxEstimator APIs to perform the estimation of the speed/position, stores the voltage in alpha beta format
 * for the next cycle, assigns the estimated speed to the output and returns the estimated angle */
static inline void              Ifx_MS_FocSolution_F16_fluxEstimation(Ifx_MS_FocSolution_F16* self,
    Ifx_MDA_FluxEstimator_F16_Output* fluxEstimatorOutput);

/* Checks if the Q command has changed its sign and potentially calls the private API for rotating the ref. DQ system,
 * calls the private APIs for openLoop/closedLoop depending on the current subState and executes the FocController and
 * returns its calculated output voltage command */
static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_regulationLoop(Ifx_MS_FocSolution_F16* self,
                                                                          uint32_t estimatedAngle,
                                                                          Ifx_Math_Fract16 dcLinkVoltageQ15);

/* Calls the correct private API depending on the substate and returns the output voltage in polar coordinates 
 * according to the substate */
static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_regulationLoopHandleSubstate(Ifx_MS_FocSolution_F16* self,
                                                                                        uint32_t
                                                                                        estimatedAngle,
                                                                                        Ifx_Math_Fract16
                                                                                        dcLinkVoltageQ15);

/* Implement voltage generation by calling the Modulator execute function and passing on the calculated compare values
 * and trigger times to the DriverGroup. Use the Modulator output to update the current reconstruction information
 * and to convert the output voltage to cartesian (voltageAlphaBeta) for the flux estimation in the next cycle. */
static inline void Ifx_MS_FocSolution_F16_voltageGeneration(Ifx_MS_FocSolution_F16       * self,
                                                            Ifx_Math_PolarFract16          voltageCommandPolar);

/* Rotates the DQ reference system by calling the IToFController API to add 180 degrees (Pi) to the iToF angle and by
 * resetting the current PIs with the negative of their previous value */
static inline void Ifx_MS_FocSolution_F16_rotateDQRefSystem(Ifx_MS_FocSolution_F16* self);

/* Implement open loop by calling the IToF controller with the normalized rate limited speed to generate and set the
 * angle */
static inline void Ifx_MS_FocSolution_F16_openLoop(Ifx_MS_FocSolution_F16* self);

/* Implement closed loop by setting the angle to the input parameter which shall be set to the output angle of the flux
 * estimator */
static inline void Ifx_MS_FocSolution_F16_closedLoop(Ifx_MS_FocSolution_F16* self, uint32_t fluxEstimatorAngle);

/**
 * \brief Call the private API which executes CWA and assign the outputs
 * 
 * \param [inout] self Reference to structure that contains instance data members
 * 
 * \return Output voltage vector
 */
static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_currentWaveAnalysis(Ifx_MS_FocSolution_F16* self);

/**
 * \brief Provide the inputs for CWA and execute it
 * 
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MS_FocSolution_F16_executeCurrentWaveAnalysis(Ifx_MS_FocSolution_F16* self);

/* Execute the fast loop operations with VToF */
static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_vToFLoop(Ifx_MS_FocSolution_F16* self);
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
/* API to execute the fast loop operations */
void Ifx_MS_FocSolution_F16_executeControlMode(Ifx_MS_FocSolution_F16 *self)
{
    /* Modulator output shall be 0 while in zeroVoltageWithCurrentSensing, fault, off, init */
    Ifx_Math_PolarFract16 voltageCommandPolar            = {0, 0};
    Ifx_Math_PolarFract16 compensatedVoltageCommandPolar = {0, 0};

    /* get currents and voltages */
    self->controlMode.currentsUVW       = Ifx_MS_FocSolution_F16_measureAndReconstruct(self);
    self->controlMode.currentsAlphaBeta = Ifx_Math_Clarke_F16(self->controlMode.currentsUVW);
    self->controlMode.dcLinkVoltageQ15  = Ifx_MHA_getDCLinkVoltage(self->mha);

    /** Execute BEMF fast task in all states to make sure that the underlying state machines are running and thus enable
     *  transition to/from tristateCatchOnTheFly
     */
    //TODO: BEMF
    // Ifx_MHA_DriverGroup_F16_calculateBEMFVoltageFastTask(self->driverGroup, self->p_output.estimatedSpeedQ15);
    if (self->p_status.state == Ifx_MS_FocSolution_F16_State_catchOnTheFly)
    {
        Ifx_MS_FocSolution_F16_handleStateCatchOnTheFly(self);
    }

    /* Perform the angle and speed estimation */
    Ifx_MDA_FluxEstimator_F16_Output fluxEstimatorOutput;
    Ifx_MS_FocSolution_F16_fluxEstimation(self, &fluxEstimatorOutput);

    if ((self->p_status.subState != Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis)
        && (self->p_status.subState != Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle))
    {
        self->p_output.estimatedSpeedQ15 = fluxEstimatorOutput.speedQ15;
    }

    if ((self->p_status.state == Ifx_MS_FocSolution_F16_State_run)
        || (self->p_status.state == Ifx_MS_FocSolution_F16_State_rampDown))
    {
        voltageCommandPolar = Ifx_MS_FocSolution_F16_handleStatesRunRampDown(self,
            fluxEstimatorOutput.anglePLL,
            self->controlMode.dcLinkVoltageQ15);

        /* Compensate previously introduced delay to the voltage vector */
        compensatedVoltageCommandPolar = Ifx_MS_FocSolution_F16_compensateSyncDelay(voltageCommandPolar,
            self->p_output.estimatedSpeedQ15);
    }

    /* Store voltage command to be used for the initialization of the CWA internal state during transition FOC -> CWA */
    self->p_voltageCommandPolar = compensatedVoltageCommandPolar;

    /* Generate voltage according to the command */
    Ifx_MS_FocSolution_F16_voltageGeneration(self, compensatedVoltageCommandPolar);
}


void Ifx_MS_FocSolution_F16_handleStateCatchOnTheFly(Ifx_MS_FocSolution_F16 *self)
{
    // /* set flux estimator speed previous value on command of driver group */
    // if (Ifx_MHA_DriverGroup_F16_isInitialSpeedAngleAvailable(&(self->driverGroup)))
    // {
    //     Ifx_Math_Fract16 initialSpeedQ15 = Ifx_MHA_DriverGroup_F16_getInitialSpeed(&(self->driverGroup));
    //     Ifx_MDA_FluxEstimator_F16_setPreviousSpeed(&(self->fluxEstimator), initialSpeedQ15);
    //     Ifx_MHA_DriverGroup_F16_clearInitialSpeedAngleAvailable(&(self->driverGroup));
    // }
    //TODO: catchonfly

    /* the current of the motor in tristate is zero */
    self->controlMode.currentsAlphaBeta.imag = 0;
    self->controlMode.currentsAlphaBeta.real = 0;
}


Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_handleStatesRunRampDown(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                estimatedAngle,
    Ifx_Math_Fract16        dcLinkVoltageQ15)
{
    Ifx_Math_PolarFract16 voltageCommandPolar;

    if (self->p_status.actualControlMode == Ifx_MS_FocSolution_F16_ControlMode_foc)
    {
        voltageCommandPolar = Ifx_MS_FocSolution_F16_regulationLoop(self, estimatedAngle, dcLinkVoltageQ15);
    }

    /* p_status.actualControlMode == Ifx_MS_FocSolution_F16_ControlMode_vToF */
    else
    {
        voltageCommandPolar = Ifx_MS_FocSolution_F16_vToFLoop(self);
    }

    return voltageCommandPolar;
}


static inline Ifx_Math_3PhaseFract16 Ifx_MS_FocSolution_F16_measureAndReconstruct(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_3PhaseFract16 currentsUVW;

    /* get measurements from mha*/
    currentMeasurements    currents = Ifx_MHA_getCurrentMeasurements(self->mha);

#if (IFX_MHA_CURRENT_TRIGGER_TIMES == IFX_MHA_CURRENT_TWO_TRIGGER_POINTS)

    /* Current Clark transformation (UVW to alpha-beta) */
    currentsUVW = Ifx_Math_CurrentReconstruction_F16(self->p_currentReconstructionInfo, currents.measurement);

    /* Update current reconstruction information for the next state */
    self->previousCurrentReconstructionInfo = self->p_currentReconstructionInfo;

#elif (IFX_MHA_CURRENT_TRIGGER_TIMES == IFX_MHA_CURRENT_THREE_TRIGGER_POINTS)
    //TODO: Implement the case for IFX_MHA_CURRENT_TRIGGER_TIMES ==3
    currentsUVW = currents
#endif

    return currentsUVW;
}


static inline void Ifx_MS_FocSolution_F16_fluxEstimation(
    Ifx_MS_FocSolution_F16           *self,
    Ifx_MDA_FluxEstimator_F16_Output *fluxEstimatorOutput)
{
    Ifx_MDA_FluxEstimator_F16_execute(&(self->fluxEstimator),
        self->controlMode.previousVoltageAlphaBeta,
        self->controlMode.currentsAlphaBeta);

    /* Store voltage for next cycle */
    self->controlMode.previousVoltageAlphaBeta = self->controlMode.voltageAlphaBeta;

    /* Assign estimated speed output */
    Ifx_MDA_FluxEstimator_F16_getOutput(&(self->fluxEstimator), fluxEstimatorOutput);
}


/* Execute the fast loop operations with IToF and FOC */
static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_regulationLoop(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                estimatedAngle,
    Ifx_Math_Fract16        dcLinkVoltageQ15)
{
    /* Check if the Q command changes sign */
    if (self->p_qCommandZeroCrossing == true)
    {
        /* Rotate ref. DQ system if Q command changes sign */
        Ifx_MS_FocSolution_F16_rotateDQRefSystem(self);

        /* Set the current zero cross flag to false */
        self->p_qCommandZeroCrossing = false;
    }

    Ifx_Math_PolarFract16 outputVoltagePolar = Ifx_MS_FocSolution_F16_regulationLoopHandleSubstate(self,
        estimatedAngle,
        dcLinkVoltageQ15);

    return outputVoltagePolar;
}


static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_regulationLoopHandleSubstate(
    Ifx_MS_FocSolution_F16 *self,
    uint32_t                estimatedAngle,
    Ifx_Math_Fract16        dcLinkVoltageQ15)
{
    Ifx_Math_PolarFract16 outputVoltagePolar = {0};

    if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_closedLoop)
    {
        /* Set the angle for Park transformation from FE */
        Ifx_MS_FocSolution_F16_closedLoop(self, estimatedAngle);
    }
    else if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis)
    {
        outputVoltagePolar = Ifx_MS_FocSolution_F16_currentWaveAnalysis(self);
    }
    else if (self->p_status.subState == Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle)
    {
        /* do nothing */
    }
    else
    {
        /* Execute iToF and set the angle for Park transformation from iToF */
        Ifx_MS_FocSolution_F16_openLoop(self);
    }

    if ((self->p_status.subState != Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysis)
        && (self->p_status.subState != Ifx_MS_FocSolution_F16_SubState_currentWaveAnalysisIdle))
    {
        /* Field Oriented Controller */
        Ifx_MDA_FocController_F16_execute(&(self->focController),
            self->controlMode.currentsAlphaBeta,
            self->dqCommand,
            self->controlMode.angle,
            self->p_output.estimatedSpeedQ15,
            dcLinkVoltageQ15);
        Ifx_MDA_FocController_F16_Output focControllerOutput;
        Ifx_MDA_FocController_F16_getOutput(&(self->focController), &focControllerOutput);
        outputVoltagePolar = focControllerOutput.voltageCommandPolar;
    }

    return outputVoltagePolar;
}


/* Open loop implementation */
static inline void Ifx_MS_FocSolution_F16_openLoop(Ifx_MS_FocSolution_F16 *self)
{
    /* Execute IToF block to generate the angle */
    Ifx_MDA_IToFController_F16_execute(&(self->iToF), self->rateLimitInSpeedQ15);
    Ifx_MDA_IToFController_F16_Output iToFOutput;
    Ifx_MDA_IToFController_F16_getOutput(&(self->iToF), &iToFOutput);

    /* Angle is set by IToF */
    self->controlMode.angle = iToFOutput.currentVecAngle_rad;
}


/* Closed loop implementation */
static inline void Ifx_MS_FocSolution_F16_closedLoop(Ifx_MS_FocSolution_F16 *self, uint32_t fluxEstimatorAngle)
{
    /* Get the angle from the flux estimator */
    self->controlMode.angle = fluxEstimatorAngle;
}


static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_currentWaveAnalysis(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_Math_PolarFract16                  outputVoltagePolar;
    Ifx_MDA_CurrentWaveAnalysis_F16_Output cwaOutput;

    /* Execute CWA */
    Ifx_MS_FocSolution_F16_executeCurrentWaveAnalysis(self);
    Ifx_MDA_CurrentWaveAnalysis_F16_getOutput(&(self->currentWaveAnalysis), &cwaOutput);
    outputVoltagePolar.angle         = cwaOutput.voltageAngle;
    outputVoltagePolar.amplitude     = cwaOutput.amplitudeQ15;
    self->p_output.estimatedSpeedQ15 = cwaOutput.estimatedSpeedQ15;

    return outputVoltagePolar;
}


static inline void Ifx_MS_FocSolution_F16_executeCurrentWaveAnalysis(Ifx_MS_FocSolution_F16 *self)
{
    /* Determine rotation direction */
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection =
        Ifx_MDA_CurrentWaveAnalysis_F16_rotationDirectionFromSpeed(self->rateLimitInSpeedQ15);

    /* Calculate current error */
    Ifx_Math_Fract16                                  currentAmplitude    = Ifx_Math_CartToPolar_F16(
        self->controlMode.currentsAlphaBeta).amplitude;
    Ifx_Math_Fract16                                  dqCommandImagAbsQ15 = Ifx_Math_AbsSat_F16(self->dqCommand.imag);
    Ifx_Math_Fract16                                  qCurrentErrorQ14    =
        Ifx_Math_Sub_F16(Ifx_Math_ShR_F16(dqCommandImagAbsQ15, 1U), Ifx_Math_ShR_F16(currentAmplitude, 1U));
    Ifx_MDA_CurrentWaveAnalysis_F16_execute(&(self->currentWaveAnalysis),
        self->controlMode.currentsUVW,
        rotationDirection,
        qCurrentErrorQ14);
}


/* Execute the fast loop operations with VToF */
static inline Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_vToFLoop(Ifx_MS_FocSolution_F16 *self)
{
    Ifx_MDA_VToFController_F16_Output vToFControllerOutput;
    Ifx_MDA_VToFController_F16_execute(&(self->vToF), self->rateLimitInSpeedQ15);
    Ifx_MDA_VToFController_F16_getOutput(&(self->vToF), &vToFControllerOutput);

    return vToFControllerOutput.voltageVector;
}


Ifx_Math_PolarFract16 Ifx_MS_FocSolution_F16_compensateSyncDelay(
    Ifx_Math_PolarFract16 polarVoltage,
    Ifx_Math_Fract16      speed)
{
    uint16_t              absSpeed;
    uint32_t              corrAngle;
    Ifx_Math_PolarFract16 compensatedPolarVoltage;

    /* Calculate compensation angle */
    absSpeed  = ((uint16_t)Ifx_Math_Abs_F16(speed)) << 1;
    corrAngle = (uint32_t)IFX_MS_FOCSOLUTION_F16_CFG_SYNC_DELAY_COMPENSATION_FACTOR * (uint32_t)absSpeed;

    /* Compensate delay */
    compensatedPolarVoltage = polarVoltage;

    if (speed >= 0)
    {
        compensatedPolarVoltage.angle += corrAngle;
    }
    else
    {
        compensatedPolarVoltage.angle -= corrAngle;
    }

    return compensatedPolarVoltage;
}


static inline void Ifx_MS_FocSolution_F16_voltageGeneration(
    Ifx_MS_FocSolution_F16 *self,
    Ifx_Math_PolarFract16   voltageCommandPolar)
{
    Ifx_MAS_Modulator_F16_Output modulatorOutput;

    /* Ensure the call to the modulator execute function in all states as otherwise clear fault will not be handled */
    Ifx_MAS_Modulator_F16_execute(&(self->modulator), voltageCommandPolar, self->controlMode.dcLinkVoltageQ15);
    Ifx_MAS_Modulator_F16_getOutput(&(self->modulator), &modulatorOutput);

    /* Store for the next execution cycle */
    self->p_currentReconstructionInfo = modulatorOutput.currentReconstructionInfo;

    if (self->p_status.state == Ifx_MS_FocSolution_F16_State_catchOnTheFly)
    {
        /* Store so that flux estimator can use it in the next execution cycle */
        self->controlMode.voltageAlphaBeta = Ifx_Math_Clarke_F16(self->controlMode.bemfVoltageUVW);
    }
    else
    {
        /* Store so that flux estimator can use it in the next execution cycle */
        self->controlMode.voltageAlphaBeta = Ifx_Math_PolarToCart_F16(modulatorOutput.actualVoltage);
    }

    __disable_irq(); //TODO: rethink critical section handling for mha

    /* Ensure the call in all states as otherwise clear fault may not be handled */
    Ifx_MHA_setPWM(self->mha, modulatorOutput.compareValues_tick);
    Ifx_MHA_setTriggers(self->mha, modulatorOutput.triggerTime_tick);
    __enable_irq();
}


static inline void Ifx_MS_FocSolution_F16_rotateDQRefSystem(Ifx_MS_FocSolution_F16 *self)
{
    /* Add 180deg. to the iToF angle */
    Ifx_MDA_IToFController_F16_addOneEightyDegreeInAngle(&(self->iToF));

    /* Get current controllers previous value */
    Ifx_Math_Fract16 currentDPiPrevValue = Ifx_Math_Pi_F16_getIntegPreviousValue(&(self->focController.currentDPi));
    Ifx_Math_Fract16 currentQPiPrevValue = Ifx_Math_Pi_F16_getIntegPreviousValue(&(self->focController.currentQPi));

    /* Reset current PIs with negative of previous value */
    Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->focController.currentDPi), Ifx_Math_Neg_F16(currentDPiPrevValue));
    Ifx_Math_Pi_F16_setIntegPreviousValue(&(self->focController.currentQPi), Ifx_Math_Neg_F16(currentQPiPrevValue));
}
