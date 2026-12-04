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
#include "mha_app_tle994x_5x_ccu7.h"
#include "stdint.h"
#include "ifx_ccu7.h"
#include "Ifx_MHA_PatternGen_F16_TLE994x_5x_Cfg.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* CCU7 fault reaction on trap */
#define MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_DISABLE      (0)
#define MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_ENABLE       (1)
#define MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_REPORT_ONLY  (2) //TODO: not implemented
#define MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_REPORT_REACT (3) //TODO: not implemented
#define MHA_APP_TLE994X_5X_CCU7_CFG_FAULT_REACTION_TRAP     (IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_FAULT_REACTION_TRAP)

/* Trap control register */
#define MHA_APP_TLE994X_5X_CCU7_ENABLE_TRAP_ALL_SIGNALS     (0x3F)

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/

/**
 * \brief Set the CCU7 Trap Control register according to the param fault reaction
 *
 * This function enables trap generation for all fault configurations, except for DISABLE, and sets the CCU7 Trap
 * Control register based on the specified fault reaction. If the fault reaction is set to REPORT_REACT, a low input at
 * the trap pin (CTRAP) level will cause all used CCU7 channels to enter their passive states. In case of REPORT_REACT,
 * the trap fault must be cleared by software.
 *
 * \param faultReaction A value of IFX_MHA_PATTERNGEN_F16_TLE994X_5X_FAULT_REACTION_*
 */
static void mha_app_tle994x_5x_ccu7_setFaultReactionOnTrap(uint8_t faultReaction);

/**
 * \brief Enable Trap Pin
 *
 * NOTE: This function is a takeover from TLE989x's SDK v1.1.0
 */
static void mha_app_tle994x_5x_ccu7_enTrapPin(void);

/**
 * \brief Disable Trap Pin
 *
 * NOTE: This function is a takeover from TLE989x's SDK v1.1.0
 */
static void mha_app_tle994x_5x_ccu7_disTrapPin(void);

/**
 * \brief Enable Trap Control for all signals (CC70/1/2, COUT70/1/2)
 *
 * NOTE: This function is a takeover from TLE989x's SDK v1.1.0
 */
static void mha_app_tle994x_5x_ccu7_enTrap(void);

/**
 * \brief Disable Trap Control
 *
 * NOTE: This function is a takeover from TLE989x's SDK v1.1.0
 */
static void mha_app_tle994x_5x_ccu7_disTrap(void);

/**
 * \brief Get Trap Interrupt Status
 *
 * NOTE: This function is a takeover from TLE989x's SDK v1.1.0
 */
static bool mha_app_tle994x_5x_ccu7_getTrapIntSts(void);

/**
 * \brief Clear Trap Flag
 *
 * NOTE: This function is a takeover from TLE989x's SDK v1.1.0
 */
static void mha_app_tle994x_5x_ccu7_clrTrapIntSts(void);

/**
 * \brief Configure the trap control of CCU7 to automatic mode
 *
 * Automatic mode means that the trap fault is automatically cleared by HW, if the trap input condition is no longer
 * valid.
 */
static void mha_app_tle994x_5x_ccu7_setTrapAutomaticMode(void);

/**
 * \brief Configure the trap control of CCU7 to manual mode
 *
 * Manual mode means that the trap fault stays active even after the trap input condition is no longer valid. It has to
 * be cleared by SW.
 */
