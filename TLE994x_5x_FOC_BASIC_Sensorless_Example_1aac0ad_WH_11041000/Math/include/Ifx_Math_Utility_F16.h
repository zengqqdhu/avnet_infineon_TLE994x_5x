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
 * \file Ifx_Math_Utility_F16.h
 * Module containing all the utility functions
 */

#ifndef IFX_MATH_UTILITY_F16_H
#define IFX_MATH_UTILITY_F16_H

#include "Ifx_ComponentID.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_Math_Min.h"
#include "Ifx_Math_Max.h"

/**
 *  \brief Returns the component ID
 *
 *  \param [out] componentID Pointer to a pointer to store the address of the component ID
 */
void Ifx_Math_Utility_F16_getID(const Ifx_ComponentID **componentID);

/**
 *  \brief Returns the component version
 *
 *  \param [out] componentVersion Pointer to a pointer to store the address of the component version
 */
void Ifx_Math_Utility_F16_getVersion(const Ifx_ComponentVersion **componentVersion);

#endif /*IFX_MATH_UTILITY_F16_H*/
