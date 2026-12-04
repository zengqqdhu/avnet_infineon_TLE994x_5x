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
 * \file Ifx_MHA_MeasurementADC_F16_TLE994x_5x.h
 * \brief A specialized measurement ADC module for TLE994x_5x devices.
 * This module provides the initialization, configuration, calibration and measurement routines for the measurement ADC,
 * including the current sense amplifier.
 * After an enable request, the offset calibration is started.
 * The calibration routine averages the current measurements performed in the number of configured calibration cycles.
 * During the calibration, the current measurement received by the module should be measured when there is no current
 * flowing through the shunt (0V differential voltage in the amplifier input).
 * When the calibration is finished, the module transitions automatically to ON.
 * While in the ON state, the outputs are the DC link voltage and the two shunt current measurements, which can be used
 * by other modules to reconstruct the phase current values. Both of the inputs are represented in Q15 and normalized by
 * the base voltage/current.
 */

#ifndef IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_H
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_H

#include "Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Cfg.h"

/* C standard library */
#include "stdbool.h"
#include "stdint.h"

/* MCL */
#include "Ifx_Compiler.h"
#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_Math.h"

/* SDK */
#include "ifx_csa.h"
#include "ifx_pdl.h"

/**
 * Contains the module output variables.
 */
typedef struct Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Output
{
    /**
     * DC Link voltage, scaled by the base voltage, represented in Q15
     */
    Ifx_Math_Fract16 dcLinkVoltageQ15;

    /**
     * Shunt current measurements, scaled by the base current, represented in Q15
     */
    Ifx_Math_Fract16 shuntCurrentsQ15[2];

    /**
     * BEMF voltage measurements, scaled by the base voltage, represented in Q15
     */
    Ifx_Math_3PhaseFract16 bemfVoltagesQ15;
} Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Output;

/**
 * Measurement ADC states
 */
typedef enum Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_init        = 0, /**<Current sense amplifier is initializing. Amplifier
                                                                  * is powered off at the end of the initialization.*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off         = 1, /**<Current sense amplifier is disabled and powered
                                                                  * off.*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_on          = 2, /**<Current sense amplifier is enabled and powered
                                                                  * on.*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_calibration = 3, /**<Current sense amplifier is calibrating the current
                                                                  * offset.*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault       = 4, /**<Measurement ADC is in fault.*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_bist        = 5  /**<Measurement ADC is executing the CSC BIST (Built-In
                                                                  * Self-Test).*/
} Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State;

/**
 * CSA gain options
 */
typedef enum Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_11_3  = 0, /**<CSA gain 11.3*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_14_65 = 1, /**<CSA gain 14.65*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_20_65 = 2, /**<CSA gain 20.65*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_25_1  = 3, /**<CSA gain 25.1*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_35_1  = 4, /**<CSA gain 35.1*/
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_50_1  = 5, /**<CSA gain 50.1*/
} Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain;

/**
 * Status of the measurement ADC, containing the state machine state
 */
typedef struct Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status
{
    /**
     * State of the current sense amplifier
     */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State state;

    /**
     * Overcurrent status flag
     * This flag is set to 1 if the following bit in register FSU.STS is set:
     * <ul>
     * <li>bit 14 (CSAOC): CSA OC comparator failure status;</li>
     * </ul>
     */
    bool overcurrent;
} Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status;

/**
 * \brief Data structure that stores all data of module instance.
 */
typedef struct Ifx_MHA_MeasurementADC_F16_TLE994x_5x
{
    /**
     * Output variables of the module
     */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Output p_output;

    /**
     * Buffer (two-dimensional array) to write and read raw current measurement values.
     * 1st dimension: read/write access index;
     * 2nd dimension: array with 1st and 2nd current measurement value of a PWM cycle.
     */
    uint16_t p_rawCurrentMeasurements[2][2];

    /**
     * Status of the current sense amplifier, containing the state machine state
     */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status p_status;

    /**
     * Gain to calculate the real current from the ADC measurement
     */
    Ifx_Math_Fract16Q p_currentGain;

    /**
     * Accumulator for the current offset calibration
     */
    uint32_t p_currentAccumulator;

    /**
     * Counter for the current calibration cycle
     */
    uint16_t p_cycleCounter;

    /**
     * Offset of the amplifier
     */
    uint16_t p_offset;

    /**
     * State machine fault clear setting
     */
    bool p_clearFault;

    /**
     * Current measurement buffer index for write access
     */
    uint8_t p_rawCurrentMeasurementsWriteIndex;

    /**
     * Current measurement buffer index for read access
     */
    uint8_t p_rawCurrentMeasurementsReadIndex;

    /**
     * State machine enable setting
     */
    bool p_enable;

    /**
     * CSA calibration enable flag
     */
    bool p_calibrateCSA;

    /**
     * Handling of overcurrent pending flag
     */
    bool p_handleOvercurrentPending;
} Ifx_MHA_MeasurementADC_F16_TLE994x_5x;

