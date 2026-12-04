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
#include "Ifx_MDA_RefCurrentGen_F16.h"
#include "Ifx_MDA_RefCurrentGen_F16_private.h"

/* Math library includes */
#include "Ifx_Math_Abs.h"
#include "Ifx_Math_AddSat.h"
#include "Ifx_Math_CartToPolar.h"
#include "Ifx_Math_Cos.h"
#include "Ifx_Math_DivSat.h"
#include "Ifx_Math_Interp1DLut.h"
#include "Ifx_Math_Interp2DLut.h"
#include "Ifx_Math_Min.h"
#include "Ifx_Math_Mul.h"
#include "Ifx_Math_Sat.h"
#include "Ifx_Math_Sq.h"
#include "Ifx_Math_Sqrt.h"
#include "Ifx_Math_Sub.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Macros to define the component ID */
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_SOURCEID     ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_LIBRARYID    ((uint16_t)Ifx_ComponentID_LibraryID_mctrlDriveAlgorithm)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_MODULEID     (5U)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_COMPONENTID1 (0U)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_MAJOR   (2U)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_MINOR   (0U)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_PATCH   (0U)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_T       (4U)
#define IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_REV     (0U)

/* Macro defining the index to the last entry of 1D LUTs */
#define IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ENTRY           (IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE - 1)

/* Macro defining the amount of entries in the current and torque lookup tables */
#define IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE \
        (uint16_t)(((uint16_t)1 << IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS) + 1)

/* Macro defining at which table index of the field weakening current table the MTPA starts */
#define IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ROW \
        (IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE * (IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE - 1))

/* Macro defining the static maximum flux linkage (last entry of the max flux table) */
#define IFX_MDA_REFCURRENTGEN_F16_MAX_FLUX \
        (Ifx_MDA_RefCurrentGen_F16_maxFluxTable[IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ENTRY])

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Component ID */
static const Ifx_ComponentID      Ifx_MDA_RefCurrentGen_F16_componentID = {
    .sourceID     = IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_SOURCEID,
    .libraryID    = IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_MODULEID,
    .componentID1 = IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_MDA_REFCURRENTGEN_F16_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_MDA_RefCurrentGen_F16_componentVersion = {
    .major = IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_MAJOR,
    .minor = IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_MINOR,
    .patch = IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_PATCH,
    .t     = IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_T,
    .rev   = IFX_MDA_REFCURRENTGEN_F16_COMPONENTVERSION_REV
};

/* Current lookup tables for field weakening */
static const Ifx_Math_Interp2DLut_Type Ifx_MDA_RefCurrentGen_F16_dCurrentInterpLutFieldWeakening = {
    .data = &Ifx_MDA_RefCurrentGen_F16_dCurrentTable[0],
    .dimensionSize = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};
static const Ifx_Math_Interp2DLut_Type Ifx_MDA_RefCurrentGen_F16_qCurrentInterpLutFieldWeakening = {
    .data = &Ifx_MDA_RefCurrentGen_F16_qCurrentTable[0],
    .dimensionSize = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};

/* Current lookup tables for MTPA (last row of the field weakening tables) */
static const Ifx_Math_Interp1DLut_Type Ifx_MDA_RefCurrentGen_F16_dCurrentInterpLutMtpa = {
    .data = &Ifx_MDA_RefCurrentGen_F16_dCurrentTable[IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ROW],
    .size = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};
static const Ifx_Math_Interp1DLut_Type Ifx_MDA_RefCurrentGen_F16_qCurrentInterpLutMtpa = {
    .data = &Ifx_MDA_RefCurrentGen_F16_qCurrentTable[IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ROW],
    .size = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};

/* Dynamic torque limit lookup table for field weakening */
static const Ifx_Math_Interp2DLut_Type Ifx_MDA_RefCurrentGen_F16_dynamicTorqueInterpLutFieldWeakening = {
    .data = &Ifx_MDA_RefCurrentGen_F16_torqueTableFieldWeakening[0],
    .dimensionSize = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};

/* Static torque limit lookup table for field weakening (last row of the dynamic table) */
static const Ifx_Math_Interp1DLut_Type Ifx_MDA_RefCurrentGen_F16_staticTorqueInterpLutFieldWeakening = {
    .data = &Ifx_MDA_RefCurrentGen_F16_torqueTableFieldWeakening[IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ROW],
    .size = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};

/* Torque limit lookup table for MTPA */
static const Ifx_Math_Interp1DLut_Type Ifx_MDA_RefCurrentGen_F16_torqueInterpLutMtpa = {
    .data = &Ifx_MDA_RefCurrentGen_F16_torqueTableMtpa[0],
    .size = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};

/* Maximum flux linkage lookup table */
static const Ifx_Math_Interp1DLut_Type Ifx_MDA_RefCurrentGen_F16_maxFluxInterpLut = {
    .data = &Ifx_MDA_RefCurrentGen_F16_maxFluxTable[0],
    .size = IFX_MDA_REFCURRENTGEN_F16_LUT_SIZE,
    .shift = (15 - IFX_MDA_REFCURRENTGEN_F16_CFG_LUT_SIZE_BITS)
};
/* *INDENT-ON* */
/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/******************************************************************************/
/*--------------------------Function Implementations--------------------------*/
/******************************************************************************/
void Ifx_MDA_RefCurrentGen_F16_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_MDA_RefCurrentGen_F16_componentID;
}


