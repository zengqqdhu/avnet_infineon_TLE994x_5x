/*******************************************************************************
 * File Name: ifxcfg_peripherals.c
 *
 * Description:
 * Peripheral Hardware Block configuration
 * This file was automatically generated and should not be modified.
 * Configurator Backend 3.50.0
 * device-db 4.13.0.8125
 * mtb-pdl-cat9 1.0.0.14080
 *
 *******************************************************************************
 * Copyright (c) Infineon Technologies AG
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *   Redistributions of source code must retain the above copyright notice, this
 *   list of conditions and the  following disclaimer.
 *
 *   Redistributions in binary form must reproduce the above copyright notice,
 *   this list of conditions and the following disclaimer in the documentation
 *   and/or other materials provided with the distribution.
 *
 *   Neither the name of the copyright holders nor the names of its contributors
 *   may be used to endorse or promote products derived from this software
 *   without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT  OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 ******************************************************************************/

#include "ifxcfg_peripherals.h"
#include "timing.h"

extern volatile uint32_t TimTest_pwmLoopDuration_ticks;
extern void Ifx_FOC_periodMatchCallback(void);
extern void gpt12_timer6_handler(void);
__USED void CCU7_0_Handler(void)
{
    uint32_t tmp = 0;
    Ifx_startTimingMeasurement(&tmp);

    //Achim_ajax too slow

    /*
     * if (ifx_ccu7_intr_t12_pm_is_pending(CCU7, IFX_CCU7_INTR_NODE_PTR_0))
     * {
     * Ifx_FOC_periodMatchCallback();
     * ifx_ccu7_intr_status_clr(CCU7, IFX_CCU7_INTR_T12PM);
     * }
     */
    if (CCU7->IS.bit.T12PM)
    {
        Ifx_FOC_periodMatchCallback();
        CCU7->ISR.bit.RT12PM = 1;
    }

    TimTest_pwmLoopDuration_ticks = Ifx_stopTimingMeasurement(&tmp);
}


void GPT12_0_Handler(void)
{
    if (ifx_gpt12_intr_t6_is_pending(GPT12, IFX_GPT12_INTR_NODE_PTR_0))
    {
        gpt12_timer6_handler();
        ifx_gpt12_intr_status_clr(GPT12, IFX_GPT12_INTR_TIMER_T6);
    }
}


