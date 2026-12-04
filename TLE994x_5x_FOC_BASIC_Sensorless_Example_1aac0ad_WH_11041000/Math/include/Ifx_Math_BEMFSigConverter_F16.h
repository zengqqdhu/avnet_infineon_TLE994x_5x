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
 * \file Ifx_Math_BEMFSigConverter_F16.h
 * \brief Contains the public API of the Motor Control Math subcomponent BEMF Signal Converter, which is used to convert
 * a BEMF-based sector input signal and an input speed into a voltage amplitude and angle.
 */

#ifndef IFX_MATH_BEMF_SIGCONVERTER_F16_H
#define IFX_MATH_BEMF_SIGCONVERTER_F16_H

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
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/

/**
 * Global variable which holds default parameter values
 */
extern Ifx_Math_BEMFSigConverter_F16_Param Ifx_Math_BEMFSigConverter_F16_g_defaultParam;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 *  \brief Initialize the component
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [inout] param Pointer to parameter structure containing configuration of the component
 */
void Ifx_Math_BEMFSigConverter_F16_init(
    Ifx_Math_BEMFSigConverter_F16       *self,
    Ifx_Math_BEMFSigConverter_F16_Param *param);

/**
 *  \brief Set the discrete sampling time in microseconds and recalculate the normalized sampling time
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] bemfSamplingTime_us Sampling time, in microseconds [1us, 30000us]
 */
void Ifx_Math_BEMFSigConverter_F16_setSamplingTime(Ifx_Math_BEMFSigConverter_F16 *self, int16_t bemfSamplingTime_us);

/**
 *  \brief Calculate the voltage polar amplitude of the BEMF signal
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] speedQ15 Speed, normalized
 */
void Ifx_Math_BEMFSigConverter_F16_calculateBEMFVoltageAmplitude(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               speedQ15);

/**
 * \brief Calculate the angle of the BEMF voltage depending on the rotor flux sector
 *
 * - Executes the state machine of this component (see user manual) to calculate the BEMF voltage angle based on the
 *   rotor flux sector
 * - Expects sector number 0 to represent the BEMF voltage result of 010(UVW)
 * - Calls the correct state sub-function depending on the state of the component
 * - Uses the private applyEnable function to apply the enable of the component if requested (only outside of the init
 *   state)
 *
 * Inputs and outputs of this API with [valid ranges]:
 *  [inout] self.state State of the component
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] sectorNumberRotorFlux Actual sector number of the rotor flux angle
 * \param [in] isSignalValid Flag whether the sector number signal is currently valid
 */
void Ifx_Math_BEMFSigConverter_F16_calculateBEMFVoltageAngle(
    Ifx_Math_BEMFSigConverter_F16 *self,
    uint8_t                        sectorNumberRotorFlux,
    bool                           isSignalValid);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

/**
 *  \brief This API enables or disables the module based on the input parameter enable.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] enable Parameter of boolean type to enable or disable the module
 */
static inline void Ifx_Math_BEMFSigConverter_F16_enable(Ifx_Math_BEMFSigConverter_F16 *self, bool enable)
{
    self->enable = enable;
}


/**
 *  \brief Get the output variables of the component
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [out] output Structure containing the output of the component
 */
static inline void Ifx_Math_BEMFSigConverter_F16_getOutput(
    Ifx_Math_BEMFSigConverter_F16        *self,
    Ifx_Math_BEMFSigConverter_F16_Output *output)
{
    *output = self->output;
}


/**
 *  \brief Get the state machine state of the component
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return BEMFSigConverter state
 */
static inline Ifx_Math_BEMFSigConverter_F16_State Ifx_Math_BEMFSigConverter_F16_getState(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    return self->state;
}


/**
 *  \brief Get the initial speed which is calculated in EstimateInitialSpeedAngle state of the BEMFSigConverter.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Initial estimated speed in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_getInitialSpeed(Ifx_Math_BEMFSigConverter_F16 *self)
{
    return self->initialSpeedQ15;
}


/**
 * \brief Set the speed (rotation) direction of the BEMF signal converter.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] speedIsPositive Flag representing the speed (rotation) direction
 */
static inline void Ifx_Math_BEMFSigConverter_F16_setSpeedIsPositive(
    Ifx_Math_BEMFSigConverter_F16 *self,
    bool                           speedIsPositive)
{
    self->speedIsPositive = speedIsPositive;
}


/**
 *  \brief Get the discrete sampling time period in microseconds.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Sampling time, in microseconds
 */
static inline uint16_t Ifx_Math_BEMFSigConverter_F16_getSamplingTime(Ifx_Math_BEMFSigConverter_F16 *self)
{
    return (uint16_t)self->param->bemfSamplingTime_us;
}


/**
 *  \brief Set the permanent magnet flux
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] permanentMagnetFluxQ15 Permanent magnet flux, greater or equal to 0, normalized by the base flux
 */
static inline void Ifx_Math_BEMFSigConverter_F16_setPermanentMagnetFlux(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               permanentMagnetFluxQ15)
{
    self->param->permanentMagnetFluxQ15 = permanentMagnetFluxQ15;
}


/**
 *  \brief Get the permanent magnet flux
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Permanent magnet flux, normalized by the base flux, in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_getPermanentMagnetFlux(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    return self->param->permanentMagnetFluxQ15;
}


/**
 *  \brief Set the standstill threshold speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] standstillThresholdSpeedQ15 Standstill threshold speed, greater or equal to 0, normalized by the base
 * speed
 */
static inline void Ifx_Math_BEMFSigConverter_F16_setStandstillThresholdSpeed(
    Ifx_Math_BEMFSigConverter_F16 *self,
    Ifx_Math_Fract16               standstillThresholdSpeedQ15)
{
    self->param->standstillThresholdSpeedQ15 = standstillThresholdSpeedQ15;
}


/**
 *  \brief Get the standstill threshold speed
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Standstill threshold speed, normalized by the base speed, in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFSigConverter_F16_getStandstillThresholdSpeed(
    Ifx_Math_BEMFSigConverter_F16 *self)
{
    return self->param->standstillThresholdSpeedQ15;
}


#endif /*IFX_MATH_BEMF_SIGCONVERTER_F16_H*/