void Ifx_MDA_RefCurrentGen_F16_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_MDA_RefCurrentGen_F16_componentVersion;
}


void Ifx_MDA_RefCurrentGen_F16_init(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_MDA_RefCurrentGen_F16_Param *param)
{
    /* Initialize pointer to parameter structure */
    self->param = param;

    /* Initialize members in self struct */
    self->maxTorque = Ifx_MDA_RefCurrentGen_F16_p_calcLorentzTorque(self, self->param->maxCurrentAmplitude);
    Ifx_MDA_RefCurrentGen_F16_p_assignDynFluxLimits(self, self->param->maxCurrentAmplitude);
    Ifx_MDA_RefCurrentGen_F16_p_initStatFluxLimits(self);
    Ifx_MDA_RefCurrentGen_F16_p_initFluxFilter(self);
    Ifx_MDA_RefCurrentGen_F16_p_initFeedbackPi(self);

    /* Initialize output variables */
    self->p_output.refCurrents.real = 0;
    self->p_output.refCurrents.imag = 0;
    self->p_output.limitedRefTorque = 0;
    self->p_output.turnOffBehavior  = Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcLorentzTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           qCurrent)
{
    return Ifx_Math_Mul_F16(self->param->permanentMagnetFlux, qCurrent);
}


void Ifx_MDA_RefCurrentGen_F16_p_assignDynFluxLimits(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           maxCurrentAmplitude)
{
    Ifx_Math_Fract16   minFlux;
    Ifx_Math_Fract16   maxFlux;
    Ifx_Math_Limit_F16 minFluxLimits;

    /* Calculate the minimum and maximum dynamic flux linkages*/
    minFlux = Ifx_MDA_RefCurrentGen_F16_p_calcMinFlux(self, maxCurrentAmplitude);
    maxFlux = Ifx_MDA_RefCurrentGen_F16_p_calcMaxFlux(maxCurrentAmplitude);

    /* Limit the minimum flux linkage by the static minimum flux linkage and the dynamic maximum flux linkage.
     * Note: - The maximum flux linkage is not limited because it is determined from monotonically increasing LUT.
     *       - The minimum flux linkage is directly calculated from motor parameters. Due to inaccuracies caused by the
     *         interpolation of the LUT, it must be limited to prevent it from being greater than the maximum flux
     *         linkage.
     */
    minFluxLimits = (Ifx_Math_Limit_F16) {
        .p_lowerLimit = IFX_MDA_REFCURRENTGEN_F16_CFG_MIN_FLUX_FW, .p_upperLimit = maxFlux
    };
    minFlux = Ifx_Math_Limit_F16_execute(&minFluxLimits, minFlux);

    /* Save the minimum and maximum dynamic flux linkages to the self struct */
    Ifx_Math_Limit_F16_setLowerLimit(&(self->dynFluxLimitsFieldWeakening), minFlux);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->dynFluxLimitsFieldWeakening), maxFlux);
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMinFlux(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           maxCurrentAmplitude)
{
    return self->param->permanentMagnetFlux - Ifx_Math_Mul_F16(self->param->directPhaseInd, maxCurrentAmplitude);
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMaxFlux(Ifx_Math_Fract16 maxCurrentAmplitude)
{
    return Ifx_Math_Interp1DLut_F16(maxCurrentAmplitude, Ifx_MDA_RefCurrentGen_F16_maxFluxInterpLut);
}


void Ifx_MDA_RefCurrentGen_F16_p_initStatFluxLimits(Ifx_MDA_RefCurrentGen_F16 *self)
{
    /* Initialize MTPA flux linkage limits */
    Ifx_Math_Limit_F16_setLowerLimit(&(self->fluxLimitsMtpa), IFX_MDA_REFCURRENTGEN_F16_CFG_MIN_FLUX_MTPA);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->fluxLimitsMtpa), IFX_MDA_REFCURRENTGEN_F16_MAX_FLUX);

    /* Initialize static field weakening flux linkage limits */
    Ifx_Math_Limit_F16_setLowerLimit(&(self->statFluxLimitsFieldWeakening),
        IFX_MDA_REFCURRENTGEN_F16_CFG_MIN_FLUX_FW);
    Ifx_Math_Limit_F16_setUpperLimit(&(self->statFluxLimitsFieldWeakening), IFX_MDA_REFCURRENTGEN_F16_MAX_FLUX);
}


