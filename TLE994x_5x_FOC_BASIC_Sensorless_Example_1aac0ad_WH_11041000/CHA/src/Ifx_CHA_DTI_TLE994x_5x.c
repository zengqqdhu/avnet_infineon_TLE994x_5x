/*
 * Copyright (c) 2025 Infineon Technologies AG. All Rights Reserved.
 *
 * Use of this file is subject to the terms of use agreed between (i) you or the company in which ordinary course of
 * business you are acting and (ii) Infineon Technologies AG, its affiliates or its licensees. If and as long as no
 * such terms of use are agreed, use of this file is subject to the Evaluation Software License Agreement distributed
 * along with this file within the software delivery package.
 *
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_CHA_DTI.h"
#include "Ifx_CHA_DTI_TLE994x_5x.h"

/* C standard library */
#include <stdint.h>
#include <stddef.h>

/* DTI library */
#include "dti.h"
#include "messageHandler_api.h"
#include "signalHandler_api.h"
#include "traceHandler_api.h"

/* Timestamp driver */
#include "TSdriver.h"

/* SDK */
#include "tle994x_5x_config.h"
#include "ifx_linuart.h"
#include "ifx_pdl.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Fast process timer has time unit of 50us -> target frequency is 20000 Hz.*/
#define IFX_CHA_DTI_TSDRIVER_TIMESCALE_HZ               (20000)

/* Macros to define the component ID */
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTID_SOURCEID     ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTID_LIBRARYID    ((uint16_t)Ifx_ComponentID_LibraryID_comHardwareAbstraction)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTID_MODULEID     (0U)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTID_COMPONENTID1 (0U)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_MAJOR   (0U)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_MINOR   (1U)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_PATCH   (0U)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_T       (4U)
#define IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_REV     (0U)

/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Get data from UART buffer
 */
static void Ifx_CHA_DTI_TLE994x_5x_bufferRead(Buffer *buffer, uint8_t *data);

/**
 * \brief Write data to UART buffer
 */
static void Ifx_CHA_DTI_TLE994x_5x_bufferWrite(Buffer *buffer, uint8_t data);

/* TODO: replace with pdl function when it is available */
static inline bool Ifx_CHA_DTI_TLE994x_5x_UART_isByteTransmitted(void);

/* With the pdl function 'ifx_linuart_tx_prepare' the UART connection does not work properly. TODO: replace with pdl
 * function when this is fixed. */
static inline void Ifx_CHA_DTI_TLE994x_5x_UART_txPrepare(uint8_t data);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
/* *INDENT-OFF* */
/* Component ID */
static const Ifx_ComponentID      Ifx_CHA_DTI_TLE994x_5x_componentID = {
    .sourceID     = IFX_CHA_DTI_TLE994X_5X_COMPONENTID_SOURCEID,
    .libraryID    = IFX_CHA_DTI_TLE994X_5X_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_CHA_DTI_TLE994X_5X_COMPONENTID_MODULEID,
    .componentID1 = IFX_CHA_DTI_TLE994X_5X_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_CHA_DTI_TLE994X_5X_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_CHA_DTI_TLE994x_5x_componentVersion = {
    .major = IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_MAJOR,
    .minor = IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_MINOR,
    .patch = IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_PATCH,
    .t     = IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_T,
    .rev   = IFX_CHA_DTI_TLE994X_5X_COMPONENTVERSION_REV
};
/* *INDENT-ON* */
/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
/* Buffers for UART handling */
Buffer receiveBuffer, sendBuffer;

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

/* polyspace-begin Custom:7.1 [Justified:Low] "Function names "DTI..." are fixed by external library (DTI)"
 * */
void DTI_phylayer_init(void)
{
    /* *INDENT-OFF* */
    const ifx_linuart_iss_t iss_reg_init = {
        .bit =
        {.EOFRBYT = LINUART_ISS_EOFRBYT_NOTSET,
         .EOFTBYT = LINUART_ISS_EOFTBYT_SET /* Set transfer interrupt bit */,
         .EOFRSEQ = LINUART_ISS_EOFRSEQ_NOTSET,
         .EOFTSEQ = LINUART_ISS_EOFTSEQ_NOTSET,
         .RXTGGLD = LINUART_ISS_RXTGGLD_NOTSET,
         .ERRSTART = LINUART_ISS_ERRSTART_NOTSET,
         .ERRSTOP = LINUART_ISS_ERRSTOP_NOTSET,
         .ERRCOLL = LINUART_ISS_ERRCOLL_NOTSET,
         .EOFBRK  = LINUART_ISS_EOFBRK_NOTSET,
         .EOFSYNC = LINUART_ISS_EOFSYNC_NOTSET,
         .EOFPID  = LINUART_ISS_EOFPID_NOTSET,
         .EOFCHKS = LINUART_ISS_EOFCHKS_NOTSET,
         .ERRBRK  = LINUART_ISS_ERRBRK_NOTSET,
         .ERRSYNC = LINUART_ISS_ERRSYNC_NOTSET,
         .ERRPID  = LINUART_ISS_ERRPID_NOTSET,
         .NORESP = LINUART_ISS_NORESP_NOTSET,
         .TMOF = LINUART_ISS_TMOF_NOTSET}
    };
    /* *INDENT-ON* */
    /* Write complete register instead of individual bits in order to ensure writing valid value to the register
     * (read/write access). Otherwise, in bitfield access, a read-modify-write is performed and unintended bits may be
     * modified. */
    LINUART->ISS.reg = iss_reg_init.reg;

    /* Initialize send and receive buffers */
    sendBuffer.startIndex    = 0U;
    sendBuffer.endIndex      = 0U;
    receiveBuffer.startIndex = 0U;
    receiveBuffer.endIndex   = 0U;
} /* end of void TARGETINTERFACE_phylayer_init()*/


uint32_t DTI_phylayer_bytesToRead(void)
{
    uint32_t retVal;

    if (receiveBuffer.startIndex == receiveBuffer.endIndex)
    {
        retVal = 0;
    }
    else
    {
        retVal = 1;
    }

    return retVal;
}


uint32_t DTI_phylayer_read(void)
{
    uint8_t data;
    Ifx_CHA_DTI_TLE994x_5x_bufferRead(&receiveBuffer, &data);

    return (uint32_t)data;
}


void DTI_phylayer_write(uint32_t data)
{
    Ifx_CHA_DTI_TLE994x_5x_bufferWrite(&sendBuffer, (uint8_t)data);
}


uint32_t DTI_TSdriver_getTimeStamp(void)
{
    return 0;
}


uint32_t DTI_TSdriver_getTimeStampScale(void)
{
    return 1;
}


uint32_t DTI_TSdriver_getTargetTime(void)
{
    return getRuntimeCounter();
}


uint32_t DTI_TSdriver_getTargetTimeScale(void)
{
    return IFX_CHA_DTI_TSDRIVER_TIMESCALE_HZ;
}


/* polyspace-end Custom:7.1 [Justified:Low] "Function names "DTI..." are fixed by external library (DTI)" */
void Ifx_CHA_DTI_TLE994x_5x_getByteFromUART(void)
{
    /* Check if end of received byte interrupt is set */
    if (ifx_linuart_intr_status_get(LINUART, IFX_LINUART_INTR_EOFRBYT) == IFX_LINUART_INTR_STATUS_OCCURRED)
    {
        const uint8_t data = (uint8_t)LINUART->RBANK0.bit.RDATA0;
        Ifx_CHA_DTI_TLE994x_5x_bufferWrite(&receiveBuffer, data);
        ifx_linuart_intr_status_clr(LINUART, IFX_LINUART_INTR_EOFRBYT);
    }
}


void Ifx_CHA_DTI_TLE994x_5x_sendByteToUART(void)
{
    uint8_t data;

    /* Check if transmit buffer is not busy and there is data to send */
    if ((Ifx_CHA_DTI_TLE994x_5x_UART_isByteTransmitted() == true)
        && (sendBuffer.startIndex != sendBuffer.endIndex))
    {
        Ifx_CHA_DTI_TLE994x_5x_bufferRead(&sendBuffer, &data);

        /* Prepare the data for transmission */
        Ifx_CHA_DTI_TLE994x_5x_UART_txPrepare(data);
    }
}


void Ifx_CHA_DTI_init(void)
{
    /* Initialize arbiter, router, link layer, physical layer */
    DTI_interface_init();
    MSGH_Polling_Init();
    TRCH_Init();

    /* TODO: Add the pdl function for setting the UART Baudrate, when it is available. */
}


void Ifx_CHA_DTI_process(void)
{
    DTI_interface_DD();                                             /* receive and process UART frames */
    (void)TRCH_ProcessTrace();
    (void)MSGH_Polling_ProcessMessage();                            /* process UART frames and call
                                                                     * ParameterHandler */
    DTI_interface_DU();                                             /* send UART frames */
}


/* Function to get the component ID */
void Ifx_CHA_DTI_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_CHA_DTI_TLE994x_5x_componentID;
}


