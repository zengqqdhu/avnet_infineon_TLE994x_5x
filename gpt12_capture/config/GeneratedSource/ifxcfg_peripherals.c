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

extern void gpt12_timer5_handler(void);
extern void gpt12_caprel_handler(void);
void GPT12_0_Handler(void)
{
    if (ifx_gpt12_intr_t5_is_pending(GPT12, IFX_GPT12_INTR_NODE_PTR_0))
    {
        gpt12_timer5_handler();
        ifx_gpt12_intr_status_clr(GPT12, IFX_GPT12_INTR_TIMER_T5);
    }  
    if (ifx_gpt12_intr_caprel_is_pending(GPT12, IFX_GPT12_INTR_NODE_PTR_0))
    {
        gpt12_caprel_handler();
        ifx_gpt12_intr_status_clr(GPT12, IFX_GPT12_INTR_TIMER_CAPREL);
    }
}
void init_ifxcfg_peripherals(void)
{
    /* Peripheral blocks enabled in Device Configurator are initialized here. */

    
    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    GPT12->IEN.reg = IFX_GPT12_IEN_RESET;
    GPT12->ISC.reg = IFX_GPT12_ISC_CLR;
    NVIC_DisableIRQ(GPT12_INP0_IRQn);
    NVIC_DisableIRQ(GPT12_INP1_IRQn);
    NVIC_ClearPendingIRQ(GPT12_INP0_IRQn);
    NVIC_ClearPendingIRQ(GPT12_INP1_IRQn);
    
    const ifx_gpt12_cfg_t gpt12_cfg =
    {
       .gpt1_prescaler            = GPT12_T3CON_BPS1_8,
       .gpt2_prescaler            = GPT12_T6CON_BPS2_4,
    };
    
    ifx_gpt12_init(GPT12, &gpt12_cfg);
    
    const ifx_gpt12_t3_cfg_t t3_cfg =
    {
       .in_sel_t3in               = GPT12_PISEL_IST3IN_T3INA,
       .in_sel_t3eud              = GPT12_PISEL_IST3EUD_T3EUDA,
       .mode_param                = 0,
       .mode                      = GPT12_T3CON_T3M_TIMERMODE,
       .cnt_dir                   = GPT12_T3CON_T3UD_UP,
       .ext_run_en                = GPT12_T3CON_T3UDE_T3UD,
       .overflow_underflow_out_en = GPT12_T3CON_T3OE_DISABLED,
       .overflow_toggle_latch     = 1,
       .timer_val                 = 65535,
       .intr_en                   = IFX_GPT12_INTR_EN_DISABLED,
       .iptr                      = GPT12_IPTR_T3IRPTR_IRQ0
    };

    ifx_gpt12_t3_cfg(GPT12, &t3_cfg);

    const ifx_gpt12_t5_cfg_t t5_cfg =
    {
       .in_sel_t5in               = GPT12_PISEL_IST5IN_T5INA,
       .in_sel_t5eud              = GPT12_PISEL_IST5EUD_T5EUDA,
       .mode_param                = 0,
       .mode                      = GPT12_T5CON_T5M_TIMERMODE,
       .cnt_dir                   = GPT12_T5CON_T5UD_UP,
       .ext_run_en                = GPT12_T5CON_T5UDE_T5UD,
       .remote_ctrl               = GPT12_T5CON_T5RC_T5R,
       .capture_trig_from_t3      = GPT12_T5CON_CT3_T3IN,
       .capture_event_for_caprel  = GPT12_T5CON_CI_ANY,
       .capture_event_clr_t5      = GPT12_T5CON_T5CLR_CLEARED,
       .capture_to_caprel         = GPT12_T5CON_T5SC_ENABLED,
       .timer_val                 = 65535,
       .intr_en                   = IFX_GPT12_INTR_EN_ENABLED,
       .iptr                      = GPT12_IPTR_T5IRPTR_IRQ0
    };

    ifx_gpt12_t5_cfg(GPT12, &t5_cfg);

    const ifx_gpt12_t6_cfg_t t6_cfg =
    {
       .in_sel_t6in               = GPT12_PISEL_IST6IN_T6INA,
       .in_sel_t6eud              = GPT12_PISEL_IST6EUD_T6EUDA,
       .mode_param                = 0,
       .mode                      = GPT12_T6CON_T6M_TIMERMODE,
       .cnt_dir                   = GPT12_T6CON_T6UD_UP,
       .ext_run_en                = GPT12_T6CON_T6UDE_T6UD,
       .overflow_underflow_out_en = GPT12_T6CON_T6OE_T6OUT,
       .overflow_toggle_latch     = 0,
       .capture_event_clr_t6      = GPT12_T6CON_T6CLR_NOTCLEARED,
       .reload_from_caprel        = GPT12_T6CON_T6SR_DISABLED,
       .timer_val                 = 65535,
       .intr_en                   = IFX_GPT12_INTR_EN_DISABLED,
       .iptr                      = GPT12_IPTR_T6IRPTR_IRQ0
    };

    ifx_gpt12_t6_cfg(GPT12, &t6_cfg);

    const ifx_gpt12_caprel_cfg_t caprel_cfg =
    {
       .in_sel_capin              = GPT12_PISEL_ISCAPIN_CAPINA,
       .timer_val                 = 63535,
       .intr_en                   = IFX_GPT12_INTR_EN_ENABLED,
       .iptr                      = GPT12_IPTR_CRIRPTR_IRQ0
    };

    ifx_gpt12_caprel_cfg(GPT12, &caprel_cfg);

    NVIC_SetPriority(GPT12_INP0_IRQn, 3);
    NVIC_EnableIRQ(GPT12_INP0_IRQn);
    NVIC_SetPriority(GPT12_INP1_IRQn, 0);
    
    ifx_lintrx_cfg_t lintrx_cfg =
    {
        .txd_input_selection    = LINTRX_CTRL_TXDSEL_TXDA,
        .lin_bus_slope          = LINTRX_CTRL_SLOPE_NORMAL,
        .txd_timout_monitoring  = false,
        .suspend_monitoring     = false,
    };

    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    LINTRX->IEN.reg = IFX_LINTRX_IEN_RESET;
    LINTRX->ISC.reg = IFX_LINTRX_ISC_CLR;
    NVIC_DisableIRQ(LINTRX_INP0_IRQn);
    NVIC_ClearPendingIRQ(LINTRX_INP0_IRQn);
    
    ifx_lintrx_init(LINTRX, &lintrx_cfg);
    
}
