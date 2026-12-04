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
 * \file Ifx_MDA_CurrentWaveAnalysis_F16_private.h
 * \brief This header file contains private declarations for the Current Wave Analysis (CWA) component.
 */

#ifndef IFX_MDA_CURRENTWAVEANALYSIS_F16_PRIVATE_H
#define IFX_MDA_CURRENTWAVEANALYSIS_F16_PRIVATE_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MDA_CurrentWaveAnalysis_F16_types.h"

/******************************************************************************/
/*-----------------------Private Unit Specification---------------------------*/
/******************************************************************************/

/**
 * \brief Initializes the current amplitude PI controller
 *
 * \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MDA_CurrentWaveAnalysis_F16_p_initCurrentAmplitudePi(Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Executes the state machine
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] analysisValue Analysis value, normalized in Q15 format
 * \return Next state
 */
static inline Ifx_MDA_CurrentWaveAnalysis_F16_State Ifx_MDA_CurrentWaveAnalysis_F16_p_stateMachine(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue);

/**
 * \brief Updates the vector index according to the given rotation direction
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] rotationDirection Rotation direction which determines whether the vector index is in- or decremented
 */
static inline void Ifx_MDA_CurrentWaveAnalysis_F16_p_updateVectorIndex(
    Ifx_MDA_CurrentWaveAnalysis_F16                  *self,
    Ifx_MDA_CurrentWaveAnalysis_F16_RotationDirection rotationDirection);

/**
 * \brief Gets the angle in rad from a given vector index
 *
 * \param [in] vectorIndex Vector index in range [0...5]
 * \return Angle in between 0 and 2*pi, normalized to 0 to 2^32 format
 */
static inline uint32_t Ifx_MDA_CurrentWaveAnalysis_F16_p_angleFromVectorIndex(uint8_t vectorIndex);

/**
 * \brief Calculates the new analysis value
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] currentsUVW Phase currents, normalized in Q15 format
 * \return Analysis value, normalized in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_p_calculateAnalysisValue(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_3PhaseFract16           currentsUVW);

/**
 * \brief Calculates the estimated speed
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Estimated speed, normalized in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_MDA_CurrentWaveAnalysis_F16_p_calculateEstimatedSpeed(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self);

/**
 * \brief Executes the state logic for the first crossing event
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] analysisValue Analysis value, normalized in Q15 format
 * \return Next state
 */
static inline Ifx_MDA_CurrentWaveAnalysis_F16_State Ifx_MDA_CurrentWaveAnalysis_F16_p_stateFirstCrossingEvent(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue);

/**
 * \brief Executes the state logic for the second crossing event
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] analysisValue Analysis value, normalized in Q15 format
 * \return Next state
 */
static inline Ifx_MDA_CurrentWaveAnalysis_F16_State Ifx_MDA_CurrentWaveAnalysis_F16_p_stateSecondCrossingEvent(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue);

/**
 * \brief Debounces the synchronization status
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] inSync Boolean flag whether CWA is currently in sync with the currents
 * \return Debounced sync status
 */
static inline Ifx_MDA_CurrentWaveAnalysis_F16_SyncStatus Ifx_MDA_CurrentWaveAnalysis_F16_p_debounceSyncStatus(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    bool                             inSync);

/**
 * \brief Updates the outputs on transition
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] inSync Boolean flag whether CWA is currently in sync with the currents
 */
static inline void Ifx_MDA_CurrentWaveAnalysis_F16_p_updateOutput(Ifx_MDA_CurrentWaveAnalysis_F16 *self, bool inSync);

/**
 * \brief Checks for drift event
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] analysisValue Analysis value, normalized in Q15 format
 * \return Boolean flag whether a drift event was detected
 */
static inline bool Ifx_MDA_CurrentWaveAnalysis_F16_p_checkDriftEvent(
    Ifx_MDA_CurrentWaveAnalysis_F16 *self,
    Ifx_Math_Fract16                 analysisValue);

/**
 * \brief Calculates the sector from a given angle
 *
 * \param [in] angle Angle in between 0 and 2*pi, normalized to 0 to 2^32 format
 * \return Sector in range [0...5]
 */
static inline uint8_t Ifx_MDA_CurrentWaveAnalysis_F16_p_sectorFromAngle(uint32_t angle);

#endif /*IFX_MDA_CURRENTWAVEANALYSIS_F16_PRIVATE_H*/
