/*******************************************************************************
 * File Name: ifxcfg_pins.c
 *
 * Description:
 * Pin configuration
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

#include "ifxcfg_pins.h"

void init_ifxcfg_pins(void)
{
    /* Disable peripheral interrupts first to prevent
     * new requests after NVIC disable and pending clear.*/
    GPIO->IEN.reg = IFX_GPIO_IEN_RESET;
    GPIO->ISC.reg = IFX_GPIO_ISC_CLR;
    NVIC_DisableIRQ(GPIO_INP0_IRQn);
    NVIC_DisableIRQ(GPIO_INP1_IRQn);
    NVIC_DisableIRQ(GPIO_INP2_IRQn);
    NVIC_DisableIRQ(GPIO_INP3_IRQn);
    NVIC_ClearPendingIRQ(GPIO_INP0_IRQn);
    NVIC_ClearPendingIRQ(GPIO_INP1_IRQn);
    NVIC_ClearPendingIRQ(GPIO_INP2_IRQn);
    NVIC_ClearPendingIRQ(GPIO_INP3_IRQn);
     
    NVIC_SetPriority(GPIO_INP0_IRQn, 0);    
    NVIC_SetPriority(GPIO_INP1_IRQn, 0);    
    NVIC_SetPriority(GPIO_INP2_IRQn, 0);    
    NVIC_SetPriority(GPIO_INP3_IRQn, 0);    
    
    const ifx_gpio_pin_cfg_t gpio_pin1_cfg =
    {
        .drv_cfg =
        {
           .bit =
           {
               .OD   = GPIO_DRVCFG_OD_PP,
               .PD   = GPIO_DRVCFG_PD_SPEED0,
               .DIR  = GPIO_DRVCFG_DIR_OUT,
               .MODE = ioss_0_pin_1_OUTPUT,
               .PLU  = GPIO_DRVCFG_PLU_PULL_UP_DISABLED,
               .PLD  = GPIO_DRVCFG_PLD_PULL_DOWN_DISABLED
           }
        },
        .intr_trig = IFX_GPIO_PIN_INTR_TRIG_RE,
        .intr_en = GPIO_IEN_IEN_DISABLED
    };
    ifx_gpio_pin_init(GPIO, 1, &gpio_pin1_cfg);

    const ifx_gpio_pin_cfg_t gpio_pin2_cfg =
    {
        .drv_cfg =
        {
           .bit =
           {
               .OD   = GPIO_DRVCFG_OD_PP,
               .PD   = GPIO_DRVCFG_PD_SPEED0,
               .DIR  = GPIO_DRVCFG_DIR_OUT,
               .MODE = ioss_0_pin_2_OUTPUT,
               .PLU  = GPIO_DRVCFG_PLU_PULL_UP_DISABLED,
               .PLD  = GPIO_DRVCFG_PLD_PULL_DOWN_DISABLED
           }
        },
        .intr_trig = IFX_GPIO_PIN_INTR_TRIG_RE,
        .intr_en = GPIO_IEN_IEN_DISABLED
    };
    ifx_gpio_pin_init(GPIO, 2, &gpio_pin2_cfg);

    const ifx_gpio_pin_cfg_t gpio_pin3_cfg =
    {
        .drv_cfg =
        {
           .bit =
           {
               .OD   = GPIO_DRVCFG_OD_PP,
               .PD   = GPIO_DRVCFG_PD_SPEED0,
               .DIR  = GPIO_DRVCFG_DIR_OUT,
               .MODE = ioss_0_pin_3_OUTPUT,
               .PLU  = GPIO_DRVCFG_PLU_PULL_UP_DISABLED,
               .PLD  = GPIO_DRVCFG_PLD_PULL_DOWN_DISABLED
           }
        },
        .intr_trig = IFX_GPIO_PIN_INTR_TRIG_RE,
        .intr_en = GPIO_IEN_IEN_DISABLED
    };
    ifx_gpio_pin_init(GPIO, 3, &gpio_pin3_cfg);

    const ifx_gpio_pin_cfg_t gpio_pin4_cfg =
    {
        .drv_cfg =
        {
           .bit =
           {
               .OD   = GPIO_DRVCFG_OD_PP,
               .PD   = GPIO_DRVCFG_PD_SPEED0,
               .DIR  = GPIO_DRVCFG_DIR_OUT,
               .MODE = GPIO_DRVCFG_MODE_GPIO,
               .PLU  = GPIO_DRVCFG_PLU_PULL_UP_DISABLED,
               .PLD  = GPIO_DRVCFG_PLD_PULL_DOWN_DISABLED
           }
        },
        .intr_trig = IFX_GPIO_PIN_INTR_TRIG_RE,
        .intr_en = GPIO_IEN_IEN_DISABLED
    };
    ifx_gpio_pin_init(GPIO, 4, &gpio_pin4_cfg);

    const ifx_gpio_pin_cfg_t gpio_pin6_cfg =
    {
        .drv_cfg =
        {
           .bit =
           {
               .OD   = GPIO_DRVCFG_OD_PP,
               .PD   = GPIO_DRVCFG_PD_SPEED0,
               .DIR  = GPIO_DRVCFG_DIR_IN,
               .MODE = GPIO_DRVCFG_MODE_GPIO,
               .PLU  = GPIO_DRVCFG_PLU_PULL_UP_DISABLED,
               .PLD  = GPIO_DRVCFG_PLD_PULL_DOWN_DISABLED
           }
        },
        .intr_trig = IFX_GPIO_PIN_INTR_TRIG_RE,
        .intr_en = GPIO_IEN_IEN_DISABLED
    };
    ifx_gpio_pin_init(GPIO, 6, &gpio_pin6_cfg);

    const ifx_gpio_pin_cfg_t gpio_pin7_cfg =
    {
        .drv_cfg =
        {
           .bit =
           {
               .OD   = GPIO_DRVCFG_OD_PP,
               .PD   = GPIO_DRVCFG_PD_SPEED0,
               .DIR  = GPIO_DRVCFG_DIR_IN,
               .MODE = GPIO_DRVCFG_MODE_GPIO,
               .PLU  = GPIO_DRVCFG_PLU_PULL_UP_DISABLED,
               .PLD  = GPIO_DRVCFG_PLD_PULL_DOWN_DISABLED
           }
        },
        .intr_trig = IFX_GPIO_PIN_INTR_TRIG_RE,
        .intr_en = GPIO_IEN_IEN_DISABLED
    };
    ifx_gpio_pin_init(GPIO, 7, &gpio_pin7_cfg);

}
