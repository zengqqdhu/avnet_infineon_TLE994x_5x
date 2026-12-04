/*******************************************************************************
 * File Name: ifxcfg_system.c
 *
 * Description:
 * System configuration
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

#include "ifxcfg_system.h"


__STATIC_INLINE void init_ifxcfg_pmu(void);

__STATIC_INLINE void init_ifxcfg_scu(void);


__STATIC_INLINE void init_ifxcfg_pmu(void)
{
    const ifx_pmu_cfg_t pmu_cfg =
    {
        .wakefiltctrl.bit.IO       = PMU_WAKEFILTCTRL_IO_FILT_0,
        .iowakectrl0.bit.RI        = PMU_IOWAKECTRL_RI_DISABLED,
        .iowakectrl0.bit.FA        = PMU_IOWAKECTRL_FA_ENABLED,
        .iowakectrl0.bit.INP       = PMU_IOWAKECTRL_INP_IOWAKE5,
        .wakectrl.bit.EXT0         = PMU_WAKECTRL_EXT_DISABLED,
        .wakectrl.bit.IO0          = PMU_WAKECTRL_IO_DISABLED,
        .wakectrl.bit.VDD5VOV      = PMU_WAKECTRL_VDD5VOV_DISABLED,
        .wakectrl.bit.VDD1V5OV     = PMU_WAKECTRL_VDD1V5OV_DISABLED,
        .sysclkmonctrl.bit.EN      = PMU_SYSCLKMONCTRL_EN_DISABLED,
        .sysclkmonctrl.bit.CMPLO   = PMU_SYSCLKMONCTRL_CMPLO_CMPLO_60,
        .sysclkmonctrl.bit.CMPUP   = PMU_SYSCLKMONCTRL_CMPUP_CMPUP_166,
        .intr_cfg.vdd5v_ov         = false,
        .intr_cfg.vdd1v5_ov        = false,
        .intr_cfg.vdd1v5_nvm_ov    = false,
        .rstctrl.reg               = PMU_RSTCTRL_TFB_TFB_7,
        .rstcfg.reg                = PMU_RSTCFG_RSTPINEN_DISABLED,
        .iowakectrl0.bit.CYC       = PMU_IOWAKECTRL_CYC_DISABLED,
        .iowakectrl1.bit.RI        = PMU_IOWAKECTRL_RI_DISABLED,
        .iowakectrl1.bit.FA        = PMU_IOWAKECTRL_FA_DISABLED,
        .iowakectrl1.bit.INP       = PMU_IOWAKECTRL_INP_IOWAKE6,
        .iowakectrl1.bit.CYC       = PMU_IOWAKECTRL_CYC_DISABLED,
        .wakectrl.bit.IO1          = PMU_WAKECTRL_IO_DISABLED,
        .wakectrl.bit.MON0         = PMU_WAKECTRL_MON_DISABLED,
        .wakefiltctrl.bit.MON      = PMU_WAKEFILTCTRL_MON_FILT_0,
        .wakectrl.bit.VDD5VUVWARN  = PMU_WAKECTRL_VDD5VUVWARN_DISABLED,
        .cycctrl.bit.MODE          = PMU_CYCCTRL_MODE_CYCLIC_WAKE,
        .cycctrl.bit.CYCONTIME     = PMU_CYCCTRL_CYCONTIME_ON_0,
        .cycctrl.bit.CYCWAKEM03    = PMU_CYCCTRL_CYCWAKEM03_MANT_8,
        .cycctrl.bit.CYCWAKEE01    = PMU_CYCCTRL_CYCWAKEE01_EXP_3,
        .vsnsctrl.bit.ON           = PMU_VSNSCTRL_ON_DISABLED,
        .vsnsctrl.bit.CYCEN        = PMU_VSNSCTRL_CYCEN_DISABLED,
        .intr_cfg.vdd5v_uvwarn     = false,
        .intr_cfg.vdd5v_ilim       = false,
        .intr_cfg.vdd5v_snsilim    = false
    };

    /* Disable peripheral interrupts first to prevent
    * new requests after NVIC disable and pending clear.*/
    PMU->VDD5VIEN.reg = IFX_PMU_VDD5VIEN_RESET;
    PMU->VDD1V5IEN.reg = IFX_PMU_VDD1V5IEN_RESET;
    PMU->VDD1V5NVMIEN.reg = IFX_PMU_VDD1V5NVMIEN_RESET;
    PMU->VDD5VISC.reg = IFX_PMU_VDD5VISC_CLR;
    PMU->VDD1V5ISC.reg = IFX_PMU_VDD1V5ISC_CLR;
    PMU->VDD1V5NVMISC.reg = IFX_PMU_VDD1V5NVMISC_CLR;
    NVIC_DisableIRQ(PMU_INP0_IRQn);
    NVIC_ClearPendingIRQ(PMU_INP0_IRQn);

    ifx_pmu_init(PMU, &pmu_cfg);

    NVIC_SetPriority(PMU_INP0_IRQn, 0);
}

__STATIC_INLINE void init_ifxcfg_scu(void)
{
    const ifx_scu_cfg_t scu_cfg =
    {
        .sys0.clk_sel   = SCU_CLKSEL_SYS0_CLKSRC0,
        .clkout.sel     = SCU_CLKSEL_CLKOUT_CLKSRC0,
        .clkout.en      = SCU_CLKEN_CLKOUT_DISABLED,
        .clkout.div     = SCU_CLKCTRL_CLKOUTDIV_DIV1,
        .clkout.div2    = SCU_CLKCTRL_CLKOUTDIV2_DIV1,
        .cpu_clk_div    = SCU_CLKCTRL_CPUDIV_DIV1,
        .filt_clk_div   = SCU_CLKCTRL_FILTDIV_DIV20,
        .systck_div     = SCU_SYSTCKCTRL_SYSTCKDIV_1,
        .nmi_en         = SCU_NMIEN_NVMCLKRATIO_DISABLED,
        .ram_bist_en    = SCU_RAMBISTCFG_EN_DISABLED,
        .osc.bit.PDIV   = OSC_FCLKDIV_PDIV_PDIV1,
        .osc.bit.QDIV   = OSC_FCLKDIV_QDIV_QDIV1,
        .osc.bit.EN     = OSC_FCLKDIV_EN_DISABLED,
    };

    ifx_cpudiv_set(scu_cfg.cpu_clk_div);
    ifx_scu_init(SCU, OSC, &scu_cfg);
}
void init_ifxcfg_system(void)
{
    init_ifxcfg_pmu();
    init_ifxcfg_scu();
    SystemCoreClockUpdate();
}
