/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/*****************************************************************************************
* File:  ifx_pdl_extension.h
*
* Purpose: Collects missing PDL (Peripheral Driver Library) functions not in the SDK.
*****************************************************************************************/

/* C standard library */
#include "stdbool.h"
#include "stdint.h"

/* SDK */
#include "ifx_csa.h"
#include "ifx_pdl.h"

/**
 * \brief  Gets the current configuration of CSA over current impact on BDRV fail safe status
 * \param[in]  base  Pointer to the FSU instance
 * \return     Current CSA OC impact configuration
 */
static inline ifx_fsu_ctrl_csaocen_t ifx_fsu_csa_oc_impact_get(const ifx_dev_fsu_t *const base)
{
    return (ifx_fsu_ctrl_csaocen_t)(base->CTRL.bit.CSAOCEN);
}
