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
 * \file Ifx_MS_SimpleAsFOC.h
 * \brief ToDo
 */

#ifndef IFX_MS_SIMPLE_AS_FOC_H
#define IFX_MS_SIMPLE_AS_FOC_H

#include "Ifx_MS_SimpleAsFOC_types.h"

extern void Ifx_MS_SimpleAsFOC_init(
    Ifx_MS_SimpleAsFOC                  *self,
    mha_t                               *mha,
    Ifx_MS_SimpleAsFOC_Param            *param,
    Ifx_MS_SimpleAsFOC_ParamComposition *paramComposition);
extern void Ifx_MS_SimpleAsFOC_executeSlow(Ifx_MS_SimpleAsFOC *self);
extern void Ifx_MS_SimpleAsFOC_executeFast(Ifx_MS_SimpleAsFOC *self);
extern bool Ifx_MS_SimpleAsFOC_isMotorRunning(const Ifx_MS_SimpleAsFOC *self);
extern void Ifx_MS_SimpleAsFOC_setErrorState(
    Ifx_MS_SimpleAsFOC           *self,
    Ifx_MS_SimpleAsFOC_ErrorState errorState);
static inline void Ifx_MS_SimpleAsFOC_startOfPWMCycleCallback(Ifx_MS_SimpleAsFOC *self)
{
    self->p_previousCurrentReconstructionInfo = self->p_appliedCurrentReconstructionInfo;
    self->p_appliedCurrentReconstructionInfo  = self->p_nextCurrentReconstructionInfo;
}


/* Setter */
Ifx_Result Ifx_MS_SimpleAsFOC_setSpeedPiPropGain(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16Q speedPiPropGain);
Ifx_Result Ifx_MS_SimpleAsFOC_setSpeedPiIntegGain(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16Q speedPiIntegGain);
Ifx_Result Ifx_MS_SimpleAsFOC_setRefTorqueUpperLimit(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16 refTorqueUpperLimit);
Ifx_Result Ifx_MS_SimpleAsFOC_setRefTorqueLowerLimit(Ifx_MS_SimpleAsFOC *self, Ifx_Math_Fract16 refTorqueLowerLimit);

#endif /* IFX_MS_SIMPLE_AS_FOC_H */
