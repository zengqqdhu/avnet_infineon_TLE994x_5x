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
 * \file Ifx_MDA_SpeedEstimator_F16.h
 * \brief SpeedEstimator
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#ifndef IFX_MDA_SPEEDESTIMATOR_F16_H
#define IFX_MDA_SPEEDESTIMATOR_F16_H
#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_Math.h"
#include "Ifx_MCLTypes.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/**
 * Parameter structure containing configuration of the component
 */
typedef struct Ifx_MDA_SpeedEstimator_F16_Param
{
    /**
     * Sampling time of the component
     */
    Ifx_Math_Fract16 samplingTime;

    /**
     * Angle gain of the component
     */
    Ifx_Math_Fract16Q angleGain;

    /**
     * Speed gain of the component
     */
    Ifx_Math_Fract16Q speedGain;
} Ifx_MDA_SpeedEstimator_F16_Param;

/**
 * Contains the module output variables.
 */
typedef struct Ifx_MDA_SpeedEstimator_F16_Output
{
    /**
     * Angle output of the component
     */
    uint32_t estimatedAngle;

    /**
     * Speed output of the component
     */
    Ifx_Math_Fract16 estimatedSpeed;
} Ifx_MDA_SpeedEstimator_F16_Output;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MDA_SpeedEstimator_F16
{
    /**
     * Pointer to parameter structure
     */
    Ifx_MDA_SpeedEstimator_F16_Param *param;

    /**
     * Output of the component
     */
    Ifx_MDA_SpeedEstimator_F16_Output p_output;

    /**
     * Contains the state of the integrator for the estimated angle
     */
    uint32_t angleState;

    /**
     * Contains the state of the integrator for the estimated speed
     */
    Ifx_Math_Fract16 speedState;
} Ifx_MDA_SpeedEstimator_F16;

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/

/**
 * Global variable which holds default parameter values
 */
extern Ifx_MDA_SpeedEstimator_F16_Param g_speedEstimatorParam;

/******************************************************************************/
/*------------------------Public Unit Specification---------------------------*/
/******************************************************************************/
void Ifx_MDA_SpeedEstimator_F16_init(
    Ifx_MDA_SpeedEstimator_F16       *self,
    Ifx_MDA_SpeedEstimator_F16_Param *param);
void               Ifx_MDA_SpeedEstimator_F16_execute(Ifx_MDA_SpeedEstimator_F16 *self, SinCos sinCos);
static inline void Ifx_MDA_SpeedEstimator_F16_getOutput(
    Ifx_MDA_SpeedEstimator_F16        *self,
    Ifx_MDA_SpeedEstimator_F16_Output *output)
{
    *output = self->p_output;
}


static inline void Ifx_MDA_SpeedEstimator_F16_setSpeedState(Ifx_MDA_SpeedEstimator_F16 *self, Ifx_Math_Fract16 speed)
{
    self->speedState = speed;
}


#endif /*IFX_MATH_SPEEDESTIMATOR_F16_H*/
