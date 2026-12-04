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
#include "Ifx_MHA_MeasurementADC_F16_TLE994x_5x.h"
#include "Ifx_MHA_MeasurementADC_F16_TLE994x_5x_Cfg.h"

/* Math library */
#include "Ifx_Math_Sat.h"
#include "Ifx_Math_ShR.h"

/* SDK */
#include "ifx_pdl.h"
#include "ifx_pdl_extension.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Macros to define the component ID */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_SOURCEID \
    ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_LIBRARYID \
    ((uint16_t)Ifx_ComponentID_LibraryID_mctrlHardwareAbstraction)
/* *INDENT-ON* */

#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_MODULEID     (1U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_COMPONENTID1 (1U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_MAJOR   (0U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_MINOR   (1U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_PATCH   (0U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_T       (4U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_REV     (0U)

#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_BIST_MAX_RETRIES         (3U)
#define IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CSA_STATUS_BIST_DONE     (1U)

/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/
/* Reset variables used to store current measurements */
static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_resetMeasurements(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/* Scale DC-Link currents to Q15 */
static inline Ifx_Math_Fract16 Ifx_MHA_MeasurementADC_F16_TLE994x_5x_scaleCurrent(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    uint16_t                               rawCurrentMeasurement);

/* Read and average two SHx voltages and scale to Q15 */
static inline Ifx_Math_Fract16 Ifx_MHA_MeasurementADC_F16_TLE994x_5x_readAverageAndScaleTwoSHxChannels(
    ifx_adc12_ch_t channelA,
    ifx_adc12_ch_t channelB);

/* DC link voltage and shunt currents calculation */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calc(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/* Measurement ADC in CALIBRATION state */
static Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateCalibration(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault) __attribute__ ((noinline));
static Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calibrate(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/* Measurement ADC in INIT state */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateInit(void);

/* Measurement ADC in OFF state */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateOff(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault);

/* Measurement ADC in ON state */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateOn(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault);

/* Measurement ADC in FAULT state */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateFault(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault);

/* Measurement ADC in BIST state */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateBist(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self);

/* Check if any faults occurred and clear hardware faults if requested */
static inline bool Ifx_MHA_MeasurementADC_F16_TLE994x_5x_checkFaultStatus(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault);

/* Check for a specific fault and potentially call user callback */
static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_faultStatus(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    uint32_t                               statusRegister,
    uint32_t                               faultMask,
    bool                                  *faultStatus);

/* Measurement ADC fault call back function.  */
void IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_FAULT_OUT(void);

/* Execute the BIST (Built-In Self-Test) */
static bool Ifx_MHA_MeasurementADC_F16_TLE994x_5x_executeBist(void);

/* Clear the CSA overcurrent flags, which are set with every BIST execution */
static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearCsaOvercurrentFlags(void);

/* Release the safe shutdown mechanism */
static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_releaseSafeShutdown(void);

/* Clear the overcurrent flags */
static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFailSafeOvercurrentFlags(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Component ID */
static const Ifx_ComponentID      Ifx_MHA_MeasurementADC_F16_TLE994x_5x_componentID = {
    .sourceID     = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_SOURCEID,
    .libraryID    = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_MODULEID,
    .componentID1 = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_MHA_MeasurementADC_F16_TLE994x_5x_componentVersion = {
    .major = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_MAJOR,
    .minor = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_MINOR,
    .patch = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_PATCH,
    .t     = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_T,
    .rev   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_COMPONENTVERSION_REV
};
/* *INDENT-ON* */
/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
/* Function to get the component ID */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_MHA_MeasurementADC_F16_TLE994x_5x_componentID;
}


/* Function to get the component version */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_MHA_MeasurementADC_F16_TLE994x_5x_componentVersion;
}


void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_init(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    /* Reset variables used to store current measurements */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_resetMeasurements(self);

    /* Reset outputs */
    self->p_output.dcLinkVoltageQ15    = 0;
    self->p_output.shuntCurrentsQ15[0] = 0;
    self->p_output.shuntCurrentsQ15[1] = 0;
    self->p_output.bemfVoltagesQ15.u   = 0;
    self->p_output.bemfVoltagesQ15.v   = 0;
    self->p_output.bemfVoltagesQ15.w   = 0;

    /* Reset module parameters */
    self->p_currentAccumulator       = 0U;
    self->p_cycleCounter             = 0U;
    self->p_offset                   = 0U;
    self->p_enable                   = false;
    self->p_calibrateCSA             = false;
    self->p_handleOvercurrentPending = false;

    /* Initialize state */
    self->p_status.state = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_init;

    /* Initialize peripherals and current gains according to static configuration */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_setCsaGain(self,
        (Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain)IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CSA_GAIN);
}


/* Reset variables used to store current measurements */
static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_resetMeasurements(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    self->p_rawCurrentMeasurements[0][0]     = 0U;
    self->p_rawCurrentMeasurements[0][1]     = 0U;
    self->p_rawCurrentMeasurements[1][0]     = 0U;
    self->p_rawCurrentMeasurements[1][1]     = 0U;
    self->p_rawCurrentMeasurementsReadIndex  = 1U;
    self->p_rawCurrentMeasurementsWriteIndex = 0U;
}


/* Period match interrupt */
void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_onPeriodMatch(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    /* Read first shunt current. */
    const uint32_t adcResultCH1 = ifx_adc12_ch_res_get(ADC12, IFX_ADC12_CH_1);

    /* Read second shunt current. */
    const uint32_t adcResultCH0 = ifx_adc12_ch_res_get(ADC12, IFX_ADC12_CH_0);

    /* Store raw ADC results (lower 16 bits). */
    self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsWriteIndex][0] = (uint16_t)adcResultCH1;
    self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsWriteIndex][1] = (uint16_t)adcResultCH0;
}


/* Execute function in state on */
static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateOn(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault)
{
    /* Variable to store the next state */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState;

    /* Variable to store fault status of MeasurementADC */
    bool                                        faultStatus;

    /* Check fault status of MeasurementADC */
    faultStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    /* Check if module is still enabled and no fault is present */
    if ((self->p_enable == true)
        && (faultStatus == false)
        && (self->p_calibrateCSA == false))
    {
        /* DC link voltage and shunt currents calculation */
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calc(self);

        /* Remain in the ON state */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_on;
    }

    /* Check if fault is present */
    else if (faultStatus == true)
    {
        /* Do state transition to FAULT */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault;
    }
    else if ((self->p_enable == true)
             && (faultStatus == false)
             && (self->p_calibrateCSA == true))
    {
        nextState            = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_calibration;
        self->p_calibrateCSA = false;
    }
    else
    {
        /* Do state transition to OFF */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off;
    }

    return nextState;
}


/* Execute CSA calibration in state calibration */
static Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateCalibration(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState;
    bool                                        faultStatus;

    /* Check fault status of MeasurementADC */
    faultStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    if (faultStatus == true)
    {
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault;
    }
    else
    {
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calibrate(self);
    }

    return nextState;
}


static Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calibrate(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState = self->p_status.state;

    /* Increment the 'p_currentAccumulator' after the first cycle, the first cycle (p_cycleCounter == 0) is used to
     * wait for the availability of the current measurement. */
    if (self->p_cycleCounter > 0)
    {
        /* Accumulate the input current */
        self->p_currentAccumulator += self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsReadIndex][0];
    }

    /* Calibration is still ongoing */
    if (self->p_cycleCounter < IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CALIBRATION_CYCLES)
    {
        self->p_cycleCounter++;
    }

    /* Calibration is done, get the average current */
    else
    {
        /* Get the average value */
        self->p_offset = (uint16_t)(self->p_currentAccumulator / self->p_cycleCounter);

        /* Reset cycle counter and accumulator variable */
        self->p_cycleCounter       = 0U;
        self->p_currentAccumulator = 0U;

        /* Automatic transition to ON */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_on;
    }

    return nextState;
}


