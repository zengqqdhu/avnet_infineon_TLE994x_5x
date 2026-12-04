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
 * \file Ifx_CHA_DTI_TLE994x_5x.h
 * \brief Hardware driver for DTI on TLE994x_5x
 */

#ifndef IFX_CHA_DTI_TLE994X_5X_H
#define IFX_CHA_DTI_TLE994X_5X_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_CHA_DTI.h"

/* SDK */
#include "stdint.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define IFX_CHA_DTI_BUFFER_SIZE 64

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
typedef struct
{
    uint16_t startIndex;
    uint16_t endIndex;
    uint8_t  data[IFX_CHA_DTI_BUFFER_SIZE];
} Buffer;

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
extern Buffer receiveBuffer, sendBuffer;

/******************************************************************************/
/*-------------------------Public Unit Specification--------------------------*/
/******************************************************************************/
void Ifx_CHA_DTI_TLE994x_5x_getByteFromUART(void);
void Ifx_CHA_DTI_TLE994x_5x_sendByteToUART(void);

/**
 *  \brief Initialize the physical layer.
 *
 */
void DTI_phylayer_init(void);

/**
 *  \brief Get the number of bytes left to read from the physical layer.
 *
 *  \return Number of bytes left to read
 */
uint32_t DTI_phylayer_bytesToRead(void);

/**
 *  \brief Read a byte from the phisical layer.
 *
 *  \return Byte data
 */
uint32_t DTI_phylayer_read(void);

/**
 *  \brief Write a byte into the physical layer.
 *
 *  \param[in] data Byte to write
 */
void DTI_phylayer_write(uint32_t data);

#endif /* IFX_CHA_DTI_TLE994X_5X_H */
