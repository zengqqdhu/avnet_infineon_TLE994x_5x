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
 * \file Ifx_FRW_ParamInt.h
 * \brief Read and write data objects with dataTypeTU integer number or enum.
 * ParamTable can be configured to scale/normalize Integer numbers on the target using
 * min max limits of DU and TU.
 */

#ifndef IFX_FRW_PARAM_INT_H
#define IFX_FRW_PARAM_INT_H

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

/**
 * \brief Get the valueTU for a data object considering all paramEntry settings.
 *
 * \param [inout] paramEntry
 * \param [in] subIndex
 * \param [inout] valueTU
 * \return
 */
Ifx_ParamTable_Result Ifx_FRW_ParamInt_read(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    int64_t                      *valueTU);

/**
 * \brief
 *
 * \param [inout] paramEntry
 * \param [inout] inputBuffer
 * \return
 */
Ifx_ParamTable_Result Ifx_FRW_ParamInt_write(
    Ifx_FRW_ParamTable_paramEntry paramEntry,
    uint8_t                       subIndex,
    uint8_t                      *inputBuffer);

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

#endif /* IFX_FRW_PARAM_INT_H */
