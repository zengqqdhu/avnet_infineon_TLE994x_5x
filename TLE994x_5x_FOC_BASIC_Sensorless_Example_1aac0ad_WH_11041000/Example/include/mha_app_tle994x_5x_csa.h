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
 * \file mha_app_tle994x_5x_csa.h
 * \brief ToDo
 */

#ifndef MHA_APP_TLE994x_5x_CSA_H
#define MHA_APP_TLE994x_5x_CSA_H

#include "stdbool.h"

/**
 * \brief Checks if an CSA OC Error is active
 */
extern bool mha_app_tle994x_5x_csa_isOcErrorActive(void);

/**
 * \brief Resets CSA OC Error
 */
extern void mha_app_tle994x_5x_csa_resetOcError(void);

/**
 * \brief Resets CSA OC Error flags after BIST execution
 */
extern void mha_app_tle994x_5x_csa_resetOcErrorAfterBist(void);

/**
 * \brief Checks if an CSA BIST Error is active
 */
extern bool mha_app_tle994x_5x_csa_isBistErrorActive(void);

/**
 * \brief Executes the CSA BIST
 */
extern bool mha_app_tle994x_5x_csa_executeBist(void);

#endif /* MHA_APP_TLE994x_5x_CSA_H */
