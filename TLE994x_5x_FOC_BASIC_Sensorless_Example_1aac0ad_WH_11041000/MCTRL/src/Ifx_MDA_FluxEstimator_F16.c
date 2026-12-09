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
#include "Ifx_MDA_FluxEstimator_F16.h"

/* C library */
#include "stddef.h"

/* Math library */
#include "Ifx_Compiler.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_Atan2.h"
#include "Ifx_Math_LowPass1st_F16.h"
#include "Ifx_Math_Mul.h"
#include "Ifx_Math_Sat.h"
#include "Ifx_Math_SubSat.h"
#include "Ifx_Math_Sqrt.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define FLUX_LUT_INDEX_SHIFT (30 - IFX_MATH_ADVANCEDMATH_F16_CFG_SQRT_TABLE_SIZE)
#define FLUX_MAGNITUDE_ONE_SQUARED (1UL << 30)

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
/* Private function to calculate a rotor flux axis referred to a stator axis */
static inline Ifx_Math_Fract16 Ifx_MDA_FluxEstimator_F16_calcFlux(
    Ifx_MDA_FluxEstimator_F16 *self,
    Ifx_Math_Fract16          *filterValue,
    Ifx_Math_Fract16           statorVoltage,
    Ifx_Math_Fract16           statorCurrent);

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_MDA_FluxEstimator_F16_init(Ifx_MDA_FluxEstimator_F16 *self, Ifx_MDA_FluxEstimator_F16_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize filters */
    self->filterValueAlpha = 0U;
    self->filterValueBeta  = 0U;

    /* Reset outputs */
    self->p_output.sinCos.sin = 0;
    self->p_output.sinCos.cos = 0;
}


void Ifx_MDA_FluxEstimator_F16_execute(
    Ifx_MDA_FluxEstimator_F16 *self,
    Ifx_Math_CmpFract16        statorVoltage,
    Ifx_Math_CmpFract16        statorCurrent)
{
    Ifx_MDA_FluxEstimator_F16_Output output;
    Ifx_Math_CmpFract16              rotorFlux;
    uint32_t                         magnitudeSquared;

    /* Calculate rotor flux */
    rotorFlux.real = Ifx_MDA_FluxEstimator_F16_calcFlux(self,
        &(self->filterValueAlpha),
        statorVoltage.real,
        statorCurrent.real);
    rotorFlux.imag = Ifx_MDA_FluxEstimator_F16_calcFlux(self,
        &(self->filterValueBeta),
        statorVoltage.imag,
        statorCurrent.imag);

    /* Keep the square-root lookup in range without changing the flux direction. */
    magnitudeSquared = (uint32_t)((int32_t)rotorFlux.real * rotorFlux.real) +
                       (uint32_t)((int32_t)rotorFlux.imag * rotorFlux.imag);
    if (magnitudeSquared >= FLUX_MAGNITUDE_ONE_SQUARED)
    {
        rotorFlux.real /= 2;
        rotorFlux.imag /= 2;
        magnitudeSquared = (uint32_t)((int32_t)rotorFlux.real * rotorFlux.real) +
                           (uint32_t)((int32_t)rotorFlux.imag * rotorFlux.imag);
    }
    uint32_t lutIndex = (magnitudeSquared >> FLUX_LUT_INDEX_SHIFT) + 1U;
    int32_t amplitude = (int32_t)Ifx_Math_AdvancedMath_F16_sqrtTable[lutIndex] + 1;
    output.sinCos.sin = Ifx_Math_Sat_F16_F32(((int32_t)rotorFlux.imag * 32768) / amplitude);
    output.sinCos.cos = Ifx_Math_Sat_F16_F32(((int32_t)rotorFlux.real * 32768) / amplitude);

    /* Set outputs */
    self->p_output = output;
}


static inline Ifx_Math_Fract16 Ifx_MDA_FluxEstimator_F16_calcFlux(
    Ifx_MDA_FluxEstimator_F16 *self,
    Ifx_Math_Fract16          *filterValue,
    Ifx_Math_Fract16           statorVoltage,
    Ifx_Math_Fract16           statorCurrent)
{
    Ifx_Math_Fract16 resVoltage;
    Ifx_Math_Fract16 indVoltage;
    Ifx_Math_Fract16 inducedVoltage;
    Ifx_Math_Fract16 rotorFluxAdjusted;

    /* U_R = I*R */
    resVoltage = Ifx_Math_Mul_F16(statorCurrent, self->param->phaseResQ15);

    /* U_L = I*L */
    indVoltage = Ifx_Math_Mul_F16(statorCurrent, self->param->phaseIndQ15);

    /* Uind = Us - U_R */
    inducedVoltage = Ifx_Math_SubSat_F16(statorVoltage, resVoltage);

    /* Calculate stator flux, Psi_s = integral(Uind) */
    int32_t nextFlux = (int32_t)*filterValue - Ifx_Math_Mul_F16(*filterValue, self->param->timeConstant) +
                       Ifx_Math_Mul_F16(inducedVoltage, self->param->samplingTime);
    *filterValue = Ifx_Math_Sat_F16_F32(nextFlux);

    /* Calculate the estimated rotor flux, Psi_r = Psi_s - L * I. */
    rotorFluxAdjusted = Ifx_Math_SubSat_F16(*filterValue, indVoltage);

    /* Return rotor flux */
    return rotorFluxAdjusted;
}
