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
 * \file Ifx_FRW_ParamFloat.h
 * \brief Read and write data objects with dataTypeTU float and dataTypeDU Fract16Q and Fract16.
 * Cause on target we do not want to use float library these parameters can not be scaled/normalized
 * in the ParamTable component. They are normalized in the com server and transferred as float.
 * Then a conversion to variable Q format or fixed Q15 is implemented here.
 */

#ifndef IFX_FRW_PARAM_FLOAT_H
#define IFX_FRW_PARAM_FLOAT_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "stdint.h"
#include "Ifx_FRW_ParamTable.h"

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
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/
Ifx_ParamTable_Result Ifx_FRW_ParamFloat_read(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    uint32_t                     *pFloatResult);
uint32_t              Ifx_FRW_ParamFloat_f16QToFloat(Ifx_Math_Fract16Q input);
Ifx_ParamTable_Result Ifx_FRW_ParamFloat_write(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    uint8_t                      *inputBuffer);
Ifx_ParamTable_Result Ifx_FRW_ParamFloat_floatToF16Q(
    uint32_t              input,
    Ifx_Math_FractQFormat qFormatMin,
    Ifx_Math_FractQFormat qFormatMax,
    Ifx_Math_Fract16Q    *result);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

#endif /* IFX_FRW_PARAM_FRACT_H */
