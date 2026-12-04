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
#include "Ifx_Math_Debouncing.h"

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
/* Initialize the debouncing instance based on the init flag */
void Ifx_Math_Debouncing_init(Ifx_Math_Debouncing *self, uint32_t maxCount, bool init)
{
    self->maxCount = maxCount;

    if (init == true)
    {
        self->output = true;
        self->count  = self->maxCount;
    }
    else
    {
        self->output = false;
        self->count  = 0U;
    }
}


/* Execute the debouncing instance based on the input of the component */
void Ifx_Math_Debouncing_execute(Ifx_Math_Debouncing *self, bool input)
{
    if (input == true)
    {
        if (self->count < self->maxCount)
        {
            self->count++;
        }

        if (self->count == self->maxCount)
        {
            self->output = true;
        }
    }
    else
    {
        if (self->count > 0)
        {
            self->count--;
        }

        if (self->count == 0)
        {
            self->output = false;
        }
    }
}


/* setter for the maximum value of the debouncing counter */
void Ifx_Math_Debouncing_setMaxDebouncingCounter(Ifx_Math_Debouncing *self, uint32_t maxDebouncingCounter)
{
    self->maxCount = maxDebouncingCounter;
}


/* getter of the maximum value of the debouncing counter */
uint32_t Ifx_Math_Debouncing_getMaxDebouncingCounter(Ifx_Math_Debouncing *self)
{
    return self->maxCount;
}


/* getter of the output */
bool Ifx_Math_Debouncing_getOutput(Ifx_Math_Debouncing *self)
{
    return self->output;
}
