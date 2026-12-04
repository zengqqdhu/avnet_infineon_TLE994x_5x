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
 * \file Ifx_MCLTypes.h
 * Header file for types used in the MCL by all MCL components.
 */

#ifndef IFX_MCLTYPES_H
#define IFX_MCLTYPES_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "Ifx_ComponentID.h"
#include "Ifx_Compiler.h"
#include "Ifx_ComponentVersion.h"
#include "Ifx_Math.h"

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/** Result codes for dynamic parameter set functions in MCL components.
 */
typedef enum Ifx_Result
{
    Ifx_Result_NoError            = 0,  /**< Value was written successfully. */
    Ifx_Result_InvalidValue       = 1,  /**< Value of written parameter is invalid. */
    Ifx_Result_ValueHigh          = 2,  /**< Value of written parameter is too high. */
    Ifx_Result_ValueLow           = 3,  /**< Value of written parameter is too low. */
    Ifx_Result_UnsupportedAccess  = 4,  /**< Access to parameter is not supported in current state. e.g. because motor 
                                             is running. */
    Ifx_Result_General            = 5,  /**< General error, e.g. option not implemented. */

} Ifx_Result;
/* *INDENT-ON* */

#endif /*IFX_MCLTYPES_H*/