__USED void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_execute(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    /* Variable to store the state */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State previousState = self->p_status.state;
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState     = previousState;

    /* Variable to store clear fault */
    bool                                        clearFault = self->p_clearFault;

    switch (previousState)
    {
        /* Initialization */
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_init:
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateInit();
            break;

        /* Executing the BIST (Built-In Self-Test) */
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_bist:
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateBist(self);
            break;

        /* ADC measuring outputs */
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_on:
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateOn(self, clearFault);
            break;

        /* No measurements being performed */
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off:
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateOff(self, clearFault);
            break;

        /* FAULT state of the MeasurementADC */
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault:
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateFault(self, clearFault);
            break;

        /* Calibration of the current sense amplifier */
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_calibration:
            /* DC link voltage and shunt currents calculation */
            Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calc(self);

            /* CSA calibration */
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateCalibration(self, clearFault);
            break;

        /* Do default transition to init */
        default:
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_init;
            break;
    }

    /* Update state and reset clear fault */
    self->p_status.state = nextState;

    if (clearFault == true)
    {
        self->p_clearFault = false;
    }
}


void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_setCsaGain(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x              *self,
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain csaGain)
{
    /* Temporary parameters */
    ifx_csa_ctrl_gain_t newCsaGain;
    Ifx_Math_Fract16    gainValue;
    Ifx_Math_Fract16    gainQformat;

    /* Set internal current gain parameter depending on CSA gain */
    switch (csaGain)
    {
        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_11_3:
            newCsaGain  = CSA_CTRL_GAIN_GAIN_0;
            gainValue   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_11_3;
            gainQformat = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_11_3;
            break;

        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_14_65:
            newCsaGain  = CSA_CTRL_GAIN_GAIN_1;
            gainValue   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_14_65;
            gainQformat = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_14_65;
            break;

        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_20_65:
            newCsaGain  = CSA_CTRL_GAIN_GAIN_2;
            gainValue   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_20_65;
            gainQformat = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_20_65;
            break;

        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_25_1:
            newCsaGain  = CSA_CTRL_GAIN_GAIN_3;
            gainValue   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_25_1;
            gainQformat = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_25_1;
            break;

        case Ifx_MHA_MeasurementADC_F16_TLE994x_5x_optionCsaGain_35_1:
            newCsaGain  = CSA_CTRL_GAIN_GAIN_4;
            gainValue   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_35_1;
            gainQformat = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_35_1;
            break;

        default:
            /* Default case */
            newCsaGain  = CSA_CTRL_GAIN_GAIN_5;
            gainValue   = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_Q_50_1;
            gainQformat = IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CURRENT_GAIN_SHIFT_50_1;
            break;
    }

    /* Set CSA gain directly for efficiency. The PDL function 'ifx_csa_gain_set' performs additional operations that are
     * unnecessary in this context and would add overhead. */
    CSA->CTRL.bit.GAIN = (uint8_t)newCsaGain;

    /* Set internal parameters */
    self->p_currentGain.value   = gainValue;
    self->p_currentGain.qFormat = (Ifx_Math_FractQFormat)gainQformat;
}


