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

#include "Ifx_FHA_TbStreaming.h"
#include "Ifx_FHA_TbStreaming_TLE994x_5x_Cfg.h"

/* SDK */
#include "tle994x_5x_config.h"
#include "ifx_ssc.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* Maximum number of 16-Bit TX channels */
#define IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_16_BIT_MAX 16

/* Minimum number of 16-Bit TX channels */
#define IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_16_BIT_MIN 1

/* Maximum number of 8-Bit TX channels */
#define IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_8_BIT_MAX  8

/* Minimum number of 8-Bit TX channels */
#define IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_8_BIT_MIN  0

#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT < \
     IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_16_BIT_MIN)
#error Number of configured 16-Bit TbStreaming TX channels is lower than the minimum!
#elif (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT > \
       IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_16_BIT_MAX)
#error Number of configured 16-Bit TbStreaming TX channels is higher than the maximum!
#elif (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT < \
       IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_8_BIT_MIN)
#error Number of configured 8-Bit TbStreaming TX channels is lower than the minimum!
#elif (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > \
       IFX_FHA_TBSTREAMING_TLE994X_5X_NUMBER_TX_CHANNELS_8_BIT_MAX)
#error Number of configured 8-Bit TbStreaming TX channels is higher than the maximum!
#endif

/* Number of words in the TbStreaming TX buffer */
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)

#define IFX_FHA_TBSTREAMING_TX_NUM_WORDS                    \
        IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT + \
        IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT
#else
#define IFX_FHA_TBSTREAMING_TX_NUM_WORDS \
        IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT
#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U) */
/* *INDENT-OFF* */

/* Macros to define the component ID */
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_SOURCEID    \
 ((uint8_t)Ifx_ComponentID_SourceID_infineonTechnologiesAG)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_LIBRARYID   \
 ((uint16_t)Ifx_ComponentID_LibraryID_mctrlHardwareAbstraction)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_MODULEID     (0U)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_COMPONENTID1 (1U)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_COMPONENTID2 ((uint8_t)Ifx_ComponentID_ComponentID2_basic)

/* Macros to define the component version */
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_MAJOR   (0U)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_MINOR   (1U)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_PATCH   (0U)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_T       (4U)
#define IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_REV     (0U)


/******************************************************************************/
/*-----------------------Static Function Prototypes---------------------------*/
/******************************************************************************/

/**
 * \brief Prepare TX data for transmission via tracebox streaming interface.
 *
 */
static void Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData(void);

/**
 * \brief Prepare the 16-Bit TX data for transmission.
 *
 */
static void Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData16b(void);

#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)
/**
 * \brief Prepare the 8-Bit TX data for transmission.
 *
 */
static void Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData8b(void);
#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U) */
/**
* \brief Initialize TX data pointers with defined initial pointer.
 *
 *        This prevents from NULL pointer exceptions if TX data pointers are accessed.
 *        Make sure TX pointers point somewhere valid initially.
 */
static void Ifx_FHA_TbStreaming_TLE994x_5x_initDataPointers(void);

/**
 * \brief Starts the transmission of prepared Tracebox streaming data via the SSC peripheral.
 *
 * This function formats the 16-bit TX buffer data into the SSC transmit buffer structure,
 * writes the data to the SSC hardware using the SDK, enables the transmit buffer empty interrupt,
 * and initiates the SSC transmission. It also sets up the buffer index counter for additional
 * data transfers via interrupt service routines.
 */
static void Ifx_FHA_TbStreaming_TLE994x_5x_StartTransmission(void);

/**
 * \brief Assemble a 32-bit value from two 16-bit values which are located in the TX buffer
 * and provide it to the caller.
 */
static inline uint32_t Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(
    uint8_t hiWordIndex,
    uint8_t loWordIndex);

/**
 * \brief Handle the SSC interrupt for TLE994x_5x Tracebox streaming.
 */
void SSC_0_Handler(void);
/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/

/* Component ID */
static const Ifx_ComponentID      Ifx_FHA_TbStreaming_TLE994x_5x_componentID = {
    .sourceID     = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_SOURCEID,
    .libraryID    = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_LIBRARYID,
    .moduleID     = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_MODULEID,
    .componentID1 = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_COMPONENTID1,
    .componentID2 = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTID_COMPONENTID2,
};

/* Component Version */
static const Ifx_ComponentVersion Ifx_FHA_TbStreaming_TLE994x_5x_componentVersion = {
    .major = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_MAJOR,
    .minor = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_MINOR,
    .patch = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_PATCH,
    .t     = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_T,
    .rev   = IFX_FHA_TBSTREAMING_TLE994X_5X_COMPONENTVERSION_REV
};
/* *INDENT-ON* */
/* TX data from DUT buffer */
uint16_t Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TX_NUM_WORDS];

