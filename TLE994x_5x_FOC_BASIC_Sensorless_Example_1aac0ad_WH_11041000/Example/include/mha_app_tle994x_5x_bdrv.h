/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */
/**
 * \file mha_app_tle994x_5x_bdrv.h
 * \brief ToDo
 */

#ifndef MHA_APP_TLE994x_5x_BDRV_H
#define MHA_APP_TLE994x_5x_BDRV_H

#include "stdbool.h"

/**
 * \brief Checks if an BDRV OC Error is active
 */
extern bool mha_app_tle994x_5x_bdrv_isOcErrorActive(void);

/**
 * \brief Checks if an BDRV OV Error is active
 */
extern bool mha_app_tle994x_5x_bdrv_isOvErrorActive(void);

/**
 * \brief Checks if an BDRV UV Error is active
 */
extern bool mha_app_tle994x_5x_bdrv_isUvErrorActive(void);

/**
 * \brief Resets all errors of the BDRV
 */
extern void mha_app_tle994x_5x_bdrv_resetErrors(void);

#endif /* MHA_APP_TLE994x_5x_BDRV_H */
