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
 * \file errorCollect.h
 * \brief ToDo
 */

#ifndef ERRORCOLLECT_H
#define ERRORCOLLECT_H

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
 * \file errorCollect_types.h
 * \brief This header file contains data type definitions and macros for the FocSolution.
 */

#ifndef ERRORCOLLECT_TYPES_H
#define ERRORCOLLECT_TYPES_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "stdbool.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
typedef struct ErrorsCsa
{
    bool faultBist;
    bool faultOverCurrent;
} ErrorsCsa;
typedef struct ErrorsBdrv
{
    bool faultOverCurrent;
    bool faultOverVoltage;
    bool faultUnderVoltage;
} ErrorsBdrv;
typedef struct ErrorsCcu7
{
    bool faultTrap;
} ErrorsCcu7;
typedef struct ErrorCollection
{
    ErrorsBdrv bdrv;
    ErrorsCcu7 ccu7;
    ErrorsCsa  csa;
    bool       errorActive;
} ErrorCollection;

#endif /* ERRORCOLLECT_TYPES_H */
extern void errorCollectInit(ErrorCollection *self);
extern void errorCollectUpdate(ErrorCollection *self);
extern bool errorCollectIsErrorActive(ErrorCollection *self);
extern void errorCollectResetErrors(ErrorCollection *self);

#endif /* ERRORCOLLECT_H */
