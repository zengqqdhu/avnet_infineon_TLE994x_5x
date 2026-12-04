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
 * \file Ifx_Math_BEMFSigConverter_F16_private.h
 * \brief Contains the private declarations of the BEMF Signal Converter.
 */

#ifndef IFX_MATH_BEMF_SIGCONVERTER_F16_PRIVATE_H
#define IFX_MATH_BEMF_SIGCONVERTER_F16_PRIVATE_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math_BEMFSigConverter_F16_types.h"

/* C standard library */
#include "stdbool.h"
#include "stdint.h"

/* Motor control library */
#include "Ifx_Math.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/**
 * Number of sectors in one rotation (360 degrees resp. 2pi)
 */
#define IFX_MATH_BEMFSIGCONV_F16_NUM_SECTORS_IN_ONE_ROTATION (6)

/**
 * Minimum value of the execution counter during one rotation to be used for calculating the initial speed. This
 * prevents division by zero and limits the maximum calculated initial speed.
 */
#define IFX_MATH_BEMFSIGCONV_F16_EXECUTION_COUNTER_MIN       (IFX_MATH_BEMFSIGCONV_F16_NUM_SECTORS_IN_ONE_ROTATION)

/******************************************************************************/
/*-----------------------Private Unit Specification---------------------------*/
/******************************************************************************/

/**
 * \brief Calculates the normalized BEMF sampling time
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_calcBemfSamplingTimeQ15(Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Applies the component enable input.
 *
 * Resets the component state and the sector counter to OFF if the enable input is false.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_applyEnable(Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Function called in the state 'init'
 *
 * Triggers state transition to 'off'.
 *
 * \return Next state
 */
static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateInit(void);

/**
 * \brief Function called in the state 'off'
 *
 * Triggers state transition to 'waitUntilOneRotation' in case the component is enabled.
 * Sets output BEMF voltage angle to 0.
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Next state
 */
