/*
 * Copyright (c) 2026 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/**
 * \file Ifx_Math_AdvancedMath_F16_Cfg.h
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_Math_AdvancedMath_F16.py
 *          class:       Ifx_Math_AdvancedMath_F16
 */

#ifndef IFX_MATH_ADVANCEDMATH_F16_CFG_H
#define IFX_MATH_ADVANCEDMATH_F16_CFG_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "stdint.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/** piDisc_DU */
#define IFX_MATH_ADVANCEDMATH_F16_CFG_PI_DISC (0)
/** piAntiWind_DU */
#define IFX_MATH_ADVANCEDMATH_F16_CFG_PI_ANTI_WIND (1)
/** pllDelayLength_DU */
#define IFX_MATH_ADVANCEDMATH_F16_CFG_PLL_DELAY_LENGTH (16)
/** sqrtTableSize_DU */
#define IFX_MATH_ADVANCEDMATH_F16_CFG_SQRT_TABLE_SIZE (10)

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/
extern const int16_t Ifx_Math_AdvancedMath_F16_sqrtTable[1025];/**< sqrtTable_DU */

#endif /* IFX_MATH_ADVANCEDMATH_F16_CFG_H */
