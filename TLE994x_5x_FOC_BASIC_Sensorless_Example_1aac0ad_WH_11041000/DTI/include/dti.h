/*
 * Copyright (c) 2024 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/**
 * \file dti.h
 * \brief interface api for integration of for debug and tuning interface
 */

#ifndef _dti_interface_h
#define _dti_interface_h

 /***********************************************************************************************************************
 * HEADER FILES
 **********************************************************************************************************************/																				
#include <stdint.h>


/**********************************************************************************************************************
 * MACROS
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * DATA STRUCTURES
 **********************************************************************************************************************/					

/***********************************************************************************************************************
 * API Prototypes
 **********************************************************************************************************************/

void DTI_interface_init( void );
void DTI_interface_DU( void );
void DTI_interface_DD( void );
void DTI_interface_Process(void);

#endif /*_dti_interface_h*/