static inline Ifx_Math_Fract16 Ifx_MHA_MeasurementADC_F16_TLE994x_5x_scaleCurrent(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    uint16_t                               rawCurrentMeasurement)
{
    /* Stores the result of the ADC without the CSA offset */
    int16_t          adcWithoutOffset;

    /* Stores the value of the scaled current */
    Ifx_Math_Fract32 scaledCurrent;

    /* Scale shunt current */
    adcWithoutOffset = (int16_t)rawCurrentMeasurement - (int16_t)self->p_offset;
    scaledCurrent    = (Ifx_Math_Fract32)adcWithoutOffset * self->p_currentGain.value;

    /* Convert to 16-bit Q15 value */
    return Ifx_Math_Sat_F16_F32(Ifx_Math_ShR_F32(scaledCurrent, (uint8_t)self->p_currentGain.qFormat));
}


static inline Ifx_Math_Fract16 Ifx_MHA_MeasurementADC_F16_TLE994x_5x_readAverageAndScaleTwoSHxChannels(
    ifx_adc12_ch_t channelA,
    ifx_adc12_ch_t channelB)
{
    uint32_t         bemfSampleAveraged;
    Ifx_Math_Fract32 bemfScaled;
    Ifx_Math_Fract16 bemfSaturated;

    /* Average both BEMF samples per phase by 1 Bit rightshift of their sum. */
    bemfSampleAveraged = (ifx_adc12_ch_res_get(ADC12, channelA) + ifx_adc12_ch_res_get(ADC12, channelB)) >> 1;

    /* Scale BEMF voltage */
    bemfScaled = (Ifx_Math_Fract32)(uint32_t)bemfSampleAveraged *
                 IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CONVERT_VSH_TO_Q15;

    /* finally */
    bemfSaturated =
        Ifx_Math_Sat_F16_F32(Ifx_Math_ShR_F32((Ifx_Math_Fract32)bemfScaled,
            IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_VSH_BITS));

    /* Return the saturated BEMF voltage */
    return bemfSaturated;
}