void init_ifxcfg_peripherals(void)
{
    /* Peripheral blocks enabled in Device Configurator are initialized here. */
    const ifx_adc12_cfg_t adc12_cfg = {
        .glob_cfg     = {.bit.EN = ADC12_GLOBCFG_EN_ENABLED, .bit.ISTE = ADC12_GLOBCFG_ISTE_ENABLED},
        .clk_ctrl     = {.bit.CLKDIV = ADC12_CLKCTRL_CLKDIV_DIV_1},
        .suspend_ctrl = {.bit.SUSEN = ADC12_SUSCTRL_SUSEN_DISABLED, .bit.SUSMOD = ADC12_SUSCTRL_SUSMOD_HARD},
        .seq_cfgs     =
        {{.bit.SLOTS   = ADC12_SQCFG_SLOTS_2, .bit.SQREP = ADC12_SQCFG_SQREP_1_REP,
          .bit.COLLCFG = ADC12_SQCFG_COLLCFG_PEND, .bit.WFRCFG = ADC12_SQCFG_WFRCFG_DISABLED,
          .bit.TRGSEL  = ADC12_SQCFG_TRGSEL_TRGSQXD, .bit.GTSEL = ADC12_SQCFG_GTSEL_GTSW,
          .bit.GTSW    = ADC12_SQCFG_GTSW_UNGATED},
         {.bit.SLOTS   = ADC12_SQCFG_SLOTS_1, .bit.SQREP = ADC12_SQCFG_SQREP_1_REP,
          .bit.COLLCFG = ADC12_SQCFG_COLLCFG_PEND, .bit.WFRCFG = ADC12_SQCFG_WFRCFG_DISABLED,
          .bit.TRGSEL  = ADC12_SQCFG_TRGSEL_TRGSQXE, .bit.GTSEL = ADC12_SQCFG_GTSEL_GTSW,
          .bit.GTSW    = ADC12_SQCFG_GTSW_UNGATED},
         {.bit.SLOTS   = ADC12_SQCFG_SLOTS_3, .bit.SQREP = ADC12_SQCFG_SQREP_1_REP,
          .bit.COLLCFG = ADC12_SQCFG_COLLCFG_PEND, .bit.WFRCFG = ADC12_SQCFG_WFRCFG_DISABLED,
          .bit.TRGSEL  = ADC12_SQCFG_TRGSEL_TRGSQXD, .bit.GTSEL = ADC12_SQCFG_GTSEL_GTSW,
          .bit.GTSW    = ADC12_SQCFG_GTSW_UNGATED},
         {.bit.SLOTS   = ADC12_SQCFG_SLOTS_3, .bit.SQREP = ADC12_SQCFG_SQREP_1_REP,
          .bit.COLLCFG = ADC12_SQCFG_COLLCFG_PEND, .bit.WFRCFG = ADC12_SQCFG_WFRCFG_DISABLED,
          .bit.TRGSEL  = ADC12_SQCFG_TRGSEL_EVSQPRE, .bit.GTSEL = ADC12_SQCFG_GTSEL_GTSW,
          .bit.GTSW    = ADC12_SQCFG_GTSW_UNGATED}},
        .seq_slot_cfgs =
        {{.bit.CHSEL0 = ADC12_SQSLOT_CHSEL_CH0, .bit.CHSEL1 = ADC12_SQSLOT_CHSEL_CH2,
          .bit.CHSEL2 = ADC12_SQSLOT_CHSEL_CH0, .bit.CHSEL3 = ADC12_SQSLOT_CHSEL_CH0},
         {.bit.CHSEL0 = ADC12_SQSLOT_CHSEL_CH1, .bit.CHSEL1 = ADC12_SQSLOT_CHSEL_CH0,
          .bit.CHSEL2 = ADC12_SQSLOT_CHSEL_CH0, .bit.CHSEL3 = ADC12_SQSLOT_CHSEL_CH0},
         {.bit.CHSEL0 = ADC12_SQSLOT_CHSEL_CH3, .bit.CHSEL1 = ADC12_SQSLOT_CHSEL_CH5,
          .bit.CHSEL2 = ADC12_SQSLOT_CHSEL_CH7, .bit.CHSEL3 = ADC12_SQSLOT_CHSEL_CH0},
         {.bit.CHSEL0 = ADC12_SQSLOT_CHSEL_CH8, .bit.CHSEL1 = ADC12_SQSLOT_CHSEL_CH6,
          .bit.CHSEL2 = ADC12_SQSLOT_CHSEL_CH4, .bit.CHSEL3 = ADC12_SQSLOT_CHSEL_CH0}},
        .ch_cfgs =
        {{.bit.INSEL   = ADC12_CHCFG_INSEL_AN11, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN11, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN0, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN4, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG1},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN4, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG1},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN5, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG1},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN5, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG1},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN6, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG1},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN6, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG1},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0},
         {.bit.INSEL   = ADC12_CHCFG_INSEL_AN3, .bit.CHREP = ADC12_CHCFG_CHREP_CHREP0,
          .bit.FILSEL  = ADC12_CHCFG_FILSEL_NOT_ASSIGNED, .bit.CMPSEL = ADC12_CHCFG_CMPSEL_NOT_ASSIGNED,
          .bit.CLASSEL = ADC12_CHCFG_CLASSEL_CONVCFG0}},
        .conv_class_cfgs =
        {{.bit.STC  = ADC12_CONVCFG_STC_STC6, .bit.MSBD = ADC12_CONVCFG_MSBD_DISABLED,
          .bit.PCAL = ADC12_CONVCFG_PCAL_DISABLED},
         {.bit.STC  = ADC12_CONVCFG_STC_STC11, .bit.MSBD = ADC12_CONVCFG_MSBD_DISABLED,
          .bit.PCAL = ADC12_CONVCFG_PCAL_DISABLED},
         {.bit.STC  = ADC12_CONVCFG_STC_STC6, .bit.MSBD = ADC12_CONVCFG_MSBD_DISABLED,
          .bit.PCAL = ADC12_CONVCFG_PCAL_DISABLED},
         {.bit.STC  = ADC12_CONVCFG_STC_STC6, .bit.MSBD = ADC12_CONVCFG_MSBD_DISABLED,
          .bit.PCAL = ADC12_CONVCFG_PCAL_DISABLED}}, .cal_en = {.bit.CALEN = 0xFFFF},
        .filt_cfg                                            =
        {.bit.COEF_A0 = ADC12_FILTCFG_COEF_A_1_2, .bit.COEF_A1 = ADC12_FILTCFG_COEF_A_1_2,
         .bit.COEF_A2 = ADC12_FILTCFG_COEF_A_1_2, .bit.COEF_A3 = ADC12_FILTCFG_COEF_A_1_2},
        .cmp_cfgs =
        {{.bit.LOWER          = 0x0, .bit.INP_SEL = ADC12_CMPCFG_INP_SEL_RES, .bit.HYST_LO = ADC12_CMPCFG_HYST_LO_OFF,
          .bit.UPPER          = 0x0, .bit.BLANK_TIME = ADC12_CMPCFG_BLANK_TIME_OFF,
          .bit.RST_BLANK_TIME = ADC12_CMPCFG_RST_BLANK_TIME_NO_RESTART, .bit.HYST_UP = ADC12_CMPCFG_HYST_UP_OFF,
          .bit.MODE           = ADC12_CMPCFG_MODE_RANGE},
         {.bit.LOWER          = 0x0, .bit.INP_SEL = ADC12_CMPCFG_INP_SEL_RES,
          .bit.HYST_LO        = ADC12_CMPCFG_HYST_LO_OFF,
          .bit.UPPER          = 0x0, .bit.BLANK_TIME = ADC12_CMPCFG_BLANK_TIME_OFF,
          .bit.RST_BLANK_TIME = ADC12_CMPCFG_RST_BLANK_TIME_NO_RESTART, .bit.HYST_UP = ADC12_CMPCFG_HYST_UP_OFF,
          .bit.MODE           = ADC12_CMPCFG_MODE_RANGE},
         {.bit.LOWER          = 0x0, .bit.INP_SEL = ADC12_CMPCFG_INP_SEL_RES,
          .bit.HYST_LO        = ADC12_CMPCFG_HYST_LO_OFF,
          .bit.UPPER          = 0x0, .bit.BLANK_TIME = ADC12_CMPCFG_BLANK_TIME_OFF,
          .bit.RST_BLANK_TIME = ADC12_CMPCFG_RST_BLANK_TIME_NO_RESTART, .bit.HYST_UP = ADC12_CMPCFG_HYST_UP_OFF,
          .bit.MODE           = ADC12_CMPCFG_MODE_RANGE},
         {.bit.LOWER          = 0x0, .bit.INP_SEL = ADC12_CMPCFG_INP_SEL_RES,
          .bit.HYST_LO        = ADC12_CMPCFG_HYST_LO_OFF,
          .bit.UPPER          = 0x0, .bit.BLANK_TIME = ADC12_CMPCFG_BLANK_TIME_OFF,
          .bit.RST_BLANK_TIME = ADC12_CMPCFG_RST_BLANK_TIME_NO_RESTART, .bit.HYST_UP = ADC12_CMPCFG_HYST_UP_OFF,
          .bit.MODE           = ADC12_CMPCFG_MODE_RANGE}},
        .intr_cfg =
        {.intr =
         {.ch_conv_done =
          {IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED},
          .cmp_low =
          {IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED},
          .cmp_up =
          {IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED},
          .seq_done =
          {IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED},
          .seq_coll =
          {IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED},
          .seq_wfr =
          {IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED, IFX_ADC12_INTR_EN_DISABLED,
           IFX_ADC12_INTR_EN_DISABLED}},
         .inp =
         {.ch_conv_done =
          {ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0,
           ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0,
           ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0,
           ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0, ADC12_INP0_INP_CH_IRQ0},
          .cmp_low =
          {ADC12_INP2_INP_CMP_LO_IRQ2, ADC12_INP2_INP_CMP_LO_IRQ2, ADC12_INP2_INP_CMP_LO_IRQ2,
           ADC12_INP2_INP_CMP_LO_IRQ2},
          .cmp_up =
          {ADC12_INP2_INP_CMP_UP_IRQ2, ADC12_INP2_INP_CMP_UP_IRQ2, ADC12_INP2_INP_CMP_UP_IRQ2,
           ADC12_INP2_INP_CMP_UP_IRQ2},
          .seq_done =
          {ADC12_INP3_INP_SQ_IRQ3, ADC12_INP3_INP_SQ_IRQ3, ADC12_INP3_INP_SQ_IRQ3, ADC12_INP3_INP_SQ_IRQ3},
          .seq_coll =
          {ADC12_INP3_INP_COLL_IRQ3, ADC12_INP3_INP_COLL_IRQ3, ADC12_INP3_INP_COLL_IRQ3,
           ADC12_INP3_INP_COLL_IRQ3},
          .seq_wfr =
          {ADC12_INP3_INP_WFR_IRQ3, ADC12_INP3_INP_WFR_IRQ3, ADC12_INP3_INP_WFR_IRQ3,
           ADC12_INP3_INP_WFR_IRQ3}}}, .wait_for = ifx_syslib_wait_for
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    ADC12->IEN0.reg      = IFX_ADC12_IEN0_CLR;
    ADC12->IEN1.reg      = IFX_ADC12_IEN1_CLR;
    ADC12->SQSTSCLR.reg  = IFX_ADC12_SQSTSCLR_CLR;
    ADC12->CHSTSCLR.reg  = IFX_ADC12_CHSTSCLR_CLR;
    ADC12->CMPSTSCLR.reg = IFX_ADC12_CMPSTSCLR_CLR;
    NVIC_DisableIRQ(ADC12_INP0_IRQn);
    NVIC_DisableIRQ(ADC12_INP1_IRQn);
    NVIC_DisableIRQ(ADC12_INP2_IRQn);
    NVIC_DisableIRQ(ADC12_INP3_IRQn);
    NVIC_ClearPendingIRQ(ADC12_INP0_IRQn);
    NVIC_ClearPendingIRQ(ADC12_INP1_IRQn);
    NVIC_ClearPendingIRQ(ADC12_INP2_IRQn);
    NVIC_ClearPendingIRQ(ADC12_INP3_IRQn);
    ifx_adc12_init(ADC12, &adc12_cfg);
    NVIC_SetPriority(ADC12_INP0_IRQn, 0);
    NVIC_SetPriority(ADC12_INP1_IRQn, 0);
    NVIC_SetPriority(ADC12_INP2_IRQn, 0);
    NVIC_SetPriority(ADC12_INP3_IRQn, 0);
    ifx_bdrv_cfg_t bdrv_cfg = {
        .hb1_cfg.cfg                                       = IFX_BDRV_GATE_CFG_EN,
        .hb1_cfg.pwm_hb                                    = BDRV_CTRL_INSELHB_INA,
        .hb1_cfg.diag_hs                                   = BDRV_CTRL_DIAGHB_DISABLED,
        .hb2_cfg.cfg                                       = IFX_BDRV_GATE_CFG_EN,
        .hb2_cfg.pwm_hb                                    = BDRV_CTRL_INSELHB_INA,
        .hb2_cfg.diag_hs                                   = BDRV_CTRL_DIAGHB_DISABLED,
        .hb3_cfg.cfg                                       = IFX_BDRV_GATE_CFG_EN,
        .hb3_cfg.pwm_hb                                    = BDRV_CTRL_INSELHB_INA,
        .hb3_cfg.diag_hs                                   = BDRV_CTRL_DIAGHB_DISABLED,
        .chrg_pump_cfg.bit.ENCP                            = BDRV_CPCTRL_ENCP_ENABLED,
        .chrg_pump_cfg.bit.LOWSUP                          = BDRV_CPCTRL_LOWSUP_DISABLED,
        .chrg_pump_cfg.bit.FMOD                            = BDRV_CPCTRL_FMOD_DISABLED,
        .chrg_pump_cfg.bit.CLKDIV                          = 160,
        .chrg_pump_cfg.bit.VCPHUVTH                        = BDRV_CPCTRL_VCPHUVTH_VTH_1,
        .ls_chrg_cfg.chrg_curr_ph1_active                  = BDRV_IONLS_I_ISW_63,
        .ls_chrg_cfg.chrg_curr_ph2_active                  = BDRV_IONLS_I_ISW_63,
        .ls_chrg_cfg.chrg_curr_ph3_active                  = BDRV_IONLS_I_ISW_63,
        .ls_chrg_cfg.chrg_time_ph1_active                  = BDRV_TONLS_T_TSW_8,
        .ls_chrg_cfg.chrg_time_ph2_active                  = BDRV_TONLS_T_TSW_8,
        .hs_chrg_cfg.chrg_curr_ph1_active                  = BDRV_IONHS_I_ISW_63,
        .hs_chrg_cfg.chrg_curr_ph2_active                  = BDRV_IONHS_I_ISW_63,
        .hs_chrg_cfg.chrg_curr_ph3_active                  = BDRV_IONHS_I_ISW_63,
        .hs_chrg_cfg.chrg_time_ph1_active                  = BDRV_TONHS_T_TSW_8,
        .hs_chrg_cfg.chrg_time_ph2_active                  = BDRV_TONHS_T_TSW_8,
        .ls_dischrg_cfg.dischrg_curr_ph1_active            = BDRV_IOFFLS_I_ISW_63,
        .ls_dischrg_cfg.dischrg_curr_ph2_active            = BDRV_IOFFLS_I_ISW_63,
        .ls_dischrg_cfg.dischrg_time_ph1_active            = BDRV_TOFFLS_T_TSW_8,
        .ls_dischrg_cfg.dischrg_time_ph2_active            = BDRV_TOFFLS_T_TSW_8,
        .ls_dischrg_cfg.dischrg_time_ph3_active            = BDRV_TOFFLS_T_TSW_8,
        .hs_dischrg_cfg.dischrg_curr_ph1_active            = BDRV_IOFFHS_I_ISW_63,
        .hs_dischrg_cfg.dischrg_curr_ph2_active            = BDRV_IOFFHS_I_ISW_63,
        .hs_dischrg_cfg.dischrg_time_ph1_active            = BDRV_TOFFHS_T_TSW_8,
        .hs_dischrg_cfg.dischrg_time_ph2_active            = BDRV_TOFFHS_T_TSW_8,
        .hs_dischrg_cfg.dischrg_time_ph3_active            = BDRV_TOFFHS_T_TSW_8,
        .free_wheeling_cfg.curr                            = BDRV_TICOM_IFW_IFW_7,
        .free_wheeling_cfg.switching_time                  = BDRV_TICOM_TFW_FW_8,
        .gate_curr_cfg.hold_curr                           = BDRV_TICOM_IHOLD_IH_3,
        .gate_curr_cfg.static_dischrg_curr                 = BDRV_TICOM_IDCHGST_ID_0,
        .drain_src_cfg.bit.VDSOVTHLS                       = BDRV_VTSEL_VDSOVTHLS_VTH_1,
        .drain_src_cfg.bit.VDSOVTHHS                       = BDRV_VTSEL_VDSOVTHHS_VTH_1,
        .drain_src_cfg.bit.TVDSBLK                         = BDRV_VTSEL_TVDSBLK_BLK_3,
        .drain_src_cfg.bit.TVDSBLKFW                       = BDRV_VTSEL_TVDSBLKFW_BLK_3,
        .drain_src_cfg.bit.TVDSFILT                        = BDRV_VTSEL_TVDSFILT_FILT_2,
        .cross_curr_cfg.cross_curr_prot_time_active        = BDRV_TICOM_TCCP_CCP_0,
        .cross_curr_cfg.cross_curr_prot_time_free_wheeling = BDRV_TICOM_TCCPFW_CCP_0,
        .switch_off_cfg.switch_off_fail                    = BDRV_CTRL_FAILOFF_SEQUENCE,
        .switch_off_cfg.switch_off_vds_ov                  = BDRV_CTRL_VDSOFF_ALL,
        .switch_off_cfg.switch_off_vcph_uv                 = BDRV_CTRL_VCPHUVOFF_ALL,
        .switch_off_cfg.switch_off_suspend                 = BDRV_CTRL_SUS_CONT,
        .drv_mapping_cfg.bit.AUTOHB1                       = BDRV_DRVMAP_AUTOHB_DISABLED,
        .drv_mapping_cfg.bit.ACTHB1                        = BDRV_DRVMAP_ACTHB_LS,
        .drv_mapping_cfg.bit.AUTOHB2                       = BDRV_DRVMAP_AUTOHB_DISABLED,
        .drv_mapping_cfg.bit.ACTHB2                        = BDRV_DRVMAP_ACTHB_LS,
        .drv_mapping_cfg.bit.AUTOHB3                       = BDRV_DRVMAP_AUTOHB_DISABLED,
        .drv_mapping_cfg.bit.ACTHB3                        = BDRV_DRVMAP_ACTHB_LS, .wait_cfg = ifx_syslib_wait_us,
        .intr_cfg.vds_ov_ls1                               = BDRV_IEN_VDSOVLS_DISABLED,
        .intr_cfg.vds_ov_hs1                               = BDRV_IEN_VDSOVHS_DISABLED,
        .intr_cfg.vds_ov_ls2                               = BDRV_IEN_VDSOVLS_DISABLED,
        .intr_cfg.vds_ov_hs2                               = BDRV_IEN_VDSOVHS_DISABLED,
        .intr_cfg.vds_ov_ls3                               = BDRV_IEN_VDSOVLS_DISABLED,
        .intr_cfg.vds_ov_hs3                               = BDRV_IEN_VDSOVHS_DISABLED,
        .intr_cfg.over_temp                                = BDRV_IEN_OT_DISABLED,
        .intr_cfg.vscp_uv                                  = BDRV_IEN_VSCPUV_DISABLED,
        .intr_cfg.vscp_ov                                  = BDRV_IEN_VSCPOV_DISABLED,
        .intr_cfg.vcph_uv                                  = BDRV_IEN_VCPHUV_DISABLED,
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    BDRV->IEN.reg = IFX_BDRV_IEN_RESET;
    BDRV->ISC.reg = IFX_BDRV_ISC_CLR;
    NVIC_DisableIRQ(BDRV_INP0_IRQn);
    NVIC_ClearPendingIRQ(BDRV_INP0_IRQn);
    ifx_bdrv_init(BDRV, &bdrv_cfg);
    NVIC_SetPriority(BDRV_INP0_IRQn, 3);
    const ifx_ccu7_cfg_t ccu7_cfg = {
        .input_sel_cfg =
        {.cc70   = CCU7_PISEL0_ISCC70_CC70_0, .cc71 = CCU7_PISEL0_ISCC71_CC71_0, .cc72 = CCU7_PISEL0_ISCC72_CC72_0,
         .trap   = CCU7_PISEL0_ISTRP_CTRAP_0, .ccpos0 = CCU7_PISEL0_ISPOS0_CCPOS0_0,
         .ccpos1 = CCU7_PISEL0_ISPOS1_CCPOS1_0, .ccpos2 = CCU7_PISEL0_ISPOS2_CCPOS2_0,
         .t12hr  = CCU7_PISEL0_IST12HR_T12HR0, .t13hr = CCU7_PISEL2_IST13HR_T13HR0,
         .cnt12  = CCU7_PISEL2_ISCNT12_T12PRESCALER, .cnt13 = CCU7_PISEL2_ISCNT13_T13PRESCALER,
         .t12ext = CCU7_PISEL2_T12EXT_EXT_0, .t13ext = CCU7_PISEL2_T13EXT_EXT_0,
         .t14hr  = CCU7_PISEL2x_IST1xHR_T1XHR0, .cnt14 = CCU7_PISEL2x_ISCNT1x_T1XPRESCALER,
         .t14ext = CCU7_PISEL2x_T1xEXT_EXT_0, .t15hr = CCU7_PISEL2x_IST1xHR_T1XHR0,
         .cnt15  = CCU7_PISEL2x_ISCNT1x_T1XPRESCALER, .t15ext = CCU7_PISEL2x_T1xEXT_EXT_0,
         .t16hr  = CCU7_PISEL2x_IST1xHR_T1XHR0, .cnt16 = CCU7_PISEL2x_ISCNT1x_T1XPRESCALER,
         .t16ext = CCU7_PISEL2x_T1xEXT_EXT_0},
        .modulation_cfg =
        {.dt_input_ch0         = CCU7_T12DTINSEL_DTINSEL0_CC70BST, .dt_input_ch1 = CCU7_T12DTINSEL_DTINSEL1_CC71BST,
         .dt_input_ch2         = CCU7_T12DTINSEL_DTINSEL2_CC72BST, .t12_cc70_mod_en = CCU7_MODCTR_T12MODEN0_ENABLED,
         .t12_cout70_mod_en    = CCU7_MODCTR_T12MODEN1_ENABLED, .t12_cc71_mod_en = CCU7_MODCTR_T12MODEN2_ENABLED,
         .t12_cout71_mod_en    = CCU7_MODCTR_T12MODEN3_ENABLED, .t12_cc72_mod_en = CCU7_MODCTR_T12MODEN4_ENABLED,
         .t12_cout72_mod_en    = CCU7_MODCTR_T12MODEN5_ENABLED, .t13_cc70_mod_en = CCU7_MODCTR_T13MODEN0_DISABLED,
         .t13_cout70_mod_en    = CCU7_MODCTR_T13MODEN1_DISABLED, .t13_cc71_mod_en = CCU7_MODCTR_T13MODEN2_DISABLED,
         .t13_cout71_mod_en    = CCU7_MODCTR_T13MODEN3_DISABLED, .t13_cc72_mod_en = CCU7_MODCTR_T13MODEN4_DISABLED,
         .t13_cout72_mod_en    = CCU7_MODCTR_T13MODEN5_DISABLED, .passive_state_cc70 = CCU7_CMPSTAT_CC70PS_ZERO,
         .passive_state_cout70 = CCU7_CMPSTAT_COUT70PS_ONE, .passive_state_cc71 = CCU7_CMPSTAT_CC71PS_ZERO,
         .passive_state_cout71 = CCU7_CMPSTAT_COUT71PS_ONE, .passive_state_cc72 = CCU7_CMPSTAT_CC72PS_ZERO,
         .passive_state_cout72 = CCU7_CMPSTAT_COUT72PS_ONE, .passive_state_cout73 = CCU7_CMPSTAT_COUT73PS_ONE,
         .passive_level_cc70   = CCU7_PSLR_PSL_LEVEL0, .passive_level_cout70 = CCU7_PSLR_PSL_LEVEL0,
         .passive_level_cc71   = CCU7_PSLR_PSL_LEVEL0, .passive_level_cout71 = CCU7_PSLR_PSL_LEVEL0,
         .passive_level_cc72   = CCU7_PSLR_PSL_LEVEL0, .passive_level_cout72 = CCU7_PSLR_PSL_LEVEL0,
         .passive_level_cout73 = CCU7_PSLR_PSL73_LEVEL0, .t13_inverted_mod = CCU7_CMPSTAT_T13IM_NOTINVERTED,
         .t13_cmp_output_en    = CCU7_MODCTR_ECT13O_ENABLED, },
        .clk_cfg =
        {.fdiv0_p_q = 0, .fdiv1_p_q = 0, .fdiv0_sel = CCU7_T_CLK_CTRL_FDIV0_SEL_8BY8,
         .fdiv1_sel = CCU7_T_CLK_CTRL_FDIV1_SEL_8BY8},
        .hall_cfg =
        {.sync                = CCU7_T12MSEL_HSYNC_ANY, .delay_bypass = CCU7_T12MSEL_DBYP_NOTACTIVE,
         .hall_sensitivity_en = CCU7_KSCSR_SBy_FALSE},
        .mcm_cfg =
        {.en                          = CCU7_MODCTR_MCMEN_ENABLED, .switch_sel = CCU7_MCMCTR_SWSEL_NOREQUEST,
         .switch_sync                 = CCU7_MCMCTR_SWSYN_DIRECT,
         .shadow_transfer_t12_up_en   = CCU7_MCMCTR_STE12U_NOACTION,
         .shadow_transfer_t12_down_en = CCU7_MCMCTR_STE12D_NOACTION,
         .shadow_transfer_t13_up_en   = CCU7_MCMCTR_STE13U_NOACTION},
        .t12_cfg =
        {.prescaler                = CCU7_TCTR0_T12PRE_DISABLED, .clk_sel = CCU7_T_CLK_CTRL_T1y_CLK_SEL_NODIV,
         .mode                     = CCU7_TCTR0_CTM_EDGEALIGNEDMODE, .single_shot = CCU7_TCTR2_T12SSC_DISABLED,
         .external_run             = CCU7_TCTR2_T12RSEL_DISABLED, .sensitivity_en = CCU7_KSCSR_SBy_FALSE,
         .cap_cmp_mode_cc70_cout70 = IFX_CCU7_CAP_CMP_MODE_CMP_CC7x_COUT7x,
         .cap_cmp_mode_cc71_cout71 = IFX_CCU7_CAP_CMP_MODE_CMP_CC7x_COUT7x,
         .cap_cmp_mode_cc72_cout72 = IFX_CCU7_CAP_CMP_MODE_CMP_CC7x_COUT7x, .timer_val = 1999, .cmp_val_cc70a = 0,
         .cmp_val_c70b             = 0, .cmp_val_cc71a = 0, .cmp_val_c71b = 0, .cmp_val_cc72a = 0, .cmp_val_c72b = 0},
        .t13_cfg =
        {.prescaler    = CCU7_TCTR0_T13PRE_DISABLED, .clk_sel = CCU7_T_CLK_CTRL_T1y_CLK_SEL_NODIV,
         .single_shot  = CCU7_TCTR2_T13SSC_ENABLED, .run_trig = 5, .run_trig_cond = 3,
         .external_run = CCU7_TCTR2_T13RSEL_DISABLED, .sensitivity_en = CCU7_KSCSR_SBy_FALSE, .timer_val = 1,
         .cmp_val      = 0}, .prescaler = CCU7_TCTR1_T1xPRE_DISABLED,
        .t14_cfg                        =
        {.clk_sel       = CCU7_T_CLK_CTRL_T1y_CLK_SEL_NODIV, .single_shot = CCU7_TCTR2x_T1xSSC_DISABLED,
         .run_trig      = 0,
         .run_trig_cond = 0, .external_run = CCU7_TCTR2x_T1xRSEL_DISABLED, .sensitivity_en = CCU7_KSCSR_SBy_FALSE,
         .timer_val     = 1, .cmp_val = 0},
        .t15_cfg =
        {.clk_sel       = CCU7_T_CLK_CTRL_T1y_CLK_SEL_NODIV, .single_shot = CCU7_TCTR2x_T1xSSC_ENABLED, .run_trig = 6,
         .run_trig_cond = 1, .external_run = CCU7_TCTR2x_T1xRSEL_DISABLED, .sensitivity_en = CCU7_KSCSR_SBy_FALSE,
         .timer_val     = 1, .cmp_val = 0},
        .t16_cfg =
        {.clk_sel       = CCU7_T_CLK_CTRL_T1y_CLK_SEL_NODIV, .single_shot = CCU7_TCTR2x_T1xSSC_DISABLED,
         .run_trig      = 0,
         .run_trig_cond = 0, .external_run = CCU7_TCTR2x_T1xRSEL_DISABLED, .sensitivity_en = CCU7_KSCSR_SBy_FALSE,
         .timer_val     = 1, .cmp_val = 0},
        .intr_cfg =
        {.cc70                = CCU7_INP_INPCC70_SR0, .cc71 = CCU7_INP_INPCC71_SR0, .cc72 = CCU7_INP_INPCC72_SR0,
         .che                 = CCU7_INP_INPCHE_SR0, .err = CCU7_INP_INPERR_SR0, .t12 = CCU7_INP_INPT12_SR0,
         .t13                 = CCU7_INP_INPT13_SR0, .c70b = CCU7_INP_2_INPCC70B_SR0, .c71b = CCU7_INP_2_INPCC71B_SR0,
         .c72b                = CCU7_INP_2_INPCC72B_SR0, .t14 = CCU7_INP_2_INPT14_SR0, .t15 = CCU7_INP_2_INPT15_SR0,
         .t16                 = CCU7_INP_2_INPT16_SR0, .lost_bit_np = CCU7_LI_INPLBE_0,
         .cc70a_rise          = IFX_CCU7_INTR_EN_DISABLED,
         .cc70a_fall          = IFX_CCU7_INTR_EN_DISABLED, .cc71a_rise = IFX_CCU7_INTR_EN_DISABLED,
         .cc71a_fall          = IFX_CCU7_INTR_EN_DISABLED, .cc72a_rise = IFX_CCU7_INTR_EN_DISABLED,
         .cc72a_fall          = IFX_CCU7_INTR_EN_DISABLED, .t12om = IFX_CCU7_INTR_EN_DISABLED,
         .t12pm               = IFX_CCU7_INTR_EN_ENABLED, .t13cm = IFX_CCU7_INTR_EN_DISABLED,
         .t13pm               = IFX_CCU7_INTR_EN_DISABLED,
         .trap                = IFX_CCU7_INTR_EN_DISABLED, .correct_hall_event = IFX_CCU7_INTR_EN_DISABLED,
         .wrong_hall_event    = IFX_CCU7_INTR_EN_DISABLED, .idle = IFX_CCU7_INTR_EN_DISABLED,
         .mcm_shadow_transfer = IFX_CCU7_INTR_EN_DISABLED, .c70b_rise = IFX_CCU7_INTR_EN_DISABLED,
         .c70b_fall           = IFX_CCU7_INTR_EN_DISABLED, .c71b_rise = IFX_CCU7_INTR_EN_DISABLED,
         .c71b_fall           = IFX_CCU7_INTR_EN_DISABLED, .c72b_rise = IFX_CCU7_INTR_EN_DISABLED,
         .c72b_fall           = IFX_CCU7_INTR_EN_DISABLED, .t14cm = IFX_CCU7_INTR_EN_DISABLED,
         .t14pm               = IFX_CCU7_INTR_EN_DISABLED, .t15cm = IFX_CCU7_INTR_EN_DISABLED,
         .t15pm               = IFX_CCU7_INTR_EN_DISABLED, .t16cm = IFX_CCU7_INTR_EN_DISABLED,
         .t16pm               = IFX_CCU7_INTR_EN_DISABLED, .lost_bit = IFX_CCU7_INTR_EN_DISABLED},
        .dead_time_cfg =
        {.clk_sel          = CCU7_T_CLK_CTRL_DT_CLK_SEL_NODIV, .dead_time_en_ch0 = CCU7_T12DTC_DTE0_ENABLED,
         .dead_time_en_ch1 = CCU7_T12DTC_DTE1_ENABLED, .dead_time_en_ch2 = CCU7_T12DTC_DTE2_ENABLED,
         .dead_time_ch0    = {.bit.DTM_RISE = 0, .bit.DTM_FALL = 0},
         .dead_time_ch1    = {.bit.DTM_RISE = 0, .bit.DTM_FALL = 0},
         .dead_time_ch2    = {.bit.DTM_RISE = 0, .bit.DTM_FALL = 0}},
        .trap_cfg =
        {.trap_mode           = IFX_CCU7_TRAP_MODE_T12ZM, .trap_clr = CCU7_TRPCTR_TRPM2_AUTOMATIC,
         .trap_cc70_en        = CCU7_TRPCTR_TRPEN_FALSE, .trap_cout70_en = CCU7_TRPCTR_TRPEN_FALSE,
         .trap_cc71_en        = CCU7_TRPCTR_TRPEN_FALSE, .trap_cout71_en = CCU7_TRPCTR_TRPEN_FALSE,
         .trap_cc72_en        = CCU7_TRPCTR_TRPEN_FALSE, .trap_cout72_en = CCU7_TRPCTR_TRPEN_FALSE,
         .trap_t13_en         = CCU7_TRPCTR_TRPEN13_FALSE, .trap_pin_en = CCU7_TRPCTR_TRPPEN_FALSE,
         .trap_sensitivity_en = CCU7_KSCSR_SBy_FALSE}
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    CCU7->IEN.reg   = IFX_CCU7_IEN_RESET;
    CCU7->IEN_2.reg = IFX_CCU7_IEN_2_RESET;
    CCU7->ISR.reg   = IFX_CCU7_ISR_CLR;
    CCU7->ISR_2.reg = IFX_CCU7_ISR_2_CLR;
    NVIC_DisableIRQ(CCU7_INP0_IRQn);
    NVIC_DisableIRQ(CCU7_INP1_IRQn);
    NVIC_DisableIRQ(CCU7_INP2_IRQn);
    NVIC_DisableIRQ(CCU7_INP3_IRQn);
    NVIC_ClearPendingIRQ(CCU7_INP0_IRQn);
    NVIC_ClearPendingIRQ(CCU7_INP1_IRQn);
    NVIC_ClearPendingIRQ(CCU7_INP2_IRQn);
    NVIC_ClearPendingIRQ(CCU7_INP3_IRQn);
    ifx_ccu7_init(CCU7, &ccu7_cfg);
    NVIC_SetPriority(CCU7_INP0_IRQn, 0);
    NVIC_EnableIRQ(CCU7_INP0_IRQn);
    NVIC_SetPriority(CCU7_INP1_IRQn, 0);
    NVIC_SetPriority(CCU7_INP2_IRQn, 0);
    NVIC_SetPriority(CCU7_INP3_IRQn, 0);
    const ifx_csa_cfg_t csa_cfg = {
        .ctrl =
        {.bit.EN       = CSA_CTRL_EN_ENABLED, .bit.OUTSEL = CSA_CTRL_OUTSEL_CSO, .bit.GAIN = CSA_CTRL_GAIN_GAIN_5,
         .bit.DIR      = CSA_CTRL_DIR_BI, .bit.OCTH = CSA_CTRL_OCTH_VTH_0, .bit.OCFILT = CSA_CTRL_OCFILT_FILT_0,
         .bit.GAINTEST = CSA_CTRL_GAINTEST_DISABLED, }, .over_curr_intr_en = false, .bist_fail_intr_en = false,
        .wait_for                                                          = ifx_syslib_wait_for
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    CSA->IEN.reg = IFX_CSA_IEN_RESET;
    CSA->ISC.reg = IFX_CSA_ISC_CLR;
    NVIC_DisableIRQ(CSA_INP0_IRQn);
    NVIC_DisableIRQ(CSA_INP1_IRQn);
    NVIC_ClearPendingIRQ(CSA_INP0_IRQn);
    NVIC_ClearPendingIRQ(CSA_INP1_IRQn);
    ifx_csa_init(CSA, &csa_cfg);
    NVIC_SetPriority(CSA_INP0_IRQn, 0);
    NVIC_SetPriority(CSA_INP1_IRQn, 0);

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    GPT12->IEN.reg = IFX_GPT12_IEN_RESET;
    GPT12->ISC.reg = IFX_GPT12_ISC_CLR;
    NVIC_DisableIRQ(GPT12_INP0_IRQn);
    NVIC_DisableIRQ(GPT12_INP1_IRQn);
    NVIC_ClearPendingIRQ(GPT12_INP0_IRQn);
    NVIC_ClearPendingIRQ(GPT12_INP1_IRQn);
    const ifx_gpt12_cfg_t        gpt12_cfg = {
        .gpt1_prescaler = GPT12_T3CON_BPS1_4, .gpt2_prescaler = GPT12_T6CON_BPS2_4,
    };
    ifx_gpt12_init(GPT12, &gpt12_cfg);
    const ifx_gpt12_t2_cfg_t     t2_cfg = {
        .in_sel_t2in = GPT12_PISEL_IST2IN_T2INA, .in_sel_t2eud = GPT12_PISEL_IST2EUD_T2EUDA, .mode_param = 0,
        .mode        = GPT12_T2CON_T2M_TIMERMODE, .cnt_dir = GPT12_T2CON_T2UD_UP,
        .ext_run_en  = GPT12_T2CON_T2UDE_T2UD,
        .remote_ctrl = GPT12_T2CON_T2RC_T2R, .intr_incr_mode_dis = GPT12_T2CON_T2IRDIS_ENABLED, .timer_val = 65535,
        .intr_en     = IFX_GPT12_INTR_EN_DISABLED, .iptr = GPT12_IPTR_T2IRPTR_IRQ0
    };
    ifx_gpt12_t2_cfg(GPT12, &t2_cfg);
    const ifx_gpt12_t3_cfg_t     t3_cfg = {
        .in_sel_t3in               = GPT12_PISEL_IST3IN_T3INA, .in_sel_t3eud = GPT12_PISEL_IST3EUD_T3EUDA,
        .mode_param                = 0,
        .mode                      = GPT12_T3CON_T3M_TIMERMODE, .cnt_dir = GPT12_T3CON_T3UD_UP,
        .ext_run_en                = GPT12_T3CON_T3UDE_T3UD,
        .overflow_underflow_out_en = GPT12_T3CON_T3OE_DISABLED, .overflow_toggle_latch = 0, .timer_val = 65535,
        .intr_en                   = IFX_GPT12_INTR_EN_DISABLED, .iptr = GPT12_IPTR_T3IRPTR_IRQ0
    };
    ifx_gpt12_t3_cfg(GPT12, &t3_cfg);
    const ifx_gpt12_t6_cfg_t     t6_cfg = {
        .in_sel_t6in               = GPT12_PISEL_IST6IN_T6INA, .in_sel_t6eud = GPT12_PISEL_IST6EUD_T6EUDA,
        .mode_param                = 0,
        .mode                      = GPT12_T6CON_T6M_TIMERMODE, .cnt_dir = GPT12_T6CON_T6UD_UP,
        .ext_run_en                = GPT12_T6CON_T6UDE_T6UD,
        .overflow_underflow_out_en = GPT12_T6CON_T6OE_DISABLED, .overflow_toggle_latch = 0,
        .capture_event_clr_t6      = GPT12_T6CON_T6CLR_NOTCLEARED, .reload_from_caprel = GPT12_T6CON_T6SR_ENABLED,
        .timer_val                 = 65534, .intr_en = IFX_GPT12_INTR_EN_ENABLED, .iptr = GPT12_IPTR_T6IRPTR_IRQ0
    };
    ifx_gpt12_t6_cfg(GPT12, &t6_cfg);
    const ifx_gpt12_caprel_cfg_t caprel_cfg = {
        .in_sel_capin = GPT12_PISEL_ISCAPIN_CAPINA, .timer_val = 45535, .intr_en = IFX_GPT12_INTR_EN_DISABLED,
        .iptr         = GPT12_IPTR_CRIRPTR_IRQ0
    };
    ifx_gpt12_caprel_cfg(GPT12, &caprel_cfg);
    NVIC_SetPriority(GPT12_INP0_IRQn, 0);
    NVIC_SetPriority(GPT12_INP1_IRQn, 0);
    ifx_linuart_cfg_t            linuart_cfg = {
        .global_cfg =
        {.mode_sel       = LINUART_GLOBCFG_MODE_UART, .rxd_sel = LINUART_GLOBCFG_RXDSEL_RXDD,
         .txd_sel        = LINUART_GLOBCFG_TXDSEL_TXDB, .tx_trig_sel = LINUART_GLOBCFG_TXTRGSEL_SWTXTRIG,
         .rx_toggled_sel = LINUART_GLOBCFG_RXTGGLSEL_FALLING, .filt_dur = LINUART_GLOBCFG_FILT_ZERO,
         .suspend_sel    = LINUART_GLOBCFG_SUSPEND_OFF, .recp_en = LINUART_GLOBCTRL_RECEN_ENABLED,
         .coll_detect_en = LINUART_GLOBCTRL_COLLDETEN_DISABLED, .sw_rxd_val = LINUART_GLOBCTRL_SWRXD_DOMINANT,
         .sw_txd_val     = LINUART_GLOBCTRL_SWTXD_DOMINANT, .auto_br_en = LINUART_GLOBCTRL_ADJBREN_ENABLED,
         .brk_detect_en  = LINUART_GLOBCTRL_BRKDETEN_DISABLED, .sync_en = LINUART_GLOBCTRL_SYNCEN_DISABLED},
        .baudrate_cfg = {.pre_div = LINUART_BRCFG_PRE_ONE, .frac_div_p = 144, .frac_div_q = 1562},
        .uart_cfg     =
        {.smpl_pt            = 17, .over_smpl_rate = LINUART_UARTCFG_OSR_OSR32,
         .recp_cnt_auto_wrap = LINUART_UARTCFG_RAUTWRP_AUTOWRAPPING,
         .tx_cnt_auto_wrap   = LINUART_UARTCFG_TAUTWRP_AUTOWRAPPING, .tx_cnt_th = 0, .rx_cnt_th = 0,
         .rx_busy_gate_en    = LINUART_UARTCTRL_RBSYGTEN_DISABLED,
         .recp_seq_gate_en   = LINUART_UARTCTRL_RSEQGTEN_DISABLED,
         .rx_dom_gate_en     = LINUART_UARTCTRL_RXDOMGTEN_DISABLED,
         .trig_pending_en    = LINUART_UARTCTRL_TRGPENDEN_DISABLED},
        .lin_cfg =
        {.brk_len      = 13, .brk_delim = 1, .auto_chksum_en = LINUART_LINCFG_AUTCHKSEN_AUTO, .brk_th = 11,
         .brk_time_out = 16, .sync_deviation = 16, .chksum_typ = LINUART_LINCTRL_CHKSTYPE_ENHANCED},
        .timer_cfg =
        {.tick_sel             = LINUART_TIMCFG_TICKSEL_BITCLK, .trig_sel = LINUART_TIMCFG_TRGSEL_EOFSYNC,
         .capture0_trig_sel    = LINUART_TIMCFG_CAP0TRGSEL_EOFPID,
         .single_shot_capture0 = LINUART_TIMCFG_SSCAP0_DISABLED,
         .capture1_trig_sel    = LINUART_TIMCFG_CAP1TRGSEL_EOFPID,
         .single_shot_capture1 = LINUART_TIMCFG_SSCAP1_DISABLED, .period_val = 255,
         .timer_en             = LINUART_TIMCTRL_TIMEN_DISABLED}
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    LINUART->IEN.reg = IFX_LINUART_IEN_RESET;
    LINUART->ISC.reg = IFX_LINUART_ISC_CLEAR;
    NVIC_DisableIRQ(LINUART_INP0_IRQn);
    NVIC_DisableIRQ(LINUART_INP1_IRQn);
    NVIC_DisableIRQ(LINUART_INP2_IRQn);
    NVIC_DisableIRQ(LINUART_INP3_IRQn);
    NVIC_ClearPendingIRQ(LINUART_INP0_IRQn);
    NVIC_ClearPendingIRQ(LINUART_INP1_IRQn);
    NVIC_ClearPendingIRQ(LINUART_INP2_IRQn);
    NVIC_ClearPendingIRQ(LINUART_INP3_IRQn);
    ifx_linuart_init(LINUART, &linuart_cfg);
    const ifx_ssc_cfg_t ssc_cfg = {
        .en              = SSC_CON_EN_ENABLE, .ssc_mode = SSC_CON_MS_MASTER, .loopback = SSC_CON_LB_NORMAL,
        .auto_reset      = SSC_CON_AREN_NORESET, .baud = 3, .data_width = SSC_CON_BM_64BITS,
        .msb_first       = SSC_CON_HB_MSB,
        .po_mode         = SSC_CON_PO_LOW, .ph_mode = SSC_CON_PH_SHIFT, .slave_cs_en = SSC_CON_SLCSEN_NOCS,
        .master_cs_en    = SSC_CON_MSCSEN_NOCS, .cs_sel = SSC_CON_MSCSSEL_CS0,
        .trig_sel        = SSC_CON_MSTXENSEL_MSTXSTART,
        .master_tx_event = SSC_INSEL_TXEVSEL_INP0, .master_data = SSC_INSEL_MRSTSEL_VALUE,
        .slave_cs        = SSC_INSEL_SLCSSEL_INP0, .slave_clk = SSC_INSEL_SLCLKSEL_INP0,
        .slave_data      = SSC_INSEL_MTSRSEL_INP0, .cs_start = SSC_CSTIM_ST_7CYC, .cs_end = SSC_CSTIM_END_2CYC,
        .cs_high         = SSC_CSTIM_HIGH_3CYC, .intr_tx = SSC_IEN_TIREN_DISABLED, .intr_rx = SSC_IEN_RIREN_DISABLED,
        .intr_tx_err     = SSC_IEN_TEIREN_DISABLED, .intr_rx_err = SSC_IEN_REIREN_DISABLED,
        .intr_br_err     = SSC_IEN_BEIREN_DISABLED, .intr_ph_err = SSC_IEN_PEIREN_DISABLED
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    SSC->IEN.reg = IFX_SSC_IEN_RESET;
    SSC->ISC.reg = IFX_SSC_ISC_CLR;
    NVIC_DisableIRQ(SSC_INP0_IRQn);
    NVIC_DisableIRQ(SSC_INP1_IRQn);
    NVIC_ClearPendingIRQ(SSC_INP0_IRQn);
    NVIC_ClearPendingIRQ(SSC_INP1_IRQn);
    ifx_ssc_init(SSC, &ssc_cfg);
    NVIC_SetPriority(SSC_INP0_IRQn, 0);
    NVIC_SetPriority(SSC_INP1_IRQn, 0);
}
