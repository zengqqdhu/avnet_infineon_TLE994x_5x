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
 * \file Ifx_FRW_ParamTable_userTypes.h
 * \brief This file contains the defined types, which are entered by the user, and are utilized by the Parameter table.
 */

#ifndef IFX_FRW_PARAMTABLE_USERTYPES_H
#define IFX_FRW_PARAMTABLE_USERTYPES_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

/* This header contains the specific datatypes / variables for the motor control example that are utilized by the
 * Parameter table. */
#include "Ifx_MS_SimpleAsFOC_types.h"
#include "mha_tle994x_5x.h"
#include "FocExampleControlInput.h"
#include "errorCollect_types.h"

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
/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/
extern Modulator_Param                       g_modulatorParam;
extern Ifx_MDA_CurrentWaveAnalysis_F16_Param g_currentWaveAnalysisParam;
extern Ifx_MDA_FluxEstimator_F16_Param       g_fluxEstimatorParam;
extern Ifx_MDA_SpeedEstimator_F16_Param      g_speedEstimatorParam;
extern Ifx_MDA_FocController_F16_Param       g_focControllerParam;
extern Ifx_MDA_IToFController_F16_Param      g_iToFParam;
extern Ifx_MDA_VToFController_F16_Param      g_vToFControllerParam;
extern Ifx_MDA_RefCurrentGen_F16_Param       g_refCurrentGenParam;
extern PowerLimitation_Param                 g_powerLimitationParam;
extern Ifx_MS_SimpleAsFOC                    g_foc;
extern Ifx_MS_SimpleAsFOC_Param              g_focParam;
extern FocExampleControlInput_Param          g_focExampleControlInputParam;
extern ErrorCollection                       g_errorCollection;

/******************************************************************************/
/*-------------------------Inline Function Prototypes-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Global Function Prototypes-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/
#endif /* IFX_FRW_PARAMTABLE_USERTYPES_H */
