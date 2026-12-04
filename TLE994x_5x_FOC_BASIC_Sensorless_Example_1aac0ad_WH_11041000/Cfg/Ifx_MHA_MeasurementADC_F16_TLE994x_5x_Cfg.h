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
 * \file Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Cfg.h
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MHA_MeasurementADC_F16_TLE994x_5x.py
 *          class:       Ifx_MHA_MeasurementADC_F16_TLE994x_5x
 */

#ifndef IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_H
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "stdint.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/** csaGain_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CSA_GAIN (5)
/** calibrationCycles_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CALIBRATION_CYCLES (128)
/** convertVdcToQ15_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CONVERT_VDC_TO_Q15 (20305)
/** vdcBits_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_VDC_SHIFT_FACTOR (13)
/** convertVshToQ15_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CONVERT_VSH_TO_Q15 (20305)
/** vshBits_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_VSH_BITS (13)
/** currentGainQ11_3_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_11_3 (24424)
/** currentGainQ14_65_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_14_65 (18839)
/** currentGainQ20_65_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_20_65 (26731)
/** currentGainQ25_1_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_25_1 (21992)
/** currentGainQ35_1_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_35_1 (31453)
/** currentGainQ50_1_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_50_1 (22035)
/** currentGainShift11_3_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_11_3 (11)
/** currentGainShift14_65_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_14_65 (11)
/** currentGainShift20_65_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_20_65 (12)
/** currentGainShift25_1_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_25_1 (12)
/** currentGainShift35_1_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_35_1 (13)
/** currentGainShift50_1_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_50_1 (13)
/** faultOut_DU */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_FAULT_OUT mAdcUsrFaultCallback

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/

#endif /* IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_H */