#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)

/* Having a separate uint8 array is a work around. It is not needed when MTB takes care of word alignment. */
static uint8_t *Ifx_FHA_TbStreaming_g_txPointers_8Bit[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT];
#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U) */
/* Dummy pointer target used to make sure that TX pointers point somewhere valid initially */
uint16_t        Ifx_FHA_TbStreaming_TLE994x_5x_g_sampleCounter = 0U;

/* Index indicating the current transmission chunk of the txBuffer for SSC streaming. Used to track which group of
 * packed buffer elements should be transmitted next via SSC, typically updated by the SSC interrupt handler as each
 * chunk is sent. Reset to 0 when all chunks have been transmitted.
 */
__USED static volatile uint8_t Ifx_FHA_TbStreaming_TLE994x_5x_txChunkIndex = 0U;

/******************************************************************************/
/*-----------------------Public Variables/Constants---------------------------*/
/******************************************************************************/
__USED volatile uint16_t *Ifx_FHA_TbStreaming_g_txPointers[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT];

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
void Ifx_FHA_TbStreaming_init(void)
{
    Ifx_FHA_TbStreaming_TLE994x_5x_initDataPointers();
}


/* Function to get the component ID */
void Ifx_FHA_TbStreaming_getID(const Ifx_ComponentID **componentID)
{
    *componentID = &Ifx_FHA_TbStreaming_TLE994x_5x_componentID;
}


/* Function to get the component version */
void Ifx_FHA_TbStreaming_getVersion(const Ifx_ComponentVersion **componentVersion)
{
    *componentVersion = &Ifx_FHA_TbStreaming_TLE994x_5x_componentVersion;
}


static void Ifx_FHA_TbStreaming_TLE994x_5x_initDataPointers(void)
{
    uint32_t i;

    /* Make sure TX pointers point somewhere valid initially */
    for (i = 0U; i < IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT; i++)
    {
        Ifx_FHA_TbStreaming_g_txPointers[i] = &Ifx_FHA_TbStreaming_TLE994x_5x_g_sampleCounter;
    }

#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)

    for (i = 0U; i < IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT; i++)
    {
        Ifx_FHA_TbStreaming_g_txPointers_8Bit[i] = (uint8_t *)&Ifx_FHA_TbStreaming_TLE994x_5x_g_sampleCounter;
    }

#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U) */
}


void Ifx_FHA_TbStreaming_setTxPtr16b(uint8_t channel, uint16_t *target)
{
    if (channel < IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT)
    {
        Ifx_FHA_TbStreaming_g_txPointers[channel] = target;
    }
}


#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)
void Ifx_FHA_TbStreaming_setTxPtr8b(uint8_t channel, uint8_t *target)
{
    uint8_t arrayIndex;
    uint8_t offset;
    offset = IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT;

    if (channel >= offset)
    {
        arrayIndex = channel - offset;

        if (arrayIndex < IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT)
        {
            Ifx_FHA_TbStreaming_g_txPointers_8Bit[arrayIndex] = target;
        }
        else /* channel number to high. Do nothing.*/
        {}
    }
    else     /* channel number to low. Do nothing.*/
    {}
}


#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U) */
static void Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData(void)
{
    Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData16b();
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)
    Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData8b();
#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)*/
}


/* polyspace-begin CODE-METRICS:VOCF [Justified:Low] "Runtime optimized unrolled loop. Length is adapted with
 * user-configured preprocessor define. The function is still simple and thus easily maintainable." */
static void Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData16b(void)
{
    /* The following assignments are unrolled due to performance reasons. */
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 1U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[0] = *Ifx_FHA_TbStreaming_g_txPointers[0];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 2U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[1] = *Ifx_FHA_TbStreaming_g_txPointers[1];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 3U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[2] = *Ifx_FHA_TbStreaming_g_txPointers[2];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 4U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[3] = *Ifx_FHA_TbStreaming_g_txPointers[3];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 5U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[4] = *Ifx_FHA_TbStreaming_g_txPointers[4];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 6U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[5] = *Ifx_FHA_TbStreaming_g_txPointers[5];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 7U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[6] = *Ifx_FHA_TbStreaming_g_txPointers[6];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 8U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[7] = *Ifx_FHA_TbStreaming_g_txPointers[7];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 9U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[8] = *Ifx_FHA_TbStreaming_g_txPointers[8];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 10U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[9] = *Ifx_FHA_TbStreaming_g_txPointers[9];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 11U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[10] = *Ifx_FHA_TbStreaming_g_txPointers[10];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 12U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[11] = *Ifx_FHA_TbStreaming_g_txPointers[11];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 13U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[12] = *Ifx_FHA_TbStreaming_g_txPointers[12];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 14U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[13] = *Ifx_FHA_TbStreaming_g_txPointers[13];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 15U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[14] = *Ifx_FHA_TbStreaming_g_txPointers[14];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT >= 16U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[15] = *Ifx_FHA_TbStreaming_g_txPointers[15];
#endif
}