static void mha_app_tle994x_5x_ccu7_setTrapManualMode(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void mha_app_tle994x_5x_ccu7_init(void)
{
    mha_app_tle994x_5x_ccu7_setFaultReactionOnTrap(MHA_APP_TLE994X_5X_CCU7_CFG_FAULT_REACTION_TRAP);
}


bool mha_app_tle994x_5x_ccu7_isTrapErrorActive(void)
{
    bool trapErrorActive = false;

#if MHA_APP_TLE994X_5X_CCU7_CFG_FAULT_REACTION_TRAP >= MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_ENABLE
    trapErrorActive = mha_app_tle994x_5x_ccu7_getTrapIntSts();
#endif

    return trapErrorActive;
}


void mha_app_tle994x_5x_ccu7_resetTrapError(void)
{
    mha_app_tle994x_5x_ccu7_clrTrapIntSts();
}


void mha_app_tle994x_5x_ccu7_setIdleFlag(void)
{
    /* Note: Cast required to meet MISRA 10.3 */
    CCU7->ISS.bit.SIDLE = (uint8_t)CCU7_ISS_SIDLE_SET;
}


void mha_app_tle994x_5x_ccu7_resetIdleFlag(void)
{
    /* Note: Cast required to meet MISRA 10.3 */
    CCU7->ISR.bit.RIDLE = (uint8_t)CCU7_ISR_RIDLE_CLEARED;
}


static void mha_app_tle994x_5x_ccu7_setFaultReactionOnTrap(uint8_t faultReaction)
{
    switch (faultReaction)
    {
        case MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_DISABLE:
            mha_app_tle994x_5x_ccu7_disTrapPin();
            mha_app_tle994x_5x_ccu7_disTrap();
            mha_app_tle994x_5x_ccu7_setTrapAutomaticMode();
            break;

        case MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_ENABLE:
            mha_app_tle994x_5x_ccu7_enTrapPin();
            mha_app_tle994x_5x_ccu7_disTrap();
            mha_app_tle994x_5x_ccu7_setTrapAutomaticMode();
            break;

        case MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_REPORT_ONLY:
            mha_app_tle994x_5x_ccu7_enTrapPin();
            mha_app_tle994x_5x_ccu7_disTrap();
            mha_app_tle994x_5x_ccu7_setTrapAutomaticMode();
            break;

        /* Default fault reaction is MHA_APP_TLE994X_5X_CCU7_FAULT_REACTION_REPORT_REACT */
        default:
            mha_app_tle994x_5x_ccu7_enTrapPin();
            mha_app_tle994x_5x_ccu7_enTrap();
            mha_app_tle994x_5x_ccu7_setTrapManualMode();
            break;
    }
}


static void mha_app_tle994x_5x_ccu7_enTrapPin(void)
{
    CCU7->TRPCTR.bit.TRPPEN = (uint8_t)CCU7_TRPCTR_TRPPEN_TRUE;

    /* NOTE:
     * PDL function ifx_ccu7_trap_cfg_set()
     * is not used by intention as it writes the complete register. */
}


static void mha_app_tle994x_5x_ccu7_disTrapPin(void)
{
    CCU7->TRPCTR.bit.TRPPEN = (uint8_t)CCU7_TRPCTR_TRPPEN_FALSE;

    /* NOTE:
     * PDL function ifx_ccu7_trap_cfg_set()
     * is not used as it writes the complete register. */
}


static void mha_app_tle994x_5x_ccu7_enTrap(void)
{
    CCU7->TRPCTR.bit.TRPEN = (uint8_t)MHA_APP_TLE994X_5X_CCU7_ENABLE_TRAP_ALL_SIGNALS;

    /* NOTE:
     * PDL function ifx_ccu7_trap_cfg_set()
     * is not used as it writes the complete register and also effects other registers. */
}


static void mha_app_tle994x_5x_ccu7_disTrap(void)
{
    CCU7->TRPCTR.bit.TRPEN = 0u;

    /* NOTE:
     * PDL function ifx_ccu7_trap_cfg_set()
     * is not used as it writes the complete register and also effects other registers. */
}


static bool mha_app_tle994x_5x_ccu7_getTrapIntSts(void)
{
    return (bool)CCU7->IS.bit.TRPS;
}


static void mha_app_tle994x_5x_ccu7_clrTrapIntSts(void)
{
    CCU7->ISR.bit.RTRPF = 1u;

    /* NOTE:
     * PDL function ifx_ccu7_intr_status_clr()
     * is not used as it writes the complete register and also effects other registers. */
}


static void mha_app_tle994x_5x_ccu7_setTrapAutomaticMode(void)
{
    CCU7->TRPCTR.bit.TRPM2 = 0U;

    /* NOTE:
     * PDL function ifx_ccu7_trap_cfg_set()
     * is not used as it writes the complete register and also effects other registers. */
}


static void mha_app_tle994x_5x_ccu7_setTrapManualMode(void)
{
    CCU7->TRPCTR.bit.TRPM2 = 1U;

    /* NOTE:
     * PDL function ifx_ccu7_trap_cfg_set()
     * is not used as it writes the complete register and also effects other registers. */
}
