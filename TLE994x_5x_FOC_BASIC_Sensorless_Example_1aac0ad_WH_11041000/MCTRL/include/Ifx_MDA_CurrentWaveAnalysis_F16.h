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
 * \file Ifx_MDA_CurrentWaveAnalysis_F16.h
 * \brief The Current Wave Analysis (CWA) component.
 *
 * The CWA algorithm is suitable for position-sensorless start-up and low speed operating control of Permanent Magnet
 * Synchronous Machines (PMSM). Similar to block commutation, the stator voltage vector is rotating stepwise. The
 * decision when to increment the voltage vector is done by analyzing the stator current. The algorithm estimates the
 * rotor position indirectly. Compared to VtoF or IToF CWA adapts to the load conditions and runs more efficiently with
 * respect to the power consumption.
 */

#ifndef IFX_MDA_CURRENTWAVEANALYSIS_F16_H
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MDA_CurrentWaveAnalysis_F16_types.h"

#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_MCLTypes.h"

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/

/**
 * Global variable which holds default parameter values
 */
extern Ifx_MDA_CurrentWaveAnalysis_F16_Param Ifx_MDA_CurrentWaveAnalysis_F16_g_defaultParam;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 *  \brief Initializes the Current Wave Analysis component
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [inout] param Pointer to parameter structure containing the configuration of the component
 */
void Ifx_MDA_CurrentWaveAnalysis_F16_init(
    Ifx_MDA_CurrentWaveAnalysis_F16       *self,
    Ifx_MDA_CurrentWaveAnalysis_F16_Param *param);

/**
 *  \brief Executes the Current Wave Analysis component
 *
 *  - Calculate the analysis value and provide it to the state machine of the component.
 *  - Execute the current amplitude PI controller
 *
 *  Please refer to the output struct of this component for the outputs of this component.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] currentsUVW Phase currents, normalized
 *  \param [in] rotationDirection Requested rotation direction
 *  \param [in] currentAmplitudeErrorQ14 Error between the requested and actual current amplitude, normalized
 */
void Ifx_MDA_CurrentWaveAnalysis_F16_execute(
    Ifx_MDA_CurrentWaveAnalysis_F16                  *self,
    Ifx_Math_3PhaseFract16                            currentsUVW,
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection,
    Ifx_Math_Fract16                                  currentAmplitudeErrorQ14);

/**
 * \brief Sets the vector index based on the given angle and rotation direction
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] angle Angle in between 0 and 2*pi, normalized to 0 to 2^32 format
 * \param [in] rotationDirection Rotation direction which determines whether to use right or left sector border for
 *                               setting the vector index
 */
void Ifx_MDA_CurrentWaveAnalysis_F16_setVectorIndex(
    Ifx_MDA_CurrentWaveAnalysis_F16                  *self,
    uint32_t                                          angle,
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection);

/**
 * \brief Sets the estimated speed of the exponential smoothing and CWA output
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speedQ15 speed to be set, normalized
 */
static inline void Ifx_MDA_CurrentWaveAnalysis_F16_setEstimatedSpeed(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 speedQ15);

/**
 * \brief Determines the rotation direction based on the input speed
 *
 * A speed of 0 produces a counter-clockwise rotation direction.
 *
 * \param [in] speedQ15 Input speed, normalized
 * \return Rotation direction
 */
static inline Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection
Ifx_MDA_CurrentWaveAnalysis_F16_rotationDirectionFromSpeed(Ifx_Math_Fract16 speedQ15);

/**
 *  \brief Gets the output struct of the component
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [out] output Structure containing the module output
 */
static inline void Ifx_MDA_CurrentWaveAnalysis_F16_getOutput(
    Ifx_MDA_CurrentWaveAnalysis_F16        *self,
    Ifx_MDA_CurrentWaveAnalysis_F16_Output *output);

