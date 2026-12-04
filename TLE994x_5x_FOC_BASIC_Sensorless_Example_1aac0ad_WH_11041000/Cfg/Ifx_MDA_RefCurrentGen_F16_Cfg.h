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
 * \file Ifx_MDA_RefCurrentGen_F16_Cfg.h
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MDA_RefCurrentGen_F16.py
 *          class:       Ifx_MDA_RefCurrentGen_F16
 */

#ifndef IFX_MDA_REFCURRENTGEN_F16_CFG_H
#define IFX_MDA_REFCURRENTGEN_F16_CFG_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "stdint.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/** lutSize_DU */
#define IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS (3)
/** samplingTime_DU */
#define IFX_MDA_REFCURRENTGEN_F16_CFG_SAMPLING_TIME (2000)
/** minFluxMtpa_DU */
#define IFX_MDA_REFCURRENTGEN_F16_CFG_MIN_FLUX_MTPA (3344)
/** minFluxFieldWeakening_DU */
#define IFX_MDA_REFCURRENTGEN_F16_CFG_MIN_FLUX_FW (1629)

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/
extern const int16_t Ifx_MDA_RefCurrentGen_F16_maxFluxTable[9];/**< maxFluxTable_DU */
extern const int16_t Ifx_MDA_RefCurrentGen_F16_torqueTableMtpa[9];/**< torqueTableMtpa_DU */
extern const int16_t Ifx_MDA_RefCurrentGen_F16_torqueTableFieldWeakening[81];/**< torqueTableFieldWeakening_DU */
extern const int16_t Ifx_MDA_RefCurrentGen_F16_dCurrentTable[81];/**< dCurrentTable_DU */
extern const int16_t Ifx_MDA_RefCurrentGen_F16_qCurrentTable[81];/**< qCurrentTable_DU */

#endif /* IFX_MDA_REFCURRENTGEN_F16_CFG_H */
