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
 * \file Ifx_Math_ExponentialSmoothing_F16.h
 * \brief Provides APIs to implement an exponential smoothing filter.
 */

#ifndef IFX_MATH_EXPONENTIALSMOOTHING_F16_H
#define IFX_MATH_EXPONENTIALSMOOTHING_F16_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Math.h"
#include "Ifx_Math_Sub.h"

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_ExponentialSmoothing_F16
{
    /**
     * Smoothing factor
     *
     * Alpha must be between 0 and 1. A value of 1 means no smoothing, a value of 0 means no change in the
     * estimate.
     * The formula for smoothing is:
     *   s_t = alpha*x_t + (1-alpha)*s_t-1
     * where s_t is the smoothed estimate at time t, x_t is the current value at time t and s_t-1 is the
     * previous smoothed estimate.
     */
    Ifx_Math_Fract16 alpha;

    /**
     * 1 - alpha
     * This is used to avoid the additional subtraction during runtime
     */
    Ifx_Math_Fract16 p_oneMinusAlpha;

    /**
     * The internal state variable of the exponential smoothing filter, equivalent to the output of the filter at
     * previous function call cycle
     */
    Ifx_Math_Fract16 p_previousValue;
} Ifx_Math_ExponentialSmoothing_F16;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 *  \brief Initializes the exponential smoothing filter parameter and internal state.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *  \param [in] alpha Smoothing factor
 */
void Ifx_Math_ExponentialSmoothing_F16_init(Ifx_Math_ExponentialSmoothing_F16 *self, Ifx_Math_Fract16 alpha);

/**
 * \brief Execute the exponential smoothing filter.
 * This function calculates the output of the exponential smoothing filter based on the input value.
 *
 * Exponential smoothing is done using this formula:
 *   s_t = alpha*x_t + (1-alpha)*s_t-1
 *
 * where s_t is the smoothed estimate at time t, x_t is the current value at time t and s_t-1 is the
 * previous smoothed estimate.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] input The input value to the filter
 *
 */
Ifx_Math_Fract16 Ifx_Math_ExponentialSmoothing_F16_execute(
    Ifx_Math_ExponentialSmoothing_F16 *self,
    Ifx_Math_Fract16                   input);

/**
 * \brief Set the smoothing factor of the exponential smoothing filter.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] alpha Smoothing factor
 */
static inline void Ifx_Math_ExponentialSmoothing_F16_setAlpha(
    Ifx_Math_ExponentialSmoothing_F16 *self,
    Ifx_Math_Fract16                   alpha)
{
    self->alpha           = alpha;
    self->p_oneMinusAlpha = Ifx_Math_Sub_F16(IFX_MATH_FRACT16_MAX, alpha);
}


/**
 * \brief Get the smoothing factor of the exponential smoothing filter.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Smoothing factor alpha
 */
static inline Ifx_Math_Fract16 Ifx_Math_ExponentialSmoothing_F16_getAlpha(Ifx_Math_ExponentialSmoothing_F16 *self)
{
    return self->alpha;
}


/**
 * \brief Set the previous value of the exponential smoothing filter.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \param [in] previousValue Value to which the internal state variable shall be set to
 */
static inline void Ifx_Math_ExponentialSmoothing_F16_setPreviousValue(
    Ifx_Math_ExponentialSmoothing_F16 *self,
    Ifx_Math_Fract16                   previousValue)
{
    self->p_previousValue = previousValue;
}


/**
 * \brief Get the previous value of the exponential smoothing filter.
 *
 * \param [inout] self Reference to structure that contains instance data members
 * \return Latest output of the exponential smoothing filter
 */
static inline Ifx_Math_Fract16 Ifx_Math_ExponentialSmoothing_F16_getPreviousValue(
    Ifx_Math_ExponentialSmoothing_F16 *self)
{
    return self->p_previousValue;
}


#endif /*IFX_MATH_EXPONENTIALSMOOTHING_F16_H*/
