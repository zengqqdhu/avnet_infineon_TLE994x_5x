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
 * \file Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Cfg.h
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MHA_BridgeDrv_F16_TLE994x_5x.py
 *          class:       Ifx_MHA_BridgeDrv_F16_TLE994x_5x
 */

#ifndef IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_H
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "stdint.h"
#include "stdbool.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/** transitionTimeCycles_DU */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_TRANSITION_TIME_CYCLES (50)
/** enableFaultOut_DU */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_ENABLE_FAULT_OUT (false)
/** faultReactionOvervolt_DU */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_REACTION_OVERVOLT (3)
/** faultReactionUndervolt_DU */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_REACTION_UNDERVOLT (3)
/** faultOut_DU */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_OUT bridgeDrvUsrFaultCallback

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/

#endif /* IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_H */
