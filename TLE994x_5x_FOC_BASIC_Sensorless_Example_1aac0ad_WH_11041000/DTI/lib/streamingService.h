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
 * \file streamingService.h
 * \brief Streaming Service as part of Trace Handler for target interface
 */

#ifndef __streamingService_h																					
#define __streamingService_h

/***********************************************************************************************************************
 * HEADER FILES
 **********************************************************************************************************************/																				
#include "traceHandler_api.h"
#include "traceHandler.h"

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
TRCH_ERRORCODES_e TRCH_StreamingService(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_StreamingService_init(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_StreamingService_deinit(TRCH_buffer_t*,TRCH_buffer_t*);

/***********************************************************************************************************************
 * static inline Functions
 **********************************************************************************************************************/



#endif /* __streamingService_h */