/* Function to get the component version */
void Ifx_CHA_DTI_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_CHA_DTI_TLE994x_5x_componentVersion;
}


static void Ifx_CHA_DTI_TLE994x_5x_bufferWrite(Buffer *buffer, uint8_t data)
{
    /* Store data in the buffer */
    buffer->data[buffer->endIndex] = data;

    /* Reset the end index if reached the end of the buffer */
    if (buffer->endIndex == (IFX_CHA_DTI_BUFFER_SIZE - 1))
    {
        buffer->endIndex = 0;
    }
    else
    {
        buffer->endIndex++;
    }
}


static void Ifx_CHA_DTI_TLE994x_5x_bufferRead(Buffer *buffer, uint8_t *data)
{
    /* Get the oldest value from the data buffer */
    *data = buffer->data[buffer->startIndex];

    /* Reset the start index if reached the end of the buffer */
    if (buffer->startIndex == (IFX_CHA_DTI_BUFFER_SIZE - 1))
    {
        buffer->startIndex = 0;
    }
    else
    {
        buffer->startIndex++;
    }
}


/* polyspace-begin Custom:7.1 [Justified:Low] "Function names "TRCH..." are fixed by external library (DTI)" */

/** Dummy Implementation of sampling service API
 */
const void *TRCH_getSignalptr(uint32_t idx_target)
{
    (void)idx_target;

    return NULL;
}


/** Dummy Implementation of sampling service API
 */
TRCH_SignalType_t TRCH_getSignalType(uint32_t trch_signal)
{
    (void)trch_signal;

    return TRCH_SignalType_16bit;
}


static inline bool Ifx_CHA_DTI_TLE994x_5x_UART_isByteTransmitted(void)
{
    bool result = false;

    if (LINUART->GLOBSTAT.bit.TBSY == (uint32_t)LINUART_GLOBSTAT_TBSY_NOTOCCURRING)
    {
        result = true;
    }

    return result;
}


static inline void Ifx_CHA_DTI_TLE994x_5x_UART_txPrepare(uint8_t data)
{
    LINUART->UARTCTRL.bit.TCNTHD = 0;          /* length = 1 byte */
    LINUART->TBANK0.bit.TDATA0   = data;       /* fill LSB TXBuffer */
    LINUART->UARTTRG.bit.TXTRGSW = 1;          /* start transmit */
}


/* polyspace-end Custom:7.1 [Justified:Low] "Function names "TRCH..." are fixed by external library (DTI)" */