static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_calc(Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    /* Read DC-Link voltage and scale it. */
    const uint32_t   adcResultCH2 = ifx_adc12_ch_res_get(ADC12, IFX_ADC12_CH_2);
    Ifx_Math_Fract32 scaledDcLink = (Ifx_Math_Fract32)adcResultCH2 *
                                    IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_CONVERT_VDC_TO_Q15;
    self->p_output.dcLinkVoltageQ15 =
        Ifx_Math_Sat_F16_F32(Ifx_Math_ShR_F32(scaledDcLink,
            IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_VDC_SHIFT_FACTOR));

    /* Read three-phase BEMF voltages, two samples per phase.
     * Be careful: signals are only valid when inverter is in tristate. */
    self->p_output.bemfVoltagesQ15.u = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_readAverageAndScaleTwoSHxChannels(
        IFX_ADC12_CH_3,
        IFX_ADC12_CH_4);
    self->p_output.bemfVoltagesQ15.v = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_readAverageAndScaleTwoSHxChannels(
        IFX_ADC12_CH_5,
        IFX_ADC12_CH_6);
    self->p_output.bemfVoltagesQ15.w = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_readAverageAndScaleTwoSHxChannels(
        IFX_ADC12_CH_7,
        IFX_ADC12_CH_8);

    /* Read and scale first shunt current */
    self->p_output.shuntCurrentsQ15[0] = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_scaleCurrent(self,
        self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsReadIndex][0]);

    /* Read and scale second shunt current */
    self->p_output.shuntCurrentsQ15[1] = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_scaleCurrent(self,
        self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsReadIndex][1]);
}


static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateInit(void)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState;

    /* Clear the leftover flags from the first BIST, after reset */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearCsaOvercurrentFlags();

    if (ifx_csa_event_status_get(CSA, IFX_CSA_EVENT_BIST_FAIL) == IFX_CSA_EVENT_STATUS_OCCURRED)
    {
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_bist;
    }
    else
    {
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off;
    }

    return nextState;
}


static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateOff(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault)
{
    /* Variable to store the next state */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState;

    /* Variable to store fault status of MeasurementADC */
    bool                                        faultStatus;

    /* Check fault status of MeasurementADC */
    faultStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    /* Check if module enabled and no fault */
    if ((self->p_enable == true)
        && (faultStatus == false))
    {
        /* Go to calibration */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_calibration;
    }

    /* Check for fault */
    else if (faultStatus == true)
    {
        /* do state transition to fault */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault;
    }
    else
    {
        /* Stay in off */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off;
    }

    return nextState;
}


static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateFault(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault)
{
    /* Variable to store the next state */
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState;

    /* Variable to store fault status of MeasurementADC */
    bool                                        faultStatus;

    /* Check fault status of MeasurementADC */
    faultStatus = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_checkFaultStatus(self, clearFault);

    /* Check for state transition to OFF if fault has been successfully cleared */
    if ((faultStatus == false)
        && (clearFault == true))
    {
        if (self->p_handleOvercurrentPending)
        {
            /* Transit to BIST state, in order to rerun the BIST and to release the Safe Shutdown mechanism, which was
             * activated by the detection of overcurrent */
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_bist;
        }
        else
        {
            /* Do state transition to OFF */
            nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off;
        }
    }
    else
    {
        /* Stay in FAULT */
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault;
    }

    return nextState;
}


static inline bool Ifx_MHA_MeasurementADC_F16_TLE994x_5x_checkFaultStatus(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    bool                                   clearFault)
{
    /* boolean output fault status */
    bool faultStatusRet;

    /* Only check or clear faults if CSA overcurrent handling is enabled. Otherwise, return false. */
    if (ifx_fsu_csa_oc_impact_get(FSU) == FSU_CTRL_CSAOCEN_DISABLED)
    {
        faultStatusRet = false;
    }
    else
    {
        /* Local copy of the CSA status register */
        uint32_t statusRegister = CSA->STS.reg;

        /* Check if a clear fault was requested */
        if (clearFault == true)
        {
            /* Clear the overcurrent event status bit  */
            ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_OVER_CURR);
        }

        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_faultStatus(self,
            statusRegister,
            IFX_CSA_STS_OC_MSK,
            &self->p_status.overcurrent);

        /* Check overcurrent status and set fault status */
        if (self->p_status.overcurrent == false)
        {
            faultStatusRet = false;
        }
        else
        {
            self->p_handleOvercurrentPending = true;
            faultStatusRet                   = true;
        }
    }

    /* Return the fault status */
    return faultStatusRet;
}


