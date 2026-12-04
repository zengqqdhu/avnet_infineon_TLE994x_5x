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
 * \file samplingService.h
 * \brief Sampling Service as part of Trace Handler for target interface
 */

#ifndef __samplingService_h																					
#define __samplingService_h

/***********************************************************************************************************************
 * HEADER FILES
 **********************************************************************************************************************/																				
#include "traceHandler_api.h"
#include "traceHandler.h"

/**********************************************************************************************************************
 * MACROS
 **********************************************************************************************************************/
#define TRCH_SERVICE_SAMPLING_SUBBLOCKSIZE (16)
#define TRCH_SERVICE_SAMPLING_DATABLOCK_MAX (TRCH_SERVICE_SAMPLING_DATABUFFER_MAX / TRCH_SERVICE_SAMPLING_SUBBLOCKSIZE )
#define TRCH_SERVICE_SAMPLING_TRIGGERPOS_100 (0x100UL)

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
TRCH_ERRORCODES_e TRCH_SamplingService(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_SamplingService_init(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_SamplingService_deinit(TRCH_buffer_t*,TRCH_buffer_t*);

void TRCH_SamplingService_ProcessSampling(void);
uint8_t TRCH_SamplingService_getNumBlocks(void);
void TRCH_SamplingService_releaseBuffer(void);

void TRCH_SamplingService_ReleaseSampling(void);
uint32_t TRCH_SamplingService_isReady(void);
TRCH_ERRORCODES_e TRCH_SamplingService_getBufferEntry( TRCH_buffer_t* response, uint8_t subblock);

/***********************************************************************************************************************
 * static inline Functions
 **********************************************************************************************************************/



#endif /* __samplingService_h */
