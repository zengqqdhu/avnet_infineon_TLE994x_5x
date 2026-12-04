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
 * \file messageHandler.c
 * \brief Messager Handler for target interface
 */

/***********************************************************************************************************************
 * HEADER FILES
 **********************************************************************************************************************/																				
#include <stdint.h>
#include <stdbool.h>
#include "platform.h"
#include "messageHandler.h"
#include "targetInterface.h"
#include "sdoService.h"

/***********************************************************************************************************************
 * LOCAL DATA
 **********************************************************************************************************************/
static SDOSERVICE_buffer_t MSGH_SDO_request_buffer;
static SDOSERVICE_buffer_t MSGH_SDO_response_buffer;

/***********************************************************************************************************************
 * FUNCTIONS
 **********************************************************************************************************************/	
static inline void MSGH_Init(void)
{
	DTI_arbiter_setPortRX(DTI_PORT_MessageHander, &MSGH_SDO_request_buffer, sizeof(MSGH_SDO_request_buffer)); 
	DTI_arbiter_setPortTX(DTI_PORT_MessageHander, &MSGH_SDO_response_buffer, sizeof(MSGH_SDO_response_buffer)); 
}

static inline void MSGH_Callback_ProcessMessage(DTI_port_t *port)
{ 
	(void)port;
	SDOSERVICE_ProcessRequest( &MSGH_SDO_request_buffer, &MSGH_SDO_response_buffer);
	DTI_arbiter_setReadyPortRX(DTI_PORT_MessageHander);
	DTI_arbiter_setReadyPortTX(DTI_PORT_MessageHander);
}

void MSGH_Callback_Init(void)
{
	MSGH_Init();
/* Use callback after buffer has been received */
	DTI_arbiter_setCallbackPortRX(DTI_PORT_MessageHander, MSGH_Callback_ProcessMessage);
}

void MSGH_Polling_Init(void)
{
	MSGH_Init();
	DTI_arbiter_setCallbackPortRX(DTI_PORT_MessageHander, NULL);
}

uint32_t MSGH_Polling_ProcessMessage(void)
{
	int32_t message_length;
	
	message_length = DTI_arbiter_getLengthPortRX(DTI_PORT_MessageHander);
	if( message_length > 0 )
	{ /* new message received */
 		SDOSERVICE_ProcessRequest( &MSGH_SDO_request_buffer, &MSGH_SDO_response_buffer);
		DTI_arbiter_setReadyPortRX(DTI_PORT_MessageHander);
		DTI_arbiter_setReadyPortTX(DTI_PORT_MessageHander);
	}
	else{/*do nothing*/}	
	
	return message_length;
}

