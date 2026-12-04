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
 * \file mha_app_tle994x_5x_ccu7.h
 * \brief ToDo
 */

#ifndef MHA_APP_TLE994x_5x_CCU7_H
#define MHA_APP_TLE994x_5x_CCU7_H

#include "stdbool.h"

/**
 * \brief Initialize the application specific CCU7 functionality
 */
extern void mha_app_tle994x_5x_ccu7_init(void);

/**
 * \brief Checks if an CCU7 Trap Error is active
 */
extern bool mha_app_tle994x_5x_ccu7_isTrapErrorActive(void);

/**
 * \brief Resets the CCU7 Trap Error
 */
extern void mha_app_tle994x_5x_ccu7_resetTrapError(void);

/**
 * \brief Sets the idle flag, in order to disable the PWM outputs.
 */
extern void mha_app_tle994x_5x_ccu7_setIdleFlag(void);

/**
 * \brief Resets the idle flag, in order to return from the idle mode to the normal operation.
 */
extern void mha_app_tle994x_5x_ccu7_resetIdleFlag(void);

#endif /* MHA_APP_TLE994x_5x_CCU7_H */
