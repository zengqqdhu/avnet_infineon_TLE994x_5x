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
 * \file Ifx_Math_Debouncing.h
 * \brief Provides the implementation of a two state debouncing logic, by using the increment / decrement approach.
 */

#ifndef IFX_MATH_DEBOUNCING_H
#define IFX_MATH_DEBOUNCING_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_Math_Debouncing
{
    /**
     * 32-bit counter
     */
    uint32_t count;

    /**
     * Maximum value of the debouncing counter
     */
    uint32_t maxCount;

    /**
     * Output of the debouncing component
     */
    bool output;
} Ifx_Math_Debouncing;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/

/**
 * \brief Initializes the Debouncing component
 *
 * \param [out] self Reference to structure that contains instance data members
 *
 * \param [in] maxCount Maximum value of the debouncing counter
 *
 * \param [in] init Parameter of boolean type for initializing the debouncing instance
 * true: set the counter to the assigned max value and enable the output
 * false: reset the counter and disable the output
 */
void Ifx_Math_Debouncing_init(Ifx_Math_Debouncing *self, uint32_t maxCount, bool init);

/**
 * \brief Executes the Debouncing component with the increment / decrement approach.
 * When the input is true, the internal counter is incremented and when the input is false the counter is
 * decremented. When the counter reaches the configured maximum value, the output is set to true and when the counter
 * reaches the zero value, then the output is set to false.
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \param [in] input Parameter of boolean type which is the input of the Debouncing component. When the input is true
 * then the internal counter is incremented and when the input is false, then the internal counter is decremented.
 */
void Ifx_Math_Debouncing_execute(Ifx_Math_Debouncing *self, bool input);

/**
 * \brief Sets the maximum value of the Debouncing counter
 *
 * \param [out] self Reference to structure that contains instance data members
 *
 * \param [in] maxDebouncingCounter Maximum value of the debouncing counter
 */
void Ifx_Math_Debouncing_setMaxDebouncingCounter(Ifx_Math_Debouncing *self, uint32_t maxDebouncingCounter);

/**
 * \brief Gets the maximum value of the Debouncing counter
 *
 * \param [out] self Reference to structure that contains instance data members
 *
 * \return uint32_t maximum value of the debouncing counter
 */
uint32_t Ifx_Math_Debouncing_getMaxDebouncingCounter(Ifx_Math_Debouncing *self);

/**
 * \brief Gets the output of the Debouncing component
 *
 * \param [inout] self Reference to structure that contains instance data members
 *
 * \return bool output of the Debouncing component
 */
bool Ifx_Math_Debouncing_getOutput(Ifx_Math_Debouncing *self);

#endif /*IFX_MATH_DEBOUNCING_H*/
