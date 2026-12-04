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
 * \file Ifx_MHA_BridgeDrv_F16_TLE994x_5x.h
 * \brief A specialized bridge driver module for the TLE994x_5x devices.
 */

#ifndef IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_H
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_H
#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "ifx_bdrv.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * Macro for fault reaction when fault source is disabled
 */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_DISABLE      (0)

/**
 * Macro for fault reaction when fault source is enabled
 */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_ENABLE       (1)

/**
 * Macro for fault reaction when fault source is report only
 */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_REPORT_ONLY  (2)

/**
 * Macro for fault reaction when fault source is report and react
 */
#define IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_FAULT_REACTION_REPORT_REACT (3)

/**
 * Bridge driver state options
 */
typedef enum Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State
{
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_init  = 0, /**<Bridge driver is initializing. Drivers are powered off at the
                                                       * end of initialization.*/
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_off   = 1, /**<Bridge driver is disabled. Drivers are powered off.*/
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_on    = 2, /**<Bridge driver is enabled. Drivers are controlled by external
                                                       * input.*/
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_fault = 3, /**<Bridge Driver is in fault. Drivers are in the state configured
                                                       * by faultOutputBehavior.*/
} Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State;

/**
 * Status of the bridge driver, containing the bit coded errors and the state machine state
 */
typedef struct Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status
{
    /**
     * State of the bridge driver
     */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State state;

    /**
     * Overcurrent status flag
     * This flag is set to true if overcurrent has been detected in any of the drain-source, low-side or high-side
     * MOSFETs. For reference, the relevant bits in the BDRV STS register are as follows:
     * <ul>
     * <li>bit 0 (VDSOVLS1): External low-side 1 MOSFET overcurrent status</li>
     * <li>bit 1 (VDSOVHS1): External high-side 1 MOSFET overcurrent status</li>
     * <li>bit 2 (VDSOVLS2): External low-side 2 MOSFET overcurrent status</li>
     * <li>bit 3 (VDSOVHS2): External high-side 2 MOSFET overcurrent status</li>
     * <li>bit 4 (VDSOVLS3): External low-side 3 MOSFET overcurrent status</li>
     * <li>bit 5 (VDSOVHS3): External high-side 3 MOSFET overcurrent status</li>
     * </ul>
     */
    bool overcurrent;

    /**
     * \brief Overvoltage status flag.
     *
     * This flag is set to true, if the following bit in register BDRV_STS is set:
     * <ul>
     * <li>bit 10 (VSCPOV): VSCP overvoltage status </li>
     * </ul>
     */
    bool overvoltage;

    /**
     * \brief Undervoltage status flag.
     *
     * This flag is set to true, if any of the following bits in register BDRV_STS is set:
     * <ul>
     * <li>bit 9 (VSCPUV): VSCP undervoltage status</li>
     * <li>bit 11 (VCPHUV): VCPH undervotlage vs VSCP status </li>
     * </ul>
     */
    bool undervoltage;
} Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MHA_BridgeDrv_F16_TLE994x_5x
{
    /**
     * State machine enable setting
     */
    bool p_enable;

    /**
     * State machine fault clear setting
     */
    bool p_clearFault;

    /**
     * Status of the bridge driver, containing the bit coded errors and the state machine state.
     */
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status p_status;

    /**
     * Transition counter in number of cycles.
     */
    uint16_t p_transitionCounter_cycles;
} Ifx_MHA_BridgeDrv_F16_TLE994x_5x;

/**
 *  \brief Returns the component ID
 *
 *  \param [out] componentID Pointer to a pointer to store the address of the component ID
 */
void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Returns the component version
 *
 *  \param [out] componentVersion Pointer to a pointer to store the address of the component version
 */
void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getVersion(const Ifx_ComponentVersion **componentVersion);

/**
 *  \brief Initializes the bridge driver to the default settings.
 *
 *  The peripheral initialization should be done by the user before calling this
 *  function.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_init(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self);

/**
 *  \brief Handles the state machine, as described by the available state-diagram,
 *  and the faults, as specified per configuration.
 *
 *  Inputs of this API:
 *  <ul>
 *  <li>HW faults, that are read via the SDK function from the bridge driver status
 *  register BDRV_STS</li>
 *  <li>Only the faults which are configured for FAULT_REPORT_REACT are considered
 *  by fault detection (bridge driver overcurrent, overvoltage and
 *  undervoltage)</li>
 *  <li>State machine "Enable" input, boolean data that is Enabled/Disabled by a
 *  call to Ifx_MHA_BridgeDrv_F16_TLE994x_5x_enable(true/false)</li>
 *  </ul>
 *
 *  Outputs of this API:
 *  <ul>
 *  <li>State variable: encoded on the "Status" output</li>
 *  <li>Error code: encoded on the "Status" output</li>
 *  </ul>
 *
 *  These outputs are set corresponding to the states and state transitions design.
 *  A fault, if it is not disabled, will be detected and the configured action will
 *  be taken within 3 calls to this function.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_execute(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self);

/**
 *  \brief Sets the clear all faults flag.
 *
 *  The clear all faults request will be processed in the next call to execute and
 *  the state will be set to enable or disable depending on the enable setting.
 *  New hardware fault will lead the module to fault state again.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_clearFault(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    self->p_clearFault = true;
}


/**
 *  \brief Checks if a clear fault request is pending.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return True if a clear fault request was made but still not processed and False
 * otherwise
 */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_clearFaultIsPending(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    return self->p_clearFault;
}


/**
 *  \brief Enables or disables the component.
 *
 *  If the input parameter is TRUE and no fault is detected, then the component will
 *  be enabled in the next call to execute().
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] enable Parameter of boolean type to enable or disable the component
 */
static inline void Ifx_MHA_BridgeDrv_F16_TLE994x_5x_enable(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self, bool enable)
{
    self->p_enable = enable;
}


/**
 *  \brief Returns the status of the bridge driver, containing the state machine state and the
 *  bit coded errors.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Bridge driver status
 */
static inline Ifx_MHA_BridgeDrv_F16_TLE994x_5x_Status Ifx_MHA_BridgeDrv_F16_TLE994x_5x_getStatus(
    Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    return self->p_status;
}


/**
 *  \brief Checks if the component is in an operational state on or not.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return bool Whether the bridge driver is in an operational state on or not
 */
static inline bool Ifx_MHA_BridgeDrv_F16_TLE994x_5x_isInStateOn(Ifx_MHA_BridgeDrv_F16_TLE994x_5x *self)
{
    return self->p_status.state == Ifx_MHA_BridgeDrv_F16_TLE994x_5x_State_on;
}


#endif /*IFX_MHA_BRIDGEDRV_F16_TLE994X_5X_H*/
