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
 * \file parameterService.h
 * \brief Parameter Service as part of Trace Handler for DTI
 */

#ifndef __parameterService_h																					
#define __parameterService_h

/***********************************************************************************************************************
 * HEADER FILES
 **********************************************************************************************************************/																				
#include "traceHandler_api.h"
#include "traceHandler.h"
#include "CLOCKdriver.h"

/**********************************************************************************************************************
 * MACROS
 **********************************************************************************************************************/

/**********************************************************************************************************************
* ENUMS
**********************************************************************************************************************/

/**********************************************************************************************************************
 * DATA STRUCTURES
 **********************************************************************************************************************/					

/***********************************************************************************************************************
* EXTERN DECLARATIONS
***********************************************************************************************************************/

/***********************************************************************************************************************
 * API Prototypes
 **********************************************************************************************************************/
TRCH_ERRORCODES_e TRCH_ParameterService(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_ParameterService_init(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_ParameterService_deinit(TRCH_buffer_t*,TRCH_buffer_t*);
uint32_t TRCH_ParameterService_isBufferIdle(void);
TRCH_ERRORCODES_e TRCH_ParameterService_getBufferEntry(TRCH_buffer_t* response);

/***********************************************************************************************************************
 * static inline Functions
 **********************************************************************************************************************/

#endif /* __parameterService_h */
