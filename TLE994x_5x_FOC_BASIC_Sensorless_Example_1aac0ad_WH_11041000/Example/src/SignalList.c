/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
/* CMSIS */
#include "cmsis_compiler.h"

/* Peripheral configuration */
/* Motor Control Embedded Software Library */
// #include "Ifx_MS_FocSolution_F16.h"
#include "Ifx_MS_SimpleAsFOC.h"
// #include "Ifx_MHA_DriverGroup_F16.h"
#include "Ifx_Math_DivSat.h"
#include "Ifx_FHA_TbStreaming.h"
#include "Ifx_FHA_TbStreaming_TLE994x_5x_Cfg.h"

/* Application includes */
// #include "MctrlExample.h"
#include "SignalList.h"

extern Ifx_MS_SimpleAsFOC g_foc;

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void SignalList_init(void)
{
    Ifx_FHA_TbStreaming_setTxPtr16b(0, (uint16_t *)&Ifx_FHA_TbStreaming_TLE994x_5x_g_sampleCounter);
    Ifx_FHA_TbStreaming_setTxPtr16b(1, (uint16_t *)&g_foc.state_machine.par_actual_state);
    Ifx_FHA_TbStreaming_setTxPtr16b(2, (uint16_t *)&g_foc.controlInput.enable);
    Ifx_FHA_TbStreaming_setTxPtr16b(3, (uint16_t *)&g_foc.rateLimitInSpeedQ15);
    Ifx_FHA_TbStreaming_setTxPtr16b(4, (uint16_t *)&g_foc.speedEstimator.p_output.estimatedSpeed);
    Ifx_FHA_TbStreaming_setTxPtr16b(5, (uint16_t *)&g_foc.currentsDQ.imag);
    Ifx_FHA_TbStreaming_setTxPtr16b(6, (uint16_t *)&g_foc.currentsDQ.real);
    Ifx_FHA_TbStreaming_setTxPtr16b(7, (uint16_t *)&g_foc.currentsUVW.w);

#if IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0

    /* 8-Bit signals */
    Ifx_FHA_TbStreaming_setTxPtr8b(16, (uint8_t *)&FocDemoClosedLoop.p_status.actualControlMode);
    Ifx_FHA_TbStreaming_setTxPtr8b(17, (uint8_t *)&FocDemoClosedLoop.p_status.state);
    Ifx_FHA_TbStreaming_setTxPtr8b(18, (uint8_t *)&FocDemoClosedLoop.p_status.subState);
    Ifx_FHA_TbStreaming_setTxPtr8b(19, (uint8_t *)&g_driverGroup.bridgeDrv.p_status.state);
    Ifx_FHA_TbStreaming_setTxPtr8b(20, (uint8_t *)&g_driverGroup.measurementADC.p_status.state);
    Ifx_FHA_TbStreaming_setTxPtr8b(21, (uint8_t *)&g_driverGroup.patternGen.p_status.state);
    Ifx_FHA_TbStreaming_setTxPtr8b(22, (uint8_t *)&FocDemoClosedLoop.modulator.p_status.state);
    Ifx_FHA_TbStreaming_setTxPtr8b(23, (uint8_t *)&FocDemoClosedLoop.p_currentReconstructionInfo.sector);
#endif /* IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0 */
}
