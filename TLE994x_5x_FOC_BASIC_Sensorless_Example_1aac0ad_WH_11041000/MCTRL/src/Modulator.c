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

#include "Modulator.h"

/* C library */
#include "stddef.h"

/* Math library */
#include "Ifx_Compiler.h"
#include "Ifx_Math_Arithmetic_F16.h"
#include "Ifx_Math_Utility_F16.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* sqrt(3)/2 in Q15 */
#define SQRT3_OVER_2       28377
#define ONE_Q15            0x7FFF
#define ONE_HALF_Q15       0x3FFF
#define ONE_QUARTER_Q16    0x3FFF
#define THREE_QUARTERS_Q16 0xC000

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
typedef struct AlphaBeta
{
    int16_t alpha;
    int16_t beta;
} AlphaBeta;

/**
 * Contains the duty cycle for the three phases sorted by pulse length.
 */
typedef struct DutyCycle
{
    /**
     * Duty cycle for the min/short pulse
     */
    int16_t min;

    /**
     * Duty cycle for the mid pulse
     */
    int16_t mid;

    /**
     * Duty cycle for the max/long pulse
     */
    int16_t max;
} DutyCycle;
typedef struct PulseIndex
{
    /**
     * Index of the min/short pulse
     */
    uint8_t min;

    /**
     * Index of the mid pulse
     */
    uint8_t mid;

    /**
     * Index of the max/long pulse
     */
    uint8_t max;
} PulseIndex;
typedef struct RequiredShift
{
    int16_t firstMeasurement;
    int16_t secondMeasurement;
} RequiredShift;
typedef struct Shift
{
    int16_t min;
    int16_t mid;
    int16_t max;
} Shift;
typedef struct Pulses
{
    DutyCycle  dutyCycle;
    PulseIndex index;
    uint8_t    sector;
} Pulses;

/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
static void          setZeroVectorFactor(Modulator *self, ModulationMethod modulationMethod);
static AlphaBeta     scaleVoltage(Ifx_Math_CmpFract16 alphaBeta, Ifx_Math_Fract16 dcLinkVoltage);
static Pulses        modulation(Modulator *self, AlphaBeta alphaBeta);
static Shift         measurementWindowAdaption(Modulator *self, DutyCycle *dutyCycle);
static RequiredShift calcRequiredShifts(Modulator *self, DutyCycle dutyCycle);
static void          starPotentialAdaption(DutyCycle *dutyCycle, RequiredShift reqShifts);
static Shift         calcMaxShifts(DutyCycle dutyCycle);
static Shift         shifting(DutyCycle dutyCycle, RequiredShift reqShifts);
static void          composeCompareValues(
    Modulator_Output *output,
    PulseIndex        index,
    DutyCycle         dutyCycle,
    Shift             shift);
static uint16_t composeLowerCompareValue(uint16_t dutyCycle, int16_t shift);
static uint16_t composeUpperCompareValue(uint16_t dutyCycle, int16_t shift);
static void     calcTriggerTimes(Modulator *self, Modulator_Output *output, PulseIndex index);
static int16_t  satNegValues(int16_t val);

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Modulator_init(Modulator *self, Modulator_Param *param)
{
    self->param = param;
    setZeroVectorFactor(self, param->modulationMethod);
}


static void setZeroVectorFactor(Modulator *self, ModulationMethod modulationMethod)
{
    int16_t zeroVectorFactor;

    switch (modulationMethod)
    {
        case ModulationMethod_SVM:
            zeroVectorFactor = 0x4000;
            break;

        case ModulationMethod_TopFlat:
            zeroVectorFactor = 0x7FFF;
            break;

        case ModulationMethod_BottomFlat:
            zeroVectorFactor = 0;
            break;

        default:
            zeroVectorFactor = 0x4000;
            break;
    }

    self->zeroVectorFactor = zeroVectorFactor;
}


void Modulator_execute(Modulator *self, Ifx_Math_CmpFract16 alphaBeta, Ifx_Math_Fract16 dcLinkVoltage)
{
    AlphaBeta        scaledAlphaBeta;
    Pulses           pulses;
    Shift            shift;
    Modulator_Output output;

    /* Scale by max voltage amplitude */
    scaledAlphaBeta = scaleVoltage(alphaBeta, dcLinkVoltage);
    pulses          = modulation(self, scaledAlphaBeta);
    shift           = measurementWindowAdaption(self, &(pulses.dutyCycle));

    /* Set outputs */
    composeCompareValues(&output, pulses.index, pulses.dutyCycle, shift);
    calcTriggerTimes(self, &output, pulses.index);
    output.currentReconstructionInfo.sector = pulses.sector;

    /* Assign output struct to self struct */
    self->output = output;
}


static AlphaBeta scaleVoltage(Ifx_Math_CmpFract16 alphaBeta, Ifx_Math_Fract16 dcLinkVoltage)
{
    AlphaBeta scaled;
    scaled.alpha = Ifx_Math_Div_F16(alphaBeta.real, dcLinkVoltage);
    scaled.beta  = Ifx_Math_Div_F16(alphaBeta.imag, dcLinkVoltage);

    return scaled;
}


