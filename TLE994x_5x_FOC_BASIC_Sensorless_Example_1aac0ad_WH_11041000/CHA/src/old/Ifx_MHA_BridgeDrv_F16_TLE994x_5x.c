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
#include "Ifx_MHA_BridgeDrv_F16_TLE994x_5x.h"
#include "Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Cfg.h"

/* SDK */
#include "ifx_bdrv.h"
#include "ifx_pdl.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Mask for unveiling the overcurrent, overvoltage and undervoltage status-bits within the BDRV_STS register */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OC_OV_UV_FAULTS                                         \
        ((uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS1 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS1 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS2 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS2 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS3 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS3 | \
         (uint32_t)IFX_BDRV_EVENT_VSCP_UNDER_VOLT | (uint32_t)IFX_BDRV_EVENT_VSCP_OVER_VOLT |                  \
         (uint32_t)IFX_BDRV_EVENT_VCPH_UNDER_VOLT_VSCP)

/* Mask for unveiling the overcurrent status-bits within the BDRV_STS register */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OC_FAULT                                                \
        ((uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS1 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS1 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS2 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS2 | \
         (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_LS3 | (uint32_t)IFX_BDRV_EVENT_DRAIN_SRC_OVER_VOLT_HS3)

/* Mask for unveiling the overvoltage status-bit (VSCP) within the BDRV_STS register */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OV_FAULT (uint32_t)(IFX_BDRV_EVENT_VSCP_OVER_VOLT)

/* Mask for unveiling the undervoltage status-bits (VSCP and VCPH) within the BDRV_STS register */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_UV_FAULT \
        ((uint32_t)IFX_BDRV_EVENT_VSCP_UNDER_VOLT |             \
         (uint32_t)IFX_BDRV_EVENT_VCPH_UNDER_VOLT_VSCP)

/* *INDENT-OFF* */
/* Macros to define the component ID */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_SOURCEID  \
    ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_LIBRARYID \
    ((uint16_t)Ifx_ComponentID_LibraryID_mctrlHardwareAbstraction)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_MODULEID     (0U)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_COMPONENTID1 (1U)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_MAJOR   (0U)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_MINOR   (1U)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_PATCH   (0U)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_T       (4U)
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_REV     (0U)
/* *INDENT-ON* */
/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Read the faults from the hardware
 *
 * \return Register mask with active hardware faults
 */
static inline uint32_t Ifx_MHA_BridgeDrv_F16_TLE994x_5x_readFaults(void);

/**
 * \brief Evaluates and handles bridge driver fault for TLE994x_5x.
 */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_faultStatus(
    bool     swFaultStatus,
    uint32_t hwFaultStatus,
    uint8_t  faultConfiguration,
    bool    *faultStatusRet);

/* Checks if any fault occurred and acts accordingly */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkFaultStatus(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault);

/* Check HW faults of bridge driver */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkHwFaults(
    bool *faultOverCurrent,
    bool *faultOverVoltage,
    bool *faultUnderVoltage,
    bool  clearFault);

/* Bridge driver state machine implementation */
static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateMachine(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self);

/* Disable and enable the bridge driver */
static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionDisable(void);
static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionEnable(void);

/* Bridge driver in init state*/
static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateInit(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self);

/* Bridge driver in on state*/
static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateOn(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault);

/* Bridge driver in off state*/
static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateOff(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault);

/* Bridge driver in fault state*/
static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateFault(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault);

/* Bridge driver fault call back function.  */
void IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_OUT(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Component ID */
static const Ifx_ComponentID      Ifx_MHA_BridgeDrv_F16_TLE994x_5x_componentID = {
    .sourceID     = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_SOURCEID,
    .libraryID    = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_MODULEID,
    .componentID1 = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_MHA_BridgeDrv_F16_TLE994x_5x_componentVersion = {
    .major = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_MAJOR,
    .minor = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_MINOR,
    .patch = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_PATCH,
    .t     = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_T,
    .rev   = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_COMPONENTVERSION_REV
};
/* *INDENT-ON* */
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
/* Function to get the component ID */
void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_MHA_BridgeDrv_F16_TLE994x_5x_componentID;
}


/* Function to get the component version */
void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_MHA_BridgeDrv_F16_TLE994x_5x_componentVersion;
}


void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_execute(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    /* Execute state machine */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateMachine(self);
}


void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_init(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    /* Initialize internal parameters to 0 */
    self->p_enable                   = false;
    self->p_clearFault               = false;
    self->p_status.state             = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_init;
    self->p_status.overcurrent       = false;
    self->p_status.overvoltage       = false;
    self->p_status.undervoltage      = false;
    self->p_transitionCounter_cycles = 0u;
}


static inline uint32_t Ifx_MHA_BridgeDrv_F16_TLE994x_5x_readFaults(void)
{
    /* TODO: Improve this code to read the faults
     * Direct read access to register is done instead of using PDL interface 'ifx_bdrv_event_status_get()'
     * as several events have to be read at once:
     *  -> reading more than 1 event at the same time is not supported by the PDL interface
     *  -> performing several calls of PDL interface sequentially is not efficient */
    return BDRV->STS.reg & IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OC_OV_UV_FAULTS;
}


static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_faultStatus(
    bool     swFaultStatus,
    uint32_t hwFaultStatus,
    uint8_t  faultConfiguration,
    bool    *faultStatusRet)
{
    bool faultOccured = false;

    /* 1. check individually for Over-current */
    /* 1.1 Check if this fault is configured as ENABLED */
    if (faultConfiguration >= IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_ENABLE)
    {
        if (hwFaultStatus != 0)
        {
            /* set the fault information status bit */
            faultOccured = true;

            /* 1.2 Check if this fault is configured for REPORTING */
            if (faultConfiguration >= IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_REPORT_ONLY)
            {
#if (IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_ENABLE_FAULT_OUT == 1)

                /* report fault source ONLY the 1st time it occurs */
                if (swFaultStatus == false)
                {
                    /* report the fault through the user interface */
                    IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_OUT();
                }

#else
                (void)swFaultStatus;
#endif

                /* 1.3 Check if this fault is configured for REACTION */
                if (faultConfiguration >= IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_REPORT_REACT)
                {
                    /* set the fault status for reacting */
                    *faultStatusRet = true;
                }
            }
        }
    }

    return faultOccured;
}


/* polyspace-begin CODE-METRIC:VOCF [Justified:Low] "Language scope is rooted in complex macro construction" */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkHwFaults(
    bool *faultOverCurrent,
    bool *faultOverVoltage,
    bool *faultUnderVoltage,
    bool  clearFault)
{
    /* local copy of the BDRV_STS Register */
    /* read all status bits for OC, OV, UV from BDRV Interrupt Status register */
    uint32_t regBdrvSts = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_readFaults();

    /* boolean output fault status initialized to false */
    bool     faultStatusRet = false;

    /* Check if any fault (OC or OV or UV) occur */
    if ((regBdrvSts != 0)
        || (clearFault == true))
    {
        /* 1. check for overcurrent */
        uint32_t overcurrentStatus = (regBdrvSts & IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OC_FAULT);
        *faultOverCurrent = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_faultStatus(*faultOverCurrent,
            overcurrentStatus,
            IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_REPORT_REACT,
            &faultStatusRet);

        /* 2 check for Over-voltage */
        uint32_t overvoltageStatus = (regBdrvSts & IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OV_FAULT);
        *faultOverVoltage = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_faultStatus(*faultOverVoltage,
            overvoltageStatus,
            IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_REACTION_OVERVOLT,
            &faultStatusRet);

        /* 3 check for Under-voltage */
        uint32_t undervoltageStatus = (regBdrvSts & IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_UV_FAULT);
        *faultUnderVoltage = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_faultStatus(*faultUnderVoltage,
            undervoltageStatus,
            IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_FAULT_REACTION_UNDERVOLT,
            &faultStatusRet);
    }

    return faultStatusRet;
}


/* polyspace-end CODE-METRIC:VOCF [Justified:Low] "Language scope is rooted in complex macro construction" */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkFaultStatus(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault)
{
    /* Initialize boolean output fault status to false */
    bool faultStatusRet = false;

    /* Save status of bdrv faults in local variables */
    bool faultOverCurrent  = self->p_status.overcurrent;
    bool faultOverVoltage  = self->p_status.overvoltage;
    bool faultUnderVoltage = self->p_status.undervoltage;

    /* Check if a clear fault was requested */
    if (clearFault == true)
    {
        /* Clear all hardware faults */

        /* TODO: Improve this code to clear the faults
         * Direct write access to register is done instead of using PDL interface 'ifx_bdrv_event_status_clr()'
         * as several events have to be cleared at once:
         *  -> clearing more than 1 event at the same time is not supported by the PDL interface
         *  -> performing several calls of PDL interface sequentially is not efficient */
        BDRV->STSC.reg = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_OC_OV_UV_FAULTS;
    }

    /* Check HW faults */
    faultStatusRet = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkHwFaults(&faultOverCurrent,
        &faultOverVoltage,
        &faultUnderVoltage,
        clearFault);

    /* Update bdrv faults from local variables */
    self->p_status.overcurrent  = faultOverCurrent;
    self->p_status.overvoltage  = faultOverVoltage;
    self->p_status.undervoltage = faultUnderVoltage;

    /* return the fault status */
    return faultStatusRet;
}


static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateInit(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    /* Variable to store the next state */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_init;

    /* do Action BridgeDriver DISABLED to enable charge pump */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionDisable();

    /* do state transition to OFF when the charge pump voltage is ramped up or after a time out even bridge driver is in
     * under voltage fault */
    if (((IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_UV_FAULT & Ifx_MHA_BridgeDrv_F16_TLE994x_5x_readFaults()) == 0)
        || (self->p_transitionCounter_cycles >= IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_CFG_TRANSITION_TIME_CYCLES))
    {
        nextState                        = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off;
        self->p_transitionCounter_cycles = 0u;
    }
    else
    {
        /* Clear under voltage hardware flag */

        /* TODO: Improve this code to clear the faults
         * Direct write access to register is done instead of using PDL interface 'ifx_bdrv_event_status_clr()'
         * as several events have to be cleared at once:
         *  -> clearing more than 1 event at the same time is not supported by the PDL interface
         *  -> performing several calls of PDL interface sequentially is not efficient */
        BDRV->STSC.reg = IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_STS_UMASK_UV_FAULT;
    }

    /* Increment transition counter */
    self->p_transitionCounter_cycles = self->p_transitionCounter_cycles + 1u;

    return nextState;
}


static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateOff(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault)
{
    /* Variable to store the next state */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State nextState;

    /* Variable to store fault status of bridge driver */
    bool                                   faultStatus;

    /* Check fault status of bridge driver */
    faultStatus = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    /* check condition for T1 */
    if (faultStatus == true)
    {
        /* do state transition to FAULT */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_fault;
    }

    /* check condition for T2 */
    else if (self->p_enable == true)
    {
        /* do state transition to ON */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_on;

        /* do Action BridgeDriver ENABLED */
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionEnable();
    }
    else
    {
        /* stay in OFF state */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off;
    }

    return nextState;
}


static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateOn(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault)
{
    /* Variable to store the next state */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State nextState;

    /* Variable to store fault status of bridge driver */
    bool                                   faultStatus;

    /* Check fault status of bridge driver */
    faultStatus = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    /* check condition for T2 */
    if (faultStatus == true)
    {
        /* do state transition to FAULT */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_fault;
    }

    /* check condition for T1 */
    else if (self->p_enable == false)
    {
        /* do state transition to OFF */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off;

        /* do Action BridgeDriver DISABLED */
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionDisable();
    }
    else
    {
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_on;
    }

    return nextState;
}


static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateFault(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self,
    bool                              clearFault)
{
    /* Variable to store the next state */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State nextState;

    /* Variable to store fault status of bridge driver */
    bool                                   faultStatus;

    /* Check fault status of bridge driver */
    faultStatus = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    /* check condition for T1 */
    if ((self->p_enable == true)
        && (faultStatus == false)
        && (clearFault == true))
    {
        /* do state transition to ON */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_on;

        /* do Action BridgeDriver ENABLED */
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionEnable();
    }
    else if ((self->p_enable == false)
             && (faultStatus == false)
             && (clearFault == true))
    {
        /* do state transition to OFF */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off;

        /* do Action BridgeDriver DISABLED */
        Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionDisable();
    }
    else
    {
        /* stay in FAULT */
        nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_fault;
    }

    return nextState;
}


static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateMachine(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    /* Variable to store the previous state */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State previousState = self->p_status.state;

    /* Variable to store the next state */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State nextState;

    /* Variable to store clear fault */
    bool                                   clearFault = self->p_clearFault;

    switch (previousState)
    {
        /* Bridge driver is in init state*/
        case Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_init:
            nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateInit(self);
            break;

        /* Bridge driver is in off state*/
        case Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off:
            nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateOff(self, clearFault);
            break;

        /* Bridge driver is in on state*/
        case Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_on:
            nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateOn(self, clearFault);
            break;

        /* If bridge driver is in fault state*/
        case Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_fault:
            nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_stateFault(self, clearFault);
            break;

        /* do default transition to init */
        default:
            nextState = Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_init;
            break;
    }

    /* Update state and reset clear fault */
    self->p_status.state = nextState;

    if (clearFault == true)
    {
        self->p_clearFault = false;
    }
}


static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionDisable(void)
{
    ifx_bdrv_dis(BDRV);
}


static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_actionEnable(void)
{
    ifx_bdrv_en(BDRV);
}