/**
 *  \brief Initializes the software component to default settings and configure ADC1 based
 *  on the static configuration.
 *
 *  Synchronizes selected configurations of the ADC1 peripheral according to the static configuration,
 *  after the peripheral initialization has already been done by the user.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_init(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/**
 *  \brief Handles the state machine of the module.
 *
 *  Reads the current measurement from the current amplifier in the calibration state and performs a
 *  calibration routine for the offset. In the on state the DC link voltage is read
 *  and the previously read currents are written to the outputs.
 *
 *  Inputs of this API:
 *  <ul>
 *  <li>State machine "Enable" input, boolean data that is Enabled or Disabled by a
 *  call to the Ifx_MHA_MeasurementADC_F16_TLE994x_5x_enable(true/false)</li>
 *  </ul>
 *
 *  Outputs of this API:
 *  <ul>
 *  <li>State variable: encoded on the "Status" output</li>
 *  <li>Measured currents and DC voltage, normalized by
 *  IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_BASE_CURRENT_A and
 *  IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_BASE_VOLTAGE_V respectively, in Q15 format</li>
 *  </ul>
 *
 *  These outputs are set corresponding to the states and state transitions design.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
__USED void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_execute(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/**
 *  \brief Sets the gain of the operational amplifier
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] csaGain CSA gain setting
 */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_setCsaGain(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x              *self,
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain csaGain);

/**
 *  \brief Enables or disables the module based on the input parameter enable.
 *
 *  If the input parameter is TRUE and no fault is detected, then the module will be
 *  enabled in the next call to execute().
 *  This API also set the HW-related members of the internal "self" data structure
 *  to the corresponding HW registers according to the user manual.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] enable Parameter of boolean type to enable or disable the module
 */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_enable(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   enable)
{
    self->p_enable = enable;
}


/**
 *  \brief To be called in the period match interrupt by the library user.
 *
 *  Updates both the raw current measurement values.
 *  The first and the second current measurement values will be converted,
 *  whenever a call to the execute function is done.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_onPeriodMatch(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/**
 *  \brief Gets the status of the measurement ADC, containing the state machine state.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return Measurement ADC status
 */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Status Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getStatus(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    return self->p_status;
}


/**
 *  \brief Swaps the write and read index of the current measurement buffer.
 *
 * This function should be called only after a set of currents for one PWM period has been measured.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_swapCurrentMeasurementWriteIndex(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    /* Store actual write index */
    uint8_t writeIndex = self->p_rawCurrentMeasurementsWriteIndex;

    /* Swap actual write index with actual read index */
    self->p_rawCurrentMeasurementsWriteIndex = self->p_rawCurrentMeasurementsReadIndex;

    /* Swap actual read index with previously stored write index */
    self->p_rawCurrentMeasurementsReadIndex = writeIndex;
}


/**
 *  \brief Checks if measurement ADC is in state ON.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return bool Whether measurement ADC is in state ON or not
 */
static inline bool Ifx_MHA_MeasurementADC_F16_TLE994x_5x_isInStateOn(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    return self->p_status.state == Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_on;
}


/**
 *  \brief Returns the component ID
 *
 *  \param [out] componentID Pointer to a pointer to store the address of the component ID
 */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Gets the module output variables.
 *
 *  The output contains the shunt current measurements and the measured DC-link
 *  voltage, both normalized in Q15.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [out] output Structure containing the module output
 */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getOutput(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x        *self,
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Output *output)
{
    *output = self->p_output;
}


/**
 *  \brief Returns the component version
 *
 *  \param [out] componentVersion Pointer to a pointer to store the address of the component version
 */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getVersion(const Ifx_ComponentVersion **componentVersion);

/**
 *  \brief Gets the gain of the operational amplifier
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return CSA gain setting in the hardware
 */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getCsaGain(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    /* Typecast self to void to fix unused parameter warnings */
    (void)self;

    /* Read CSA gain from the register
     * Note: There is no PDL interface for getting the plain gain value:
     *       ifx_csa_gain_get(CSA) already provides fixed point value for the gain. */
    return (Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain)CSA->CTRL.bit.GAIN;
}


/**
 *  \brief Gets the offset of the operational amplifier
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return CSA offset
 */
static inline uint16_t Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getCsaOffset(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    return self->p_offset;
}


/**
 *  \brief Sets the offset of the operational amplifier
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \param [in] csaOffset CSA offset setting
 */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_setCsaOffset(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    uint16_t                               csaOffset)
{
    /* Set CSA offset*/
    self->p_offset = csaOffset;
}


/**
 *  \brief Sets flag p_calibrateCSA as true, which triggers the state machine to
 *  go to calibration state. To calibrate CSA, patternGen needs to be enabled, which triggers the current measurement.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calibrateCSA(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    self->p_calibrateCSA = true;
}


/**
 *  \brief Clears all faults from the module.
 *
 *  The module will be set to enable or disable state in the next call to execute()
 *  depending on the enable setting in case no hardware fault is present.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFault(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    self->p_clearFault = true;
}


/**
 *  \brief Check if a clear fault request is pending.
 *
 *  \param [inout] self Reference to structure that contains instance data members
 *
 *  \return True if a clear fault request was made but still not processed by the module and
 * False otherwise
 */
static inline bool Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFaultIsPending(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    return self->p_clearFault;
}


#endif /*IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_H*/