static Pulses modulation(Modulator *self, AlphaBeta alphaBeta)
{
    Pulses  pulses;
    int16_t alpha;
    int16_t beta;
    int16_t betaOverSqrt3;
    int16_t x;
    int16_t y;
    int16_t z;
    alpha         = alphaBeta.alpha;
    beta          = alphaBeta.beta;
    betaOverSqrt3 = Ifx_Math_Mul_F16(IFX_MATH_ONE_OVER_SQRT3_Q15, beta);

    if (alpha > betaOverSqrt3)
    {
        if (alpha > (-betaOverSqrt3))
        {
            if (beta > 0)
            {
                /* Sector 0 */
                pulses.sector    = 0;
                pulses.index.max = 0;
                pulses.index.mid = 1;
                pulses.index.min = 2;
                x                = alpha - betaOverSqrt3;
                y                = 2 * betaOverSqrt3;
            }
            else
            {
                /* Sector 5 */
                pulses.sector    = 5;
                pulses.index.max = 0;
                pulses.index.mid = 2;
                pulses.index.min = 1;
                y                = -2 * betaOverSqrt3;
                x                = alpha + betaOverSqrt3;
            }
        }
        else
        {
            /* Sector 4 */
            pulses.sector    = 4;
            pulses.index.max = 2;
            pulses.index.mid = 0;
            pulses.index.min = 1;
            x                = -alpha - betaOverSqrt3;
            y                = alpha - betaOverSqrt3;
        }
    }
    else
    {
        if (beta > 0)
        {
            if (alpha > (-betaOverSqrt3))
            {
                /* Sector 1 */
                pulses.sector    = 1;
                pulses.index.max = 1;
                pulses.index.mid = 0;
                pulses.index.min = 2;
                y                = alpha + betaOverSqrt3;
                x                = -alpha + betaOverSqrt3;
            }
            else
            {
                /* Sector 2 */
                pulses.sector    = 2;
                pulses.index.max = 1;
                pulses.index.mid = 2;
                pulses.index.min = 0;
                x                = 2 * betaOverSqrt3;
                y                = -alpha - betaOverSqrt3;
            }
        }
        else
        {
            /* Sector 3 */
            pulses.sector    = 3;
            pulses.index.max = 2;
            pulses.index.mid = 1;
            pulses.index.min = 0;
            y                = -alpha + betaOverSqrt3;
            x                = -2 * betaOverSqrt3;
        }
    }

    /* Calculate switching times */
    x = (int16_t)(((int32_t)x * 3) >> 1);
    y = (int16_t)(((int32_t)y * 3) >> 1);
    z = Ifx_Math_Mul_F16(ONE_Q15 - x - y, self->zeroVectorFactor) - ONE_HALF_Q15;

    /* Calculate duty cycles */
    pulses.dutyCycle.min = z;
    pulses.dutyCycle.mid = z + y;
    pulses.dutyCycle.max = z + y + x;

    /* Saturate duty cycles */
    if (pulses.dutyCycle.min > 16383)
    {
        pulses.dutyCycle.min = 16383;
    }
    else if (pulses.dutyCycle.min < -16384)
    {
        pulses.dutyCycle.min = -16384;
    }

    if (pulses.dutyCycle.mid > 16383)
    {
        pulses.dutyCycle.mid = 16383;
    }
    else if (pulses.dutyCycle.mid < -16384)
    {
        pulses.dutyCycle.mid = -16384;
    }

    if (pulses.dutyCycle.max > 16383)
    {
        pulses.dutyCycle.max = 16383;
    }
    else if (pulses.dutyCycle.max < -16384)
    {
        pulses.dutyCycle.max = -16384;
    }

    return pulses;
}


static Shift measurementWindowAdaption(Modulator *self, DutyCycle *dutyCycle)
{
    RequiredShift reqShifts;
    Shift         shift;

    /* Calculate the shifts which are required to achieve the desired minimum measurement window
     * NOTE: Negative values indicate that no shift is required */
    reqShifts = calcRequiredShifts(self, *dutyCycle);

    /* Check if the desired measurement window can be achieved only through shifting. If not, adapt the zero component
     * (increase or decrease all 3 duty cycles by the same value). */
    starPotentialAdaption(dutyCycle, reqShifts);

    /* Calculate the shifts to achieve the desired measurement window */
    shift = shifting(*dutyCycle, reqShifts);

    return shift;
}


RequiredShift calcRequiredShifts(Modulator *self, DutyCycle dutyCycle)
{
    RequiredShift reqShifts;
    reqShifts.firstMeasurement  = self->param->measurementWindow - (dutyCycle.mid - dutyCycle.min);
    reqShifts.secondMeasurement = self->param->measurementWindow - (dutyCycle.max - dutyCycle.mid);

    return reqShifts;
}