static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateOff(
    Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Executes actions at the entry of state 'wait until one rotation'
 *
 * - Internal counters are reset
 * - Initial speed is reset
 * - Initial rotor angle is reset
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotationEntry(
    Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Function called in the state 'wait until one rotation'
 *
 * Counts the sector changes by calling the respective API.
 * Updates the execution counters for speed estimation by calling the respective API once the sector change counter is
 * above the threshold for sector 1 of the first full rotation.
 * Triggers state transition to initializeAngleEstimation once the sector change counter is above sector 6 of the first
 * full rotation.
 * Sets output BEMF voltage angle to 0.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 * \param [in] isSignalValid Flag whether the sector number signal is valid
 *
 * \return Next state
 */
static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateWaitUntilOneRotation(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid);

/**
 * \brief Increments execution counter for measuring the time of one rotation
 *
 * The execution counter for determining one rotation is incremented if the sector change counter is
 * larger or equal IFX_BEMFSIGCONV_SCC_WUOR_SECTOR1.
 * Overflows of the execution counter are suppressed; the maximum possible value is INT16_MAX.
 *
 * \param [inout] self
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_incrementExecutionCounter(Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Counts sector changes
 *
 * Counts the sector changes in case the signal is valid and reset the sector change counter and the execution counter
 * during one rotation otherwise.
 * Stores the previous sector number for the next iteration.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 * \param [in] isSignalValid Flag whether the sector number signal is valid
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_countSectorChanges(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid);

/**
 * \brief Checks if sector changed
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 *
 * \return True, when sector changed, otherwise false
 */
static inline bool Ifx_Math_BEMFSigConverter_F16_p_isSectorChanged(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber);

/**
 * \brief Handles detected change of the sector number
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_handleSectorChange(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber);

/**
 * \brief Function called in the state 'initialize angle estimation'
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 * \param [in] isSignalValid Flag whether the sector number signal is valid
 *
 * \return Next state
 */
static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateInitializeAngleEstimation(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid);

/**
 * \brief Function to estimate the BEMF voltage angle by using the normalized speed
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speedQ15
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_estimateBemfVoltageAngle(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15,
    uint8_t                        sectorNumber);

/**
 * \brief Calculates the initial speed, based on execution counter value
 *
 * Calculates the initial speed based on the measured execution cycles per rotation and the BEMF sampling time.
 * The calculation uses a minimum if the measured execution cycles are lower than the defined threshold.
 * The result is negated in case the speed is negative.
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Initial speed, normalized
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_p_estimateInitialSpeed(
    Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Calculates the effective execution counter
 *
 * Provides a minimal value of the execution counter of IFX_MATH_BEMFSIGCONV_F16_EXECUTION_COUNTER_MIN.
 *
 * \param [inout] executionCounter The execution counter which was determined during one rotation
 *
 * \return Effective execution counter
 */
static inline Ifx_Math_Fract32 Ifx_Math_BEMFSigConverter_F16_p_calcEffectiveExecutionCounter(
    int16_t executionCounter);

/**
 * \brief Calculates the initial speed
 *
 * \param [inout] effectiveExecutionCounter Effective execution counter
 * \param [inout] bemfSamplingTimeQ15 BEMF sampling time in Q15 format
 *
 * \return Initial speed in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_p_calcInitialSpeed(
    Ifx_Math_Fract32 effectiveExecutionCounter,
    Ifx_Math_Fract16 bemfSamplingTimeQ15);

/**
 * \brief Calculates the BEMF voltage angle based on the sector
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return Calculated BEMF voltage angle in between 0 and 2*pi, normalized to 0 to 2^32 format
 */
static inline uint32_t Ifx_Math_BEMFSigConverter_F16_p_calcBemfVoltageAngleFromSector(
    Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Returns 30 degree angle compensation value, dependent on rotation direction
 *
 * A compensation by 30 degrees is required to calculate the middle point of the 60 degrees which one sector consists
 * of. The rotation direction is necessary to determine in which direction the 30 degrees need to be compensated.
 *
 * \param [in] speedIsPositive Flag to indicate the rotation direction
 *
 * \return Angle compensation offset of +-30 DEG, dependent on rotation direction, normalized to 0 to 2^32 format
 */
static inline uint32_t Ifx_Math_BEMFSigConverter_F16_p_calcAngleRotationDirOffset(bool speedIsPositive);

/**
 * \brief Function called in the state 'continuous estimation'
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumber Actual sector number of the rotor flux angle
 * \param [in] isSignalValid Reference to structure that contains instance data members
 *
 * \return Next state
 */
static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_p_stateContinuousEstimation(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumber,
    bool                           isSignalValid);

/**
 * \brief Accumulates deltaAngle over time to extrapolate voltage angle between two sector borders
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] angleIncrementQ32 Angle increment after one execution cycle, normalized to 0 to 2^32 format
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_accumulateAngleIncrement(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract32               angleIncrementQ32);

/**
 * \brief Prepares the BEMF voltage angle as output
 *
 * Calculates the sum of the angle accumulator and the Angle increment after one execution cycle and store in the
 * output data structure for the BEMF voltage angle.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [inout] angleIncrementQ32 Angle increment after one execution cycle, normalized to 0 to 2^32 format
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_prepareBemfVoltageAngleOutput(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract32               angleIncrementQ32);

/**
 * \brief Calculates the speed dependent angle increment after one execution cycle
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speedQ15 Normalized speed value that has to be used for angle increment calculation.
 *
 * \return Angle increment after one execution cycle, normalized to 0 to 2^32 format
 */
static inline Ifx_Math_Fract32 Ifx_Math_BEMFSigConverter_F16_p_calcAngleIncrement(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15);

/**
 * \brief Presets the accumulator value for continuous estimation on sector change
 *
 * On sector change the extrapolation accumulator is preset to the sector border angle value.
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_Math_BEMFSigConverter_F16_p_onSectorChangePresetAccumulator(
    Ifx_Math_BEMFSigConverter_F16 *self);

/**
 * \brief Implements the state machine of the BEMF voltage amplitude calculation
 *
 * - The state machine determines and returns the absolute speed value which shall be used for the amplitude
 *   calculation, and the signed speed value which shall be used for the angle estimation.
 * - The speed input parameter can only be used in the continuous estimation state, because only during that state a
 *   valid speed signal can be expected to be passed to this component. In all other states, the initialSpeed must be
 *   used instead.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speedQ15 speed, normalized
 * \return Absolute speed value:
 *           -> speedQ15 in case of state "continuous estimation".
 *           -> initialSpeedQ15 in all other states
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_p_amplitudeStateMachine(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15);

#endif /*IFX_MATH_BEMF_SIGCONVERTER_F16_PRIVATE_H*/
