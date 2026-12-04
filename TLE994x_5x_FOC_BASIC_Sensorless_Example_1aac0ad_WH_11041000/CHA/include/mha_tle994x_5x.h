#ifndef MHA_TLE994x_5x_H
#define MHA_TLE994x_5x_H

#include "mha_types.h"

#include "ifx_pdl.h"

/**
 * CSA gain options
 */
typedef enum Ifx_MHA_TLE994x_5x_optionCsaGain
{
    Ifx_MHA_TLE994x_5x_optionCsaGain_11_3  = 0, /**<CSA gain 11.3*/
    Ifx_MHA_TLE994x_5x_optionCsaGain_14_65 = 1, /**<CSA gain 14.65*/
    Ifx_MHA_TLE994x_5x_optionCsaGain_20_65 = 2, /**<CSA gain 20.65*/
    Ifx_MHA_TLE994x_5x_optionCsaGain_25_1  = 3, /**<CSA gain 25.1*/
    Ifx_MHA_TLE994x_5x_optionCsaGain_35_1  = 4, /**<CSA gain 35.1*/
    Ifx_MHA_TLE994x_5x_optionCsaGain_50_1  = 5, /**<CSA gain 50.1*/
} Ifx_MHA_TLE994x_5x_optionCsaGain;

/**  */
void                             Ifx_MHA_TLE994x_5x_setCsaGain(mha_t *self, Ifx_MHA_TLE994x_5x_optionCsaGain csaGain);
Ifx_MHA_TLE994x_5x_optionCsaGain Ifx_MHA_TLE994x_5x_getCsaGain(mha_t *self);

/** */
static inline void Ifx_MHA_TLE994x_5x_readCurrentMeasurements(mha_t *self)
{
    /* Read first shunt current. */
    const uint32_t adcResultCH1 = ifx_adc12_ch_res_get(ADC12, IFX_ADC12_CH_1);

    /* Read second shunt current. */
    const uint32_t adcResultCH0 = ifx_adc12_ch_res_get(ADC12, IFX_ADC12_CH_0);

    /* Store raw ADC results (lower 16 bits). */
    self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsWriteIndex][0] = (uint16_t)adcResultCH1;
    self->p_rawCurrentMeasurements[self->p_rawCurrentMeasurementsWriteIndex][1] = (uint16_t)adcResultCH0;
}


static inline void Ifx_MHA_TLE994x_5x_swapCurrentMeasurementWriteIndex(mha_t *self)
{
    /* Store actual write index */
    uint8_t writeIndex = self->p_rawCurrentMeasurementsWriteIndex;

    /* Swap actual write index with actual read index */
    self->p_rawCurrentMeasurementsWriteIndex = self->p_rawCurrentMeasurementsReadIndex;

    /* Swap actual read index with previously stored write index */
    self->p_rawCurrentMeasurementsReadIndex = writeIndex;
}


#endif