#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U)

/* polyspace-begin CODE-METRICS:VOCF [Justified:Low] "Runtime optimized unrolled loop. Length is adapted with
 * user-configured preprocessor define. The function is still simple and thus easily maintainable." */
static void Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData8b(void)
{
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 1U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT] =
        (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[0];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 2U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            1U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[1];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 3U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            2U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[2];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 4U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            3U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[3];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 5U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            4U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[4];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 6U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            5U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[5];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 7U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            6U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[6];
#endif
#if (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT >= 8U)
    Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_16_BIT +
                                            7U] = (uint16_t)*Ifx_FHA_TbStreaming_g_txPointers_8Bit[7];
#endif
}


#endif /* (IFX_FHA_TBSTREAMING_TLE994X_5X_CFG_TX_CHANNELS_8_BIT > 0U) */

/* polyspace-end CODE-METRICS:VOCF [Justified:Low] "Runtime optimized unrolled loop. Length is adapted with
 * user-configured preprocessor define. The function is still simple and thus easily maintainable." */
void Ifx_FHA_TbStreaming_tick(void)
{
    Ifx_FHA_TbStreaming_TLE994x_5x_prepareTxData();
    Ifx_FHA_TbStreaming_TLE994x_5x_g_sampleCounter++;
    Ifx_FHA_TbStreaming_TLE994x_5x_StartTransmission();
}


static inline uint32_t Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(
    uint8_t hiWordIndex,
    uint8_t loWordIndex)
{
    uint32_t retVal;
    retVal  = (uint32_t)Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[hiWordIndex] << 16;
    retVal |= Ifx_FHA_TbStreaming_TLE994x_5x_txBuffer[loWordIndex];

    return retVal;
}


static void Ifx_FHA_TbStreaming_TLE994x_5x_StartTransmission(void)
{
    ifx_ssc_tx_buf_t tx_buf;

    /* Prepare transmit buffer using data layout */
    tx_buf.tb_lsb = Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(2, 3);
    tx_buf.tb_msb = Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(0, 1);

    /* Additional 2 times 4 channels to send via ISR */
    Ifx_FHA_TbStreaming_TLE994x_5x_txChunkIndex = 2;

    /* Write to SSC TX buffer using SDK */
    ifx_ssc_tx_val_set(SSC, &tx_buf);

    /* Enable TX buffer empty interrupt using SDK */
    ifx_ssc_intr_en(SSC, IFX_SSC_INTR_TIR);

    /* Start transmission using SDK */
    ifx_ssc_master_tx_start(SSC);
}


/* polyspace-begin Custom:7.1 [Justified:Low] "Predefined name for ISR must be kept for compatibility reasons." */
__USED void SSC_0_Handler(void)
{
    ifx_ssc_tx_buf_t tx_buf;

    switch (Ifx_FHA_TbStreaming_TLE994x_5x_txChunkIndex)
    {
        case 2:
            tx_buf.tb_lsb = Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(6, 7);
            tx_buf.tb_msb = Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(4, 5);

            /* Write to SSC TX buffer using SDK */
            ifx_ssc_tx_val_set(SSC, &tx_buf);
            Ifx_FHA_TbStreaming_TLE994x_5x_txChunkIndex = 1;

            /* Start transmission using SDK */
            ifx_ssc_master_tx_start(SSC);
            break;

        case 1:
            tx_buf.tb_lsb = Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(10, 11);
            tx_buf.tb_msb = Ifx_FHA_TbStreaming_TLE994x_5x_assembleTxBufferContent(8, 9);

            /* Write to SSC TX buffer using SDK */
            ifx_ssc_tx_val_set(SSC, &tx_buf);
            Ifx_FHA_TbStreaming_TLE994x_5x_txChunkIndex = 0;

            /* Disable TX buffer empty interrupt using SDK */
            ifx_ssc_intr_dis(SSC, IFX_SSC_INTR_TIR);

            /* Start transmission using SDK */
            ifx_ssc_master_tx_start(SSC);
            break;

        case 0:
            {} break;

        default:
            /* Default case */
            break;
    }
}


/* polyspace-end Custom:7.1 [Justified:Low] "Predefined name for ISR must be kept for compatibility reasons." */
