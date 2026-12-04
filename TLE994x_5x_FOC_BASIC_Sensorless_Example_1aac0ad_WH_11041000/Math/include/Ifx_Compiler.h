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
 * \file Ifx_Compiler.h
 * \brief Provides compiler abstraction for compiler directives.
 */

#ifndef IFX_COMPILER_H
#define IFX_COMPILER_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

/*
 * Arm Compiler (armclang)
 */
#if defined(__ARMCC_VERSION)
#include "cmsis_compiler.h"

/*
 * GNU ARM Compiler
 */
#elif defined(__GNUC__)
#include "cmsis_compiler.h"

/*
 * IAR ARM Compiler
 */
#elif defined(__ICCARM__)
#include "cmsis_compiler.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/*
 * Tasking Aurix Compiler
 */
#elif defined(__TASKING__)

#define __USED __attribute__ ((used))
#define __WEAK __attribute__ ((weak))

#else

/* Unknown compiler, make sure that the code can still be compiled */
#define __USED
#define __WEAK

#endif

#endif /* IFX_COMPILER_H */