static inline void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_faultStatus(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self,
    uint32_t                               statusRegister,
    uint32_t                               faultMask,
    bool                                  *faultStatus)
{
    /* Check for fault */
    if ((statusRegister & faultMask) > 0u)
    {
        *faultStatus = true;

#if (IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_ENABLE_FAULT_OUT == 1)

        /* Report fault source only the first time it occurs, i.e. on state transition from OFF/ON to FAULT */
        if (self->p_status.state != Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault)
        {
            /* report the fault through the user interface */
            IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_CFG_FAULT_OUT();
        }

#else
        (void)self;
#endif
    }
    else
    {
        *faultStatus = false;
    }
}


static bool Ifx_MHA_MeasurementADC_F16_TLE994x_5x_executeBist(void)
{
    bool successfulBist = true;

    /* Clear the BIST failure flag */
    ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_BIST_FAIL);

    /* Disable the CSA module */
    ifx_csa_dis(CSA);

    /* Enable the CSA module (this way the BIST starts automatically) */
    ifx_csa_en(CSA);

    /* Wait for the BIST to finish */
    while (ifx_csa_bist_is_done(CSA) == false)
    {
        /* If the BIST fails, exit the while loop */
        if (ifx_csa_event_status_get(CSA, IFX_CSA_EVENT_BIST_FAIL) == IFX_CSA_EVENT_STATUS_OCCURRED)
        {
            successfulBist = false;
            break;
        }
    }

    return successfulBist;
}


static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearCsaOvercurrentFlags(void)
{
    /* During the BIST an artificial overcurrent event is generated which sets the flag
     * CSA.STS. This flag must be cleared by software. (Safety Manual, Rev. 0.01, 2024-12-09, Section 2.5) */
    ifx_csa_intr_status_clr(CSA, IFX_CSA_INTR_OVER_CURR);
    ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_OVER_CURR);
}


static inline Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State Ifx_MHA_MeasurementADC_F16_TLE994x_5x_stateBist(
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x *self)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State nextState;
    bool                                        successfulBist = false;

    for (uint16_t i = 0U; i < IFX_MHA_MEASUREMENTADC_F16_TLE994X_5X_BIST_MAX_RETRIES; i++)
    {
        successfulBist = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_executeBist();
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearCsaOvercurrentFlags();

        if (successfulBist)
        {
            break;
        }
    }

    if (successfulBist)
    {
        Ifx_MHA_MeasurementADC_F16_TLE994x_5x_releaseSafeShutdown();

        /* Reset the flag, since the Overcurrent fault handling is completed now */
        self->p_handleOvercurrentPending = false;
        nextState                        = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_off;
    }
    else
    {
        nextState = Ifx_MHA_MeasurementADC_F16_TLE994x_5x_State_fault;
    }

    return nextState;
}


static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFailSafeOvercurrentFlags(void)
{
    /* According to the User Manual (section 5.5.5, Rev. 0.03 2024-11-06), for the safe release shutdown the following
     * actions are needed. */
    /* Clear the trigger event status bit of STSC register (at the moment only the overcurrent event is handled). TODO:
     * use the pdl function ifx_fsu_error_status_clr_all instead, to clear all the errors once the trigger condition has
     * disappeared. */
    ifx_csa_event_status_clr(CSA, IFX_CSA_EVENT_OVER_CURR);

    /* Clear the safe shutdown status bits of SOSC register */
    ifx_fsu_fail_safe_status_clr_all(FSU);
}


static void Ifx_MHA_MeasurementADC_F16_TLE994x_5x_releaseSafeShutdown(void)
{
    Ifx_MHA_MeasurementADC_F16_TLE994x_5x_clearFailSafeOvercurrentFlags();

    /* TODO proper error handling: all bits of fail safe unit should be cleared, after ensuring that all causing
     * conditions are gone. */
}