/**
 *  \brief Returns the component ID
 *
 *  \param [out] componentID Variable to store the address of the component ID
 */
void Ifx_MDA_CurrentWaveAnalysis_F16_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Returns the component version
 *
 *  \param [out] componentVersion Variable to store the address of the component version
 */
void Ifx_MDA_CurrentWaveAnalysis_F16_getVersion(const Ifx_ComponentVersion **componentVersion);

/**
 *  \brief Returns the crossing event debounce threshold in cycles
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Crossing event debounce threshold in cycles
 */
static inline uint32_t Ifx_MDA_CurrentWaveAnalysis_F16_getCrossingEventDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the crossing event debounce threshold in cycles
 *
 * The debouncing sub-components are re-initalized and the new thresholds are applied after the next update of the
 * output, so after the next crossing/drift/timeout event.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] crossingEventDebounceThreshold_cycles Crossing event debounce threshold
 */
static inline Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCrossingEventDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    uint32_t                         crossingEventDebounceThreshold_cycles);

/**
 *  \brief Returns the sync status debounce threshold in cycles
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Sync status debounce threshold in cycles
 */
static inline uint32_t Ifx_MDA_CurrentWaveAnalysis_F16_getSyncStatusDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the sync status debounce threshold in cycles
 *
 * The debouncing sub-components are re-initalized and the new thresholds are applied immediately.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] syncStatusDebounceThreshold_cycles Sync status debounce threshold
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setSyncStatusDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    uint32_t                         syncStatusDebounceThreshold_cycles);

/**
 *  \brief Returns the minimum speed for which the CWA is be able to generate valid outputs
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Minimum speed normalized by BASE_MECH_SPEED
 */
static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getMinimumSpeed(Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 *  \brief Returns the number of execution cycles after which a timeout is detected
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Timeout cycles
 */
static inline int16_t Ifx_MDA_CurrentWaveAnalysis_F16_getTimeoutCycles(Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the output lower limit of the current amplitude PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] lowerLimitQ15 Lower limit of the quadrature current PI controller, normalized
 *
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiLowerLimit(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 lowerLimitQ15);

/**
 * \brief Sets the output upper limit of the current amplitude PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] upperLimitQ15 Upper limit of the quadrature current PI controller, normalized
 *
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiUpperLimit(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 upperLimitQ15);

/**
 *  \brief Sets the proportional gain of the current amplitude PI controller
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] propGain Proportional gain
 *
 *  \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiPropGain(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16Q                propGain);

/**
 *  \brief Gets the proportional gain of the current amplitude PI controller
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Current amplitude PI proportional gain, normalized
 */
Ifx_Math_Fract16Q Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiPropGain(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the product of integral gain and sample time of the current amplitude PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] integGainSamplingTime Product of integral gain and sample time, normalized
 *
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiIntegGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16Q                integGainSamplingTime);

/**
 * \brief Gets the current Amplitude PI product of integral gain and sampling time
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Current amplitude PI product of integral gain and sampling time, normalized
 */
Ifx_Math_Fract16Q Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiIntegGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the antiwindup gain multiplied by the sampling time of the current amplitude PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] antiWindupGainSamplingTime Antiwindup gain multiplied by sampling time, normalized
 *
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiAntiWindupGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16Q                antiWindupGainSamplingTime);

/**
 * \brief Gets the antiwindup gain multiplied by sampling time value of the current amplitude PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Antiwindup gain multiplied by the sampling time, normalized
 */
Ifx_Math_Fract16Q Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiAntiWindupGainSamplingTime(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the previous value of the integrator of the current amplitude PI
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] integPreviousValueQ15 Value to set the integrator to, normalized
 *
 * \return Result code for setting the new parameter value
 */
Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCurrentAmplitudePiIntegPreviousValue(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 integPreviousValueQ15);

/**
 * \brief Gets the previous value of the integrator of the current amplitude PI
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Previous value of the integrator of the current amplitude PI, normalized
 */