static void starPotentialAdaption(DutyCycle *dutyCycle, RequiredShift reqShifts)
{
    Shift   maxShift;
    Shift   shift;
    int16_t actMidShift;
    int16_t starPotentialAdaption;

    /* Determine by */
    maxShift  = calcMaxShifts(*dutyCycle);
    shift.min = reqShifts.firstMeasurement - maxShift.min;
    shift.max = reqShifts.secondMeasurement - maxShift.max;

    if (shift.max >= shift.min)
    {
        starPotentialAdaption  = satNegValues(shift.max - maxShift.mid);
        actMidShift            = satNegValues(shift.max - starPotentialAdaption);
        starPotentialAdaption += satNegValues(shift.min + actMidShift);
    }
    else
    {
        starPotentialAdaption  = satNegValues(shift.min - maxShift.mid);
        actMidShift            = satNegValues(shift.min - starPotentialAdaption);
        starPotentialAdaption += satNegValues(shift.max + actMidShift);
    }

    /* Add one to ensure correct rounding */
    starPotentialAdaption = (starPotentialAdaption + 1) >> 1;

    if (dutyCycle->mid > 0)
    {
        starPotentialAdaption = -starPotentialAdaption;
    }

    /* Apply Star Potential Adaption to the duty cycle */
    dutyCycle->min += starPotentialAdaption;
    dutyCycle->mid += starPotentialAdaption;
    dutyCycle->max += starPotentialAdaption;
}


static Shift calcMaxShifts(DutyCycle dutyCycle)
{
    const int16_t maxDutyCycle = 16383;
    Shift         maxShifts;
    maxShifts.min = maxDutyCycle - Ifx_Math_Abs_F16(dutyCycle.min);
    maxShifts.mid = maxDutyCycle - Ifx_Math_Abs_F16(dutyCycle.mid);
    maxShifts.max = maxDutyCycle - Ifx_Math_Abs_F16(dutyCycle.max);

    return maxShifts;
}


static Shift shifting(DutyCycle dutyCycle, RequiredShift reqShifts)
{
    Shift maxShift;
    Shift shift;

    /* Calculate new max shifts considering adapted star potential */
    maxShift = calcMaxShifts(dutyCycle);

    /* Shift short pulse to the left and long pulse to the right */
    shift.min = -Ifx_Math_Min_F16(satNegValues(reqShifts.firstMeasurement), maxShift.min);
    shift.max = Ifx_Math_Min_F16(satNegValues(reqShifts.secondMeasurement), maxShift.max);

    /* Shift mid pulse to the left or right depending on which measurement window is smaller */
    shift.mid = satNegValues(reqShifts.firstMeasurement - maxShift.min) - satNegValues(
        reqShifts.secondMeasurement - maxShift.max);

    return shift;
}


static void composeCompareValues(Modulator_Output *output, PulseIndex index, DutyCycle dutyCycle, Shift shift)
{
    output->compareValues[index.min]     = composeLowerCompareValue(dutyCycle.min, shift.min);
    output->compareValues[index.mid]     = composeLowerCompareValue(dutyCycle.mid, shift.mid);
    output->compareValues[index.max]     = composeLowerCompareValue(dutyCycle.max, shift.max);
    output->compareValues[index.min + 3] = composeUpperCompareValue(dutyCycle.min, shift.min);
    output->compareValues[index.mid + 3] = composeUpperCompareValue(dutyCycle.mid, shift.mid);
    output->compareValues[index.max + 3] = composeUpperCompareValue(dutyCycle.max, shift.max);
}


static uint16_t composeLowerCompareValue(uint16_t dutyCycle, int16_t shift)
{
    return (uint16_t)((int32_t)ONE_QUARTER_Q16 - (int32_t)(dutyCycle) + (int32_t)shift);
}


static uint16_t composeUpperCompareValue(uint16_t dutyCycle, int16_t shift)
{
    return (uint16_t)((int32_t)THREE_QUARTERS_Q16 + (int32_t)(dutyCycle) + (int32_t)shift);
}


static void calcTriggerTimes(Modulator *self, Modulator_Output *output, PulseIndex index)
{
    output->triggerTimes[0] = output->compareValues[index.mid + 3] - self->param->distanceFirstMeasurement;
    output->triggerTimes[1] = output->compareValues[index.mid + 3] + self->param->distanceSecondMeasurement;
}


static int16_t satNegValues(int16_t val)
{
    /* get factor according to the sign of the input value
     *  val <= 0: factor = 0
     *  val > 0: factor = 1
     */
    uint16_t factor = (uint16_t)(~(uint16_t)val) >> 15;

    return (int16_t)((int32_t)val * (int32_t)factor);
}


void Modulator_getOutput(Modulator *self, Modulator_Output *output)
{
    *output = self->output;
}


void Modulator_setModulationMethod(Modulator *self, ModulationMethod modulationMethod)
{
    self->param->modulationMethod = modulationMethod;
    setZeroVectorFactor(self, modulationMethod);
}
