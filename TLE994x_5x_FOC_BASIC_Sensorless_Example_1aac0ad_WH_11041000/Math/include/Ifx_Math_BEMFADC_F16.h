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
 * \file Ifx_Math_BEMFADC_F16.h
 * \brief Contains the public API of the Motor Control Math subcomponent BEMFADC, which is used to convert
 * a three-phase BEMF voltage, sampled by the ADC, into an voltage vector for the flux estimator.
 * The vector is stator-fixed as flux estimator needs a rotating voltage space-vector on its input terminals.
 */

#ifndef IFX_MATH_BEMF_ADC_F16_H
#define IFX_MATH_BEMF_ADC_F16_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
/* C standard library */
#include "stdbool.h"
#include "stdint.h"

/* Motor control library */
#include "Ifx_Math.h"
#include "Ifx_Math_BEMFADC_F16_types.h"

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 * \brief This API initializes the BEMF ADC.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] param Reference to structure that contains the parameters of the instance
 */
void Ifx_Math_BEMFADC_F16_init(Ifx_Math_BEMFADC_F16 *const self, Ifx_Math_BEMFADC_F16_Param *const param);

/**
 * \brief This API executes the BEMF ADC state machine.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] phase BEMF voltage measurements, scaled by the base voltage, represented in Q15
 * \param [in] speedQ15 Motor speed normalized represented in Q15
 */
void Ifx_Math_BEMFADC_F16_execute(
    Ifx_Math_BEMFADC_F16  *self,
    Ifx_Math_3PhaseFract16 phase,
    Ifx_Math_Fract16       speedQ15);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

/**
 *  \brief This API enables or disables the module based on the input parameter enable.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] enable Parameter of boolean type to enable or disable the module
 */
static inline void Ifx_Math_BEMFADC_F16_enable(Ifx_Math_BEMFADC_F16 *const self, bool enable)
{
    self->enable = enable;
}


/**
 *  \brief Get the output variables of the component.
 *
 *  \param [in] self Reference to structure that contains instance data members
 *  \param [out] output Structure containing the output of the component
 */
static inline void Ifx_Math_BEMFADC_F16_getOutput(
    Ifx_Math_BEMFADC_F16        *const self,
    Ifx_Math_BEMFADC_F16_Output       *output)
{
    *output = self->output;
}


/**
 *  \brief Get the state machine state of the component.
 *
 *  \param [in] self Reference to structure that contains instance data members
 *
 *  \return BEMFADC state
 */
static inline Ifx_Math_BEMFADC_F16_State Ifx_Math_BEMFADC_F16_getState(Ifx_Math_BEMFADC_F16 *const self)
{
    return self->state;
}


/**
 *  \brief Get the initial speed.
 *
 *  \param [in] self Reference to structure that contains instance data members
 *
 *  \return Initial estimated speed in Q15 format
 */
static inline Ifx_Math_Fract16 Ifx_Math_BEMFADC_F16_getInitialSpeed(Ifx_Math_BEMFADC_F16 *const self)
{
    return self->initialSpeedQ15;
}


#endif /*IFX_MATH_BEMF_ADC_F16_H*/
