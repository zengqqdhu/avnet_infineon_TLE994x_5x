#include "stdint.h"
#include "ifx_pdl.h"

static inline void Ifx_initTimingMeasurement()
{
    ifx_gpt12_timer_start(GPT12, IFX_GPT12_TIMER_T2);
}


static inline void Ifx_startTimingMeasurement(uint32_t *tick)
{
    //__disable_irq();

    /* We use General purpose Timer12 channel 2 @ 10Mhz for timing measurement.
     * GPT12 T2 is configured to run at 10MHz, which is the maximum frequency
     * fper / prescaler = 40MHz / 4 = 10MHz
     * 1 tick = 0.1 us
     */
    // ifx_gpt12_timer_val_set(GPT12, IFX_GPT12_TIMER_T2, 0); /* Set timer counter to 0. */
    *tick = ifx_gpt12_timer_val_get(GPT12, IFX_GPT12_TIMER_T2);
}


static inline uint32_t Ifx_stopTimingMeasurement(uint32_t *tick)
{
    uint32_t tmp = ifx_gpt12_timer_val_get(GPT12, IFX_GPT12_TIMER_T2);

    if (tmp < *tick)
    {
        tmp += (UINT16_MAX - *tick + 1);
    }
    else
    {
        tmp -= *tick;
    }

    return tmp;
    //__enable_irq();
}
