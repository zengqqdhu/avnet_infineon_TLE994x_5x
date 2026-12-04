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
 * \file eventService.h
 * \brief Event Service as part of Trace Handler for target interface
 */

#ifndef __eventService_h																					
#define __eventService_h

/***********************************************************************************************************************
 * HEADER FILES
 **********************************************************************************************************************/																				
#include "traceHandler_api.h"
#include "traceHandler.h"

/**********************************************************************************************************************
 * MACROS
 **********************************************************************************************************************/
#if (TRCH_SERVICE_EVENT_CHANNEL_MAX > 32)
#error Maximum value of TRCH_SERVICE_EVENT_CHANNEL_MAX is 32
#endif

/**********************************************************************************************************************
* ENUMS
**********************************************************************************************************************/

/**********************************************************************************************************************
 * DATA STRUCTURES
 **********************************************************************************************************************/					

/***********************************************************************************************************************
* EXTERN DECLARATIONS
***********************************************************************************************************************/
extern uint32_t* TRCH_Event_EvOut;

/***********************************************************************************************************************
 * API Prototypes
 **********************************************************************************************************************/
TRCH_ERRORCODES_e TRCH_EventService(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_EventService_init(TRCH_buffer_t*,TRCH_buffer_t*);
TRCH_ERRORCODES_e TRCH_EventService_deinit(TRCH_buffer_t*,TRCH_buffer_t*);

void TRCH_EventService_Process(void);
uint32_t TRCH_EventService_isBufferIdle(void);
TRCH_ERRORCODES_e TRCH_EventService_getBufferEntry(TRCH_buffer_t* response);

/***********************************************************************************************************************
 * static inline Functions
 **********************************************************************************************************************/
static inline void TRCH_EventService_Register_EvOut( uint32_t* pointer )
{
	TRCH_Event_EvOut = pointer;
}


#endif /* __eventService_h */