void Ifx_MDA_RefCurrentGen_F16_p_initFluxFilter(Ifx_MDA_RefCurrentGen_F16 *self)
{
    Ifx_Math_LowPass1st_F16_init(&(self->fluxFilter));
    Ifx_Math_LowPass1st_F16_setTimeConstant_us(&(self->fluxFilter), self->param->fluxFilterTimeConstant);
    Ifx_Math_LowPass1st_F16_setSamplingTime_us(&(self->fluxFilter), IFX_MDA_REFCURRENTGEN_F16_CFG_SAMPLING_TIME);
    Ifx_Math_LowPass1st_F16_setPreviousValue(&(self->fluxFilter), IFX_MDA_REFCURRENTGEN_F16_MAX_FLUX);
}


void Ifx_MDA_RefCurrentGen_F16_p_initFeedbackPi(Ifx_MDA_RefCurrentGen_F16 *self)
{
    /* Set Q formats */
    Ifx_Math_Pi_F16_Qformats qFormats = {
        .qFormatError = Ifx_Math_FractQFormat_q15, .qFormatOutput = Ifx_Math_FractQFormat_q15
    };

    /* Initialize PI controller */
    Ifx_Math_Pi_F16_init(&(self->feedbackPi), qFormats);

    /* Initialize parameters */
    Ifx_Math_Pi_F16_setPropGain(&(self->feedbackPi), self->param->feedbackPiPropGain);
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->feedbackPi), self->param->feedbackPiIntegGainSamplingTime);

    /* Initialize limits */
    Ifx_Math_Pi_F16_setUpperLimit(&(self->feedbackPi), 0);
    Ifx_Math_Pi_F16_setLowerLimit(&(self->feedbackPi), Ifx_Math_Neg_F16(self->param->maxCurrentAmplitude));
}