static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiIntegPreviousValue(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the minimum current change to detect a crossing event
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] minimumCurrentChangeQ15 Minimum current change to detect a crossing event
 *
 * \return Result code for setting the new parameter value
 */
static inline Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setMinimumCurrentChange(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 minimumCurrentChangeQ15);

/**
 * \brief Gets the minimum current change to detect a crossing event
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Minimum current change to detect a crossing event, normalized by BASE_CURRENT
 */
static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getMinimumCurrentChange(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Sets the speed smoothing factor and re-initializes the exponential smoothing sub-component
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speedSmoothingFactorQ15 Speed smoothing factor
 *
 * \return Result code for setting the new parameter value
 */
static inline Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setSpeedSmoothingFactor(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 speedSmoothingFactorQ15);

/**
 * \brief Gets the speed smoothing factor
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Speed smoothing factor, normalized by BASE_CURRENT
 */
static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getSpeedSmoothingFactor(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/
static inline void Ifx_MDA_CurrentWaveAnalysis_F16_setEstimatedSpeed(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 speedQ15)
{
    Ifx_Math_ExponentialSmoothing_F16_setPreviousValue(&(self->p_speedSmoothingFilter), speedQ15);
    self->p_output.estimatedSpeedQ15 = speedQ15;
}


static inline Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection
Ifx_MDA_CurrentWaveAnalysis_F16_rotationDirectionFromSpeed(Ifx_Math_Fract16 speedQ15)
{
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection =
        Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_clockwise;

    if (speedQ15 >= 0)
    {
        rotationDirection = Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection_counterClockwise;
    }

    return rotationDirection;
}


static inline void Ifx_MDA_CurrentWaveAnalysis_F16_getOutput(
    Ifx_MDA_CurrentWaveAnalysis_F16        *self,
    Ifx_MDA_CurrentWaveAnalysis_F16_Output *output)
{
    *output = self->p_output;
}


static inline uint32_t Ifx_MDA_CurrentWaveAnalysis_F16_getCrossingEventDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->crossingEventDebounceThreshold_cycles;
}


static inline Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setCrossingEventDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    uint32_t                         crossingEventDebounceThreshold_cycles)
{
    self->param->crossingEventDebounceThreshold_cycles = crossingEventDebounceThreshold_cycles;

    return Ifx_Result_NoError;
}


static inline uint32_t Ifx_MDA_CurrentWaveAnalysis_F16_getSyncStatusDebounceThreshold(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->syncStatusDebounceThreshold_cycles;
}


static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getCurrentAmplitudePiIntegPreviousValue(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return Ifx_Math_Pi_F16_getIntegPreviousValue(&(self->p_currentAmplitudePi));
}


static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getMinimumSpeed(Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->minimumSpeedQ15;
}


static inline int16_t Ifx_MDA_CurrentWaveAnalysis_F16_getTimeoutCycles(Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->timeout_cycles;
}


static inline Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setMinimumCurrentChange(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 minimumCurrentChangeQ15)
{
    self->param->minimumCurrentChangeQ15 = minimumCurrentChangeQ15;

    return Ifx_Result_NoError;
}


static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getMinimumCurrentChange(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->minimumCurrentChangeQ15;
}


static inline Ifx_Result Ifx_MDA_CurrentWaveAnalysis_F16_setSpeedSmoothingFactor(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 speedSmoothingFactorQ15)
{
    self->param->speedSmoothingFactorQ15 = speedSmoothingFactorQ15;
    Ifx_Math_ExponentialSmoothing_F16_init(&(self->p_speedSmoothingFilter), self->param->speedSmoothingFactorQ15);

    return Ifx_Result_NoError;
}


static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_getSpeedSmoothingFactor(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self)
{
    return self->param->speedSmoothingFactorQ15;
}


#endif /*IFX_MDA_CURRENTWAVEANALYSIS_F16_H*/
