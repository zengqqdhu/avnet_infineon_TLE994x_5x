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
 * \file Ifx_MDA_RefCurrentGen_F16_Cfg.c
 * \brief Component configuration generated from:
 *          python file: spec/Ifx_MDA_RefCurrentGen_F16.py
 *          class:       Ifx_MDA_RefCurrentGen_F16
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_MDA_RefCurrentGen_F16.h"
#include "stdint.h"
#include "Ifx_Math.h"
#include "Ifx_MDA_RefCurrentGen_F16_Cfg.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
Ifx_MDA_RefCurrentGen_F16_Param g_refCurrentGenParam =
    {
        .calcMode                        = 2,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                /**< calcMode_DU */
        .phaseRes                        = 5734,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             /**< phaseRes_DU */
        .directPhaseInd                  = 1715,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             /**< directPhaseInd_DU */
        .quadraturePhaseInd              = 1715,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             /**< quadraturePhaseInd_DU */
        .permanentMagnetFlux             = 3344,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             /**< permanentMagnetFlux_DU */
        .maxCurrentAmplitude             = 21844,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            /**< maxCurrentAmplitude_DU */
        .fluxFilterTimeConstant          = 6000,                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             /**< fluxFilterTimeConstant_DU */
        .feedbackPiPropGain              = {.value=0, .qFormat=31 },                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         /**< feedbackPiPropGain_TU */
        .feedbackPiIntegGainSamplingTime = {.value=26214, .qFormat=17 },                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     /**< feedbackPiIntegGain_TU */
    };
/* *INDENT-ON* */

/******************************************************************************/
/*-------------------Global Exported Variables/Constants----------------------*/
/******************************************************************************/
const int16_t Ifx_MDA_RefCurrentGen_F16_maxFluxTable[9] = {3344, 3351, 3372, 3406, 3453, 3512, 3583, 3666, 3759};/**< maxFluxTable_DU */
const int16_t Ifx_MDA_RefCurrentGen_F16_torqueTableMtpa[9] = {0, 1152, 1635, 2011, 2330, 2615, 2876, 3118, 3345};/**< torqueTableMtpa_DU */
const int16_t Ifx_MDA_RefCurrentGen_F16_torqueTableFieldWeakening[81] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 199, 273, 323, 360, 386, 404, 414, 418, 0, 392, 540, 641, 715, 769, 806, 828, 836, 0, 577, 798, 951, 1064, 1148, 1207, 1242, 1254, 0, 753, 1045, 1252, 1407, 1523, 1605, 1655, 1672, 0, 918, 1281, 1542, 1741, 1892, 2001, 2067, 2091, 0, 1069, 1503, 1820, 2065, 2255, 2393, 2479, 2509, 0, 1206, 1708, 2083, 2379, 2610, 2781, 2889, 2927, 0, 1325, 1895, 2330, 2679, 2957, 3165, 3297, 3345};/**< torqueTableFieldWeakening_DU */
const int16_t Ifx_MDA_RefCurrentGen_F16_dCurrentTable[81] = {-32767, -32767, -32767, -32767, -32767, -32767, -32767, -32767, -32767, -27683, -27719, -27828, -28011, -28269, -28603, -29015, -29509, -30088, -22598, -22663, -22859, -23189, -23654, -24260, -25015, -25925, -27004, -17513, -17601, -17865, -18309, -18938, -19760, -20786, -22031, -23515, -12428, -12533, -12848, -13378, -14129, -15111, -16340, -17834, -19621, -7343, -7459, -7809, -8396, -9229, -10319, -11682, -13340, -15323, -2258, -2380, -2747, -3364, -4239, -5382, -6811, -8547, -10620, 0, 0, 0, 0, 0, -301, -1726, -3455, -5513, 0, 0, 0, 0, 0, 0, 0, 0, 0};/**< dCurrentTable_DU */
const int16_t Ifx_MDA_RefCurrentGen_F16_qCurrentTable[81] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1622, 3244, 4866, 6488, 8111, 9733, 11355, 12977, 0, 2320, 4640, 6960, 9280, 11600, 13920, 16240, 18560, 0, 2852, 5705, 8557, 11410, 14262, 17115, 19967, 22820, 0, 3280, 6560, 9841, 13121, 16401, 19682, 22962, 26243, 0, 3620, 7240, 10861, 14481, 18102, 21722, 25343, 28963, 0, 3874, 7749, 11624, 15499, 19373, 23248, 27123, 30998, 0, 4037, 8075, 12112, 16150, 20187, 24225, 28262, 32300, 0, 4095, 8191, 12287, 16383, 20479, 24575, 28671, 32767};/**< qCurrentTable_DU */
