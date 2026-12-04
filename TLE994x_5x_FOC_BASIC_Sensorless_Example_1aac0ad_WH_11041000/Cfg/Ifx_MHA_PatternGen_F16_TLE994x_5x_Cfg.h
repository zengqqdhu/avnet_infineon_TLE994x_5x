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
 * \file Ifx_MHA_PatternGen_F16_TLE994x_5x_Cfg.h
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MHA_PatternGen_F16_TLE994x_5x.py
 *          class:       Ifx_MHA_PatternGen_F16_TLE994x_5x
 */

#ifndef IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_H
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "stdint.h"
#include "stdbool.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/** deadTime_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_DEADTIME (500)
/** frequency_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_FREQUENCY_KHZ (20)
/** minDeadTime_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_MIN_DEADTIME (0)
/** currentLoopFactor_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR (1)
/** faultReactionTrap_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_FAULT_REACTION_TRAP (0)
/** enableFaultOut_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_ENABLE_FAULT_OUT (false)
/** invertRotation_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_INVERT_ROTATION (false)
/** faultOut_DU */
#define IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_FAULT_OUT patternGenTrapFaultCallback

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/

#endif /* IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_H */
