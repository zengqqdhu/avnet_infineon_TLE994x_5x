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
 * \file Ifx_Math_Interp2DLut.h
 * \brief Provides a function to perform linear interpolation in a 2-D look up table.
 */

#ifndef IFX_MATH_INTERP2DLUT_H
#define IFX_MATH_INTERP2DLUT_H
#include "Ifx_Math.h"

/**
 * Structure containing the 2 dimensional lookup table and its dimension size
 * Lookuptable is stored as a list (one dimensional array) with a new virtual
 * row starting after each "dimensionSize" elements in the list.
 */
typedef struct Ifx_Math_Interp2DLut_Type
{
    /**
     * Pointer to the array containing the data points
     */
    const Ifx_Math_Fract16 *data;

    /**
     * Number of elements in one dimension
     */
    uint16_t dimensionSize;

    /**
     * Coefficient defining the ratio between the resolution of the input and the resolution of the ordinate of the 2-D
     * lookup table, between 0 and 14. The shift is calculated as: 15 - LutBitSize
     */
    uint8_t shift;
}Ifx_Math_Interp2DLut_Type;

/**
 *  \brief Performs 16-bit interpolation on 2-D lookup table
 *
 *  This function returns the interpolated values of a 2-D lookup table using bilinear interpolation.
 *  The bilinear interpolation is calculated using the Ifx_Math_Interp1DLut_F16 function interpolating
 *  between the adjacent abscissa values and then interpolating between the resulting ordinate values.
 *
 *  If the value of the abscissa is bigger than the table size, the last value of
 *  the table is returned. This ensures a safe ordinate for LUT of equal length and width.
 *
 *  \param [in] x Abscissa value, between 0 and IFX_MATH_FRACT16_MAX
 *
 *  \param [in] y Ordinate value, between 0 and IFX_MATH_FRACT16_MAX
 *
 *  \param [in] table Structure containing the lookup table to interpolate
 *
 *  \return 16-bit interpolated value
 */
Ifx_Math_Fract16 Ifx_Math_Interp2DLut_F16(Ifx_Math_Fract16 x, Ifx_Math_Fract16 y, Ifx_Math_Interp2DLut_Type table);

#endif /*IFX_MATH_INTERP2DLUT_H*/