void Ifx_MDA_RefCurrentGen_F16_execute(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           dcLinkVoltage,
    Ifx_Math_Fract16           voltageAmplitude)
{
    Ifx_Math_Fract16                 absRefTorque;
    Ifx_Math_Fract16                 maxVoltageAmplitude;
    Ifx_MDA_RefCurrentGen_F16_Output output;

    /* Determine reference currents for absolute values */
    absRefTorque        = Ifx_Math_Abs_F16(refTorque);
    maxVoltageAmplitude = Ifx_MDA_RefCurrentGen_F16_p_calcMaxVoltageAmplitude(dcLinkVoltage);
    output              = Ifx_MDA_RefCurrentGen_F16_p_calcRefCurrents(self,
        absRefTorque,
        speed,
        voltageAmplitude,
        maxVoltageAmplitude);

    /* After calculation with absolute values, add the correct sign to the outputs. */
    Ifx_MDA_RefCurrentGen_F16_p_setSign(&output, refTorque);

    /* Store results in self struct */
    self->p_output = output;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMaxVoltageAmplitude(Ifx_Math_Fract16 dcLinkVoltage)
{
    return Ifx_Math_Mul_F16(IFX_MATH_ONE_OVER_SQRT3_Q15, dcLinkVoltage);
}


Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcRefCurrents(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           voltageAmplitude,
    Ifx_Math_Fract16           maxVoltageAmplitude)
{
    Ifx_Math_Fract16                 flux;
    Ifx_MDA_RefCurrentGen_F16_Output output;

    /* Calculate d and q reference currents depending on calculation mode. */
    switch (self->param->calcMode)
    {
        case Ifx_MDA_RefCurrentGen_F16_CalcMode_mtpa:
            flux   = Ifx_MDA_RefCurrentGen_F16_p_calcAvailableFlux(self, speed, maxVoltageAmplitude);
            output = Ifx_MDA_RefCurrentGen_F16_p_calcMtpa(self, refTorque, flux);
            break;

        case Ifx_MDA_RefCurrentGen_F16_CalcMode_fieldWeakening:
            flux   = Ifx_MDA_RefCurrentGen_F16_p_calcAvailableFlux(self, speed, maxVoltageAmplitude);
            output = Ifx_MDA_RefCurrentGen_F16_p_calcFieldWeakening(self, refTorque, flux);
            break;

        case Ifx_MDA_RefCurrentGen_F16_CalcMode_fieldWeakeningWithFeedbackPi:
            flux   = Ifx_MDA_RefCurrentGen_F16_p_calcAvailableFlux(self, speed, maxVoltageAmplitude);
            output = Ifx_MDA_RefCurrentGen_F16_p_calcFieldWeakening(self, refTorque, flux);
            Ifx_MDA_RefCurrentGen_F16_p_applyFeedback(self, &output, voltageAmplitude, maxVoltageAmplitude);
            break;

        default:
            output = Ifx_MDA_RefCurrentGen_F16_p_calcZeroDCurrent(self, refTorque);
            break;
    }

    return output;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcAvailableFlux(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           speed,
    Ifx_Math_Fract16           maxVoltageAmplitude)
{
    Ifx_Math_Fract16 absSpeed;
    Ifx_Math_Fract16 flux;
    Ifx_Math_Fract16 filteredFlux;

    /* Calculate available flux linkage */
    absSpeed = Ifx_Math_Abs_F16(speed);
    flux     = Ifx_Math_DivSat_F16(maxVoltageAmplitude, absSpeed);

    /* Filter and limit flux linkage. It has to be filtered first to achieve a more correct mean value close to the
     * flux limits */
    filteredFlux = Ifx_Math_LowPass1st_F16_execute(&(self->fluxFilter), flux);

    return filteredFlux;
}


Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcMtpa(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           flux)
{
    Ifx_Math_Fract16                 limitedFlux;
    Ifx_Math_Fract16                 normFlux;
    Ifx_Math_Fract16                 normTorque;
    Ifx_MDA_RefCurrentGen_F16_Output output;

    /* Calculate and normalize available flux linkage */
    limitedFlux = Ifx_Math_Limit_F16_execute(&(self->fluxLimitsMtpa), flux);
    normFlux    = Ifx_MDA_RefCurrentGen_F16_p_normalizeFlux(&(self->fluxLimitsMtpa), limitedFlux);

    /* Limit and normalize reference torque */
    output.limitedRefTorque = Ifx_MDA_RefCurrentGen_F16_p_limitMtpaRefTorque(self, refTorque, normFlux);
    normTorque              =
        Ifx_Math_DivSat_F16(output.limitedRefTorque,
            Ifx_MDA_RefCurrentGen_F16_torqueTableMtpa[IFX_MDA_REFCURRENTGEN_F16_LUT_LAST_ENTRY]);

    /* Look up reference currents */
    output.refCurrents = Ifx_MDA_RefCurrentGen_F16_p_lookupMtpaRefCurrents(normTorque);

    /* Set turn-off behavior (It is always safe to turn off during MTPA operation as the field is never weakened to a
     * degree which could lead to recuperation)*/
    output.turnOffBehavior = Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe;

    return output;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_normalizeFlux(Ifx_Math_Limit_F16 *fluxLimits, Ifx_Math_Fract16 flux)
{
    Ifx_Math_Fract16 minFlux;
    Ifx_Math_Fract16 maxFlux;
    Ifx_Math_Fract16 biasedFlux;
    Ifx_Math_Fract16 biasedMaxFlux;

    /* Get minimum and maximum flux linkage */
    minFlux = Ifx_Math_Limit_F16_getLowerLimit(fluxLimits);
    maxFlux = Ifx_Math_Limit_F16_getUpperLimit(fluxLimits);

    /* Normalize flux */
    biasedFlux    = Ifx_Math_Sub_F16(flux, minFlux);
    biasedMaxFlux = Ifx_Math_Sub_F16(maxFlux, minFlux);

    return Ifx_Math_DivSat_F16(biasedFlux, biasedMaxFlux);
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_limitMtpaRefTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           normFlux)
{
    Ifx_Math_Fract16 staticTorqueLimit;
    Ifx_Math_Fract16 dynamicTorqueLimit;
    Ifx_Math_Fract16 torqueLimit;

    /* Determine the static and dynamic torque limits:
     *   - The static torque limit is determined from the dedicated MTPA torque limit table. This table stores the
     *     maximum torque along the MTPA hyperbola for given flux linkages
     *   - The dynamic torque limit is determined from the field weakening torque table. This table stores the maximum
     *     torque along the current limitation circles for given maximum current amplitudes and flux linkages. The last
     *     element of each row represents the intersection between the MTPA hyperbola and the current limitation circle.
     */
    staticTorqueLimit  = Ifx_Math_Interp1DLut_F16(normFlux, Ifx_MDA_RefCurrentGen_F16_torqueInterpLutMtpa);
    dynamicTorqueLimit = Ifx_Math_Interp2DLut_F16(IFX_MATH_FRACT16_MAX,
        self->param->maxCurrentAmplitude,
        Ifx_MDA_RefCurrentGen_F16_dynamicTorqueInterpLutFieldWeakening);
    torqueLimit = Ifx_Math_Min_F16(dynamicTorqueLimit, staticTorqueLimit);

    return Ifx_MDA_RefCurrentGen_F16_p_limitRefTorque(refTorque, torqueLimit);
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_limitRefTorque(Ifx_Math_Fract16 refTorque, Ifx_Math_Fract16 torqueLimit)
{
    Ifx_Math_Fract16 limitedRefTorque;

    if (refTorque > torqueLimit)
    {
        limitedRefTorque = torqueLimit;
    }
    else
    {
        limitedRefTorque = refTorque;
    }

    return limitedRefTorque;
}


Ifx_Math_CmpFract16 Ifx_MDA_RefCurrentGen_F16_p_lookupMtpaRefCurrents(Ifx_Math_Fract16 normTorque)
{
    Ifx_Math_CmpFract16 refCurrents;
    refCurrents.imag = Ifx_Math_Interp1DLut_F16(normTorque, Ifx_MDA_RefCurrentGen_F16_qCurrentInterpLutMtpa);
    refCurrents.real = Ifx_Math_Interp1DLut_F16(normTorque, Ifx_MDA_RefCurrentGen_F16_dCurrentInterpLutMtpa);

    return refCurrents;
}


Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcFieldWeakening(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           flux)
{
    Ifx_Math_Fract16                 limitedFlux;
    Ifx_Math_Fract16                 dynNormFlux;
    Ifx_Math_Fract16                 statNormFlux;
    Ifx_Math_Fract16                 normTorque;
    Ifx_MDA_RefCurrentGen_F16_Output output;

    /* Limit and normalize the available flux linkage */
    limitedFlux  = Ifx_Math_Limit_F16_execute(&(self->dynFluxLimitsFieldWeakening), flux);
    dynNormFlux  = Ifx_MDA_RefCurrentGen_F16_p_normalizeFlux(&(self->dynFluxLimitsFieldWeakening), limitedFlux);
    statNormFlux = Ifx_MDA_RefCurrentGen_F16_p_normalizeFlux(&(self->statFluxLimitsFieldWeakening), limitedFlux);

    /* Limit and normalize the reference torque.
     * Note: The dynamic torque limit is determined from the dynamic torque limit table (which is calculated depending
     * on the dynamically adjustable maximum current amplitude). It is used to limit the reference torque. To access it,
     * the flux linkage must be normalized by the dynamic flux linkage limits. The static torque limit is determined
     * from the static torque limit table (which is calculated at compile time for a fixed current amplitude). It is
     * used to normalize the limited reference torque to look up the reference currents in the respective statically
     * generated tables. To access it, the flux linkage must be normalized by the static flux linkage limits.
     */
    output.limitedRefTorque = Ifx_MDA_RefCurrentGen_F16_p_limitFieldWeakeningRefTorque(self, refTorque, dynNormFlux);
    normTorque              = Ifx_MDA_RefCurrentGen_F16_p_normalizeFieldWeakeningRefTorque(output.limitedRefTorque,
        statNormFlux);

    /* Look up reference currents */
    output.refCurrents = Ifx_MDA_RefCurrentGen_F16_p_lookupFieldWeakeningRefCurrents(normTorque, statNormFlux);

    /* Set turn-off behavior */
    if (flux < IFX_MDA_REFCURRENTGEN_F16_CFG_MIN_FLUX_MTPA)
    {
        output.turnOffBehavior = Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_potentialOvervoltage;
    }
    else
    {
        output.turnOffBehavior = Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe;
    }

    return output;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_limitFieldWeakeningRefTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque,
    Ifx_Math_Fract16           normFlux)
{
    Ifx_Math_Fract16 dynamicTorqueLimit = Ifx_Math_Interp2DLut_F16(normFlux,
        self->param->maxCurrentAmplitude,
        Ifx_MDA_RefCurrentGen_F16_dynamicTorqueInterpLutFieldWeakening);

    return Ifx_MDA_RefCurrentGen_F16_p_limitRefTorque(refTorque, dynamicTorqueLimit);
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_normalizeFieldWeakeningRefTorque(
    Ifx_Math_Fract16 refTorque,
    Ifx_Math_Fract16 normFlux)
{
    Ifx_Math_Fract16 staticTorqueLimit = Ifx_Math_Interp1DLut_F16(normFlux,
        Ifx_MDA_RefCurrentGen_F16_staticTorqueInterpLutFieldWeakening);

    return Ifx_Math_DivSat_F16(refTorque, staticTorqueLimit);
}


Ifx_Math_CmpFract16 Ifx_MDA_RefCurrentGen_F16_p_lookupFieldWeakeningRefCurrents(
    Ifx_Math_Fract16 normTorque,
    Ifx_Math_Fract16 normFlux)
{
    Ifx_Math_CmpFract16 refCurrents;
    refCurrents.real = Ifx_Math_Interp2DLut_F16(normTorque,
        normFlux,
        Ifx_MDA_RefCurrentGen_F16_dCurrentInterpLutFieldWeakening);
    refCurrents.imag = Ifx_Math_Interp2DLut_F16(normTorque,
        normFlux,
        Ifx_MDA_RefCurrentGen_F16_qCurrentInterpLutFieldWeakening);

    return refCurrents;
}


Ifx_MDA_RefCurrentGen_F16_Output Ifx_MDA_RefCurrentGen_F16_p_calcZeroDCurrent(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           refTorque)
{
    Ifx_MDA_RefCurrentGen_F16_Output output;

    /* Limit reference torque */
    output.limitedRefTorque = Ifx_MDA_RefCurrentGen_F16_p_limitRefTorque(refTorque, self->maxTorque);

    /* Calculate reference currents */
    output.refCurrents.imag = Ifx_Math_DivSat_F16(output.limitedRefTorque, self->param->permanentMagnetFlux);
    output.refCurrents.real = 0;

    /* Set turn-off behavior */
    output.turnOffBehavior = Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_safe;

    return output;
}


void Ifx_MDA_RefCurrentGen_F16_p_applyFeedback(
    Ifx_MDA_RefCurrentGen_F16        *self,
    Ifx_MDA_RefCurrentGen_F16_Output *output,
    Ifx_Math_Fract16                  voltageAmplitude,
    Ifx_Math_Fract16                  maxVoltageAmplitude)
{
    Ifx_Math_Fract16 feedback;

    /* Use output of feedback PI controller to modify reference currents */
    feedback = Ifx_MDA_RefCurrentGen_F16_p_executeFeedbackPi(self, output, voltageAmplitude, maxVoltageAmplitude);
    Ifx_MDA_RefCurrentGen_F16_p_adjustRefCurrents(self, output, feedback);
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_executeFeedbackPi(
    Ifx_MDA_RefCurrentGen_F16        *self,
    Ifx_MDA_RefCurrentGen_F16_Output *output,
    Ifx_Math_Fract16                  voltageAmplitude,
    Ifx_Math_Fract16                  maxVoltageAmplitude)
{
    Ifx_Math_Fract16 maxFeedbackValue;
    Ifx_Math_Fract16 voltageDiff;
    Ifx_Math_Fract16 feedbackValue;
    Ifx_Math_Fract16 integratorPreviousValue;

    /* Set lower limit of feedback PI to not exceed the maximum current amplitude.
     * Corner case: If the absolute value of the d current is greater than the maximum current amplitude (e.g. due to
     * inaccurate results from LUT), limit the feedback to 0. */
    maxFeedbackValue = Ifx_Math_Add_F16(self->param->maxCurrentAmplitude, output->refCurrents.real);

    if (maxFeedbackValue < 0)
    {
        maxFeedbackValue = 0;
    }

    Ifx_Math_Pi_F16_setLowerLimit(&(self->feedbackPi), Ifx_Math_Neg_F16(maxFeedbackValue));

    /* Calculate the difference between the voltage amplitude and limit to detect when the amplitude is greater than the
     * limit. */
    voltageDiff   = Ifx_Math_Sub_F16(maxVoltageAmplitude, voltageAmplitude);
    feedbackValue = Ifx_Math_Pi_F16_execute(&(self->feedbackPi), voltageDiff, Ifx_Math_Pi_F16_AntiWindupCtrl_no);

    /* Check for potential overvoltage */
    integratorPreviousValue = Ifx_Math_Pi_F16_getIntegPreviousValue(&(self->feedbackPi));

    if (integratorPreviousValue < 0)
    {
        /* If the previous value of the integrator is negative, it means that the feedback PI controller is trying to
         * reduce the d current. This could potentially lead to overvoltage when turning off. */
        output->turnOffBehavior = Ifx_MDA_RefCurrentGen_F16_TurnOffBehavior_potentialOvervoltage;
    }
    else
    {
        /* The turnOffBehavior is initially set depending on the flux linkage. Therefore, it is not overwritten here if
         * a potential overvoltage was already detected. */
    }

    return feedbackValue;
}


void Ifx_MDA_RefCurrentGen_F16_p_adjustRefCurrents(
    Ifx_MDA_RefCurrentGen_F16        *self,
    Ifx_MDA_RefCurrentGen_F16_Output *output,
    Ifx_Math_Fract16                  feedbackValue)
{
    Ifx_Math_Fract16 maxQCurrent;
    Ifx_Math_Fract16 adjustedQCurrent;

    /* Adjust d current */
    output->refCurrents.real = Ifx_Math_Add_F16(output->refCurrents.real, feedbackValue);

    /* Calculate the maximum q current according to the maximum current amplitude and the adjusted d current */
    maxQCurrent      = Ifx_MDA_RefCurrentGen_F16_p_calcMaxQCurrent(self->param->maxCurrentAmplitude,
        output->refCurrents.real);
    adjustedQCurrent = Ifx_MDA_RefCurrentGen_F16_p_calcAdjustedQCurrent(self, *output);

    if (adjustedQCurrent > maxQCurrent)
    {
        /* Set the q current to the maximum q current and adjust the limited reference torque accordingly */
        output->refCurrents.imag = maxQCurrent;
        output->limitedRefTorque = Ifx_MDA_RefCurrentGen_F16_calcTorque(self, output->refCurrents);
    }
    else
    {
        /* The adjusted q current is used and the limited reference torque remains constant. */
        output->refCurrents.imag = adjustedQCurrent;
    }
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcMaxQCurrent(
    Ifx_Math_Fract16 maxCurrentAmplitude,
    Ifx_Math_Fract16 dCurrent)
{
    Ifx_Math_Fract16 dCurrentSquared;
    Ifx_Math_Fract16 maxCurrentAmplitudeSquared;
    Ifx_Math_Fract16 maxQCurrentSquared;
    Ifx_Math_Fract16 maxQCurrent;

    /* Calculate q current by re-arranging the following equation: i_max^2 = i_d^2 + i_q^2 */
    dCurrentSquared            = Ifx_Math_Sq_F16(dCurrent);
    maxCurrentAmplitudeSquared = Ifx_Math_Sq_F16(maxCurrentAmplitude);
    maxQCurrentSquared         = Ifx_Math_Sub_F16(maxCurrentAmplitudeSquared, dCurrentSquared);

    /* Corner case: If the absolute value of the d current is greater than the maximum current amplitude (e.g. due to
     * inaccurate results from LUT), the q current is set to zero. */
    if (maxQCurrentSquared < 0)
    {
        maxQCurrent = 0;
    }
    else
    {
        maxQCurrent = Ifx_Math_Sqrt_F16(maxQCurrentSquared);
    }

    return maxQCurrent;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcAdjustedQCurrent(
    Ifx_MDA_RefCurrentGen_F16       *self,
    Ifx_MDA_RefCurrentGen_F16_Output output)
{
    Ifx_Math_Fract16 inductanceDiff;
    Ifx_Math_Fract16 reluctanceTerm;
    Ifx_Math_Fract16 denominator;
    Ifx_Math_Fract16 adjustedQCurrent;

    if (self->param->directPhaseInd < self->param->quadraturePhaseInd)
    {
        /* For salient PMSM, the torque depends on both the d and q current. Calculate the q current which is required
         * to keep the torque constant considering the adjusted d current. */
        inductanceDiff   = Ifx_Math_Sub_F16(self->param->directPhaseInd, self->param->quadraturePhaseInd);
        reluctanceTerm   = Ifx_Math_Mul_F16(inductanceDiff, output.refCurrents.real);
        denominator      = Ifx_Math_AddSat_F16(self->param->permanentMagnetFlux, reluctanceTerm);
        adjustedQCurrent = Ifx_Math_DivSat_F16(output.limitedRefTorque, denominator);
    }
    else
    {
        /* For non-salient PMSM, the torque depends only on the q current. Hence, the q current doesn't have to be
         * adjusted. */
        adjustedQCurrent = output.refCurrents.imag;
    }

    return adjustedQCurrent;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_calcTorque(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_Math_CmpFract16 dqCurrents)
{
    Ifx_Math_Fract16 lorentzTorque;
    Ifx_Math_Fract16 torque;

    /* Calculate Lorentz torque outside of if condition as it is relevant for either motor type */
    lorentzTorque = Ifx_MDA_RefCurrentGen_F16_p_calcLorentzTorque(self, dqCurrents.imag);

    if (self->param->directPhaseInd < self->param->quadraturePhaseInd)
    {
        Ifx_Math_Fract16 reluctanceTorque;

        /* Add reluctance torque if motor is salient */
        reluctanceTorque = Ifx_MDA_RefCurrentGen_F16_p_calcReluctanceTorque(self, dqCurrents);
        torque           = Ifx_Math_AddSat_F16(lorentzTorque, reluctanceTorque);
    }
    else
    {
        torque = lorentzTorque;
    }

    return torque;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_p_calcReluctanceTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_CmpFract16        dqCurrents)
{
    Ifx_Math_Fract16 inductanceDiff;
    Ifx_Math_Fract16 currentProduct;

    /* Calculate intermediate variables */
    inductanceDiff = Ifx_Math_Sub_F16(self->param->directPhaseInd, self->param->quadraturePhaseInd);
    currentProduct = Ifx_Math_Mul_F16(dqCurrents.real, dqCurrents.imag);

    return Ifx_Math_Mul_F16(inductanceDiff, currentProduct);
}


void Ifx_MDA_RefCurrentGen_F16_p_setSign(Ifx_MDA_RefCurrentGen_F16_Output *output, Ifx_Math_Fract16 refTorque)
{
    if (refTorque < 0)
    {
        output->refCurrents.imag = Ifx_Math_Neg_F16(output->refCurrents.imag);
        output->limitedRefTorque = Ifx_Math_Neg_F16(output->limitedRefTorque);
    }
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_calcLimitedTorque(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_CmpFract16        dqCurrents)
{
    Ifx_Math_Fract16 torque;
    Ifx_Math_Fract16 maxTorque;

    /* Calculate torque from currents */
    torque = Ifx_MDA_RefCurrentGen_F16_calcTorque(self, dqCurrents);

    /* Determine torque limits depending on the calculation mode */
    if (self->param->calcMode == Ifx_MDA_RefCurrentGen_F16_CalcMode_zeroDCurrent)
    {
        maxTorque = self->maxTorque;
    }
    else
    {
        /* Determine the maximum torque for the maximum current amplitude along the MTPA. It is determined from the
         * field weakening torque table. This table stores the maximum torque along the current limitation circles for
         * given maximum current amplitudes and flux linkages. The last element of each row represents the intersection
         * between the MTPA hyperbola and the current limitation circle. */
        maxTorque = Ifx_Math_Interp2DLut_F16(IFX_MATH_FRACT16_MAX,
            self->param->maxCurrentAmplitude,
            Ifx_MDA_RefCurrentGen_F16_dynamicTorqueInterpLutFieldWeakening);
    }

    if (torque > maxTorque)
    {
        torque = maxTorque;
    }
    else if (torque < Ifx_Math_Neg_F16(maxTorque))
    {
        torque = Ifx_Math_Neg_F16(maxTorque);
    }
    else
    {
        /* Do nothing */
    }

    return torque;
}


void Ifx_MDA_RefCurrentGen_F16_getOutput(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_MDA_RefCurrentGen_F16_Output *output)
{
    *output = self->p_output;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setCalcMode(
    Ifx_MDA_RefCurrentGen_F16         *self,
    Ifx_MDA_RefCurrentGen_F16_CalcMode calcMode)
{
    self->param->calcMode = calcMode;

    if (calcMode == Ifx_MDA_RefCurrentGen_F16_CalcMode_fieldWeakeningWithFeedbackPi)
    {
        Ifx_MDA_RefCurrentGen_F16_p_initFeedbackPi(self);
    }

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setPhaseRes(Ifx_MDA_RefCurrentGen_F16 *self, Ifx_Math_Fract16 phaseRes)
{
    self->param->phaseRes = phaseRes;

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setDirectPhaseInd(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           directPhaseInd)
{
    self->param->directPhaseInd = directPhaseInd;

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setQuadraturePhaseInd(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           quadraturePhaseInd)
{
    self->param->quadraturePhaseInd = quadraturePhaseInd;

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setPermanentMagnetFlux(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           permanentMagnetFlux)
{
    self->param->permanentMagnetFlux = permanentMagnetFlux;

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setMaxCurrentAmplitude(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16           maxCurrentAmplitude)
{
    self->param->maxCurrentAmplitude = maxCurrentAmplitude;

    /* Calculate maximum torque for zero d current mode */
    self->maxTorque = Ifx_MDA_RefCurrentGen_F16_p_calcLorentzTorque(self, maxCurrentAmplitude);

    /* Calculate dynamic minimum and maximum flux linkage for new maximum current amplitude*/
    Ifx_MDA_RefCurrentGen_F16_p_assignDynFluxLimits(self, maxCurrentAmplitude);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setFluxFilterTimeConstant(
    Ifx_MDA_RefCurrentGen_F16 *self,
    uint32_t                   fluxFilterTimeConstant)
{
    self->param->fluxFilterTimeConstant = fluxFilterTimeConstant;
    Ifx_Math_LowPass1st_F16_setTimeConstant_us(&(self->fluxFilter), fluxFilterTimeConstant);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setFeedbackPiPropGain(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16Q          propGain)
{
    self->param->feedbackPiPropGain = propGain;
    Ifx_Math_Pi_F16_setPropGain(&(self->feedbackPi), propGain);

    return Ifx_Result_NoError;
}


Ifx_Result Ifx_MDA_RefCurrentGen_F16_setFeedbackPiIntegGainSamplingTime(
    Ifx_MDA_RefCurrentGen_F16 *self,
    Ifx_Math_Fract16Q          integGainSamplingTime)
{
    self->param->feedbackPiIntegGainSamplingTime = integGainSamplingTime;
    Ifx_Math_Pi_F16_setIntegGainSamplingTime(&(self->feedbackPi), integGainSamplingTime);

    return Ifx_Result_NoError;
}


Ifx_MDA_RefCurrentGen_F16_CalcMode Ifx_MDA_RefCurrentGen_F16_getCalcMode(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->calcMode;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getPhaseRes(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->phaseRes;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getDirectPhaseInd(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->directPhaseInd;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getQuadraturePhaseInd(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->quadraturePhaseInd;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getPermanentMagnetFlux(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->permanentMagnetFlux;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getMaxCurrentAmplitude(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->maxCurrentAmplitude;
}


uint32_t Ifx_MDA_RefCurrentGen_F16_getFluxFilterTimeConstant(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->fluxFilterTimeConstant;
}


Ifx_Math_Fract16Q Ifx_MDA_RefCurrentGen_F16_getFeedbackPiPropGain(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->feedbackPiPropGain;
}


Ifx_Math_Fract16Q Ifx_MDA_RefCurrentGen_F16_getFeedbackPiIntegGainSamplingTime(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->param->feedbackPiIntegGainSamplingTime;
}


Ifx_Math_Fract16 Ifx_MDA_RefCurrentGen_F16_getMaxTorque(Ifx_MDA_RefCurrentGen_F16 *self)
{
    return self->maxTorque;
}
