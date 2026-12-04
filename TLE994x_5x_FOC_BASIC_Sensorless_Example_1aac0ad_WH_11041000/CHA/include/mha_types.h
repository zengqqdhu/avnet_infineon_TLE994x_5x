#ifndef MHA_TYPES_H
#define MHA_TYPES_H

#include "Ifx_Math.h"

#include <stdint.h>

typedef struct
{
    /* ------------------- ADC ------------------------------------------------------*/

    /**
     * Buffer (two-dimensional array) to write and read raw current measurement values.
     * 1st dimension: read/write access index;
     * 2nd dimension: array with 1st and 2nd current measurement value of a PWM cycle.
     */
    uint16_t p_rawCurrentMeasurements[2][2];

    /**
     * Current measurement buffer index for write access
     */
    uint8_t p_rawCurrentMeasurementsWriteIndex;

    /**
     * Current measurement buffer index for read access
     */
    uint8_t p_rawCurrentMeasurementsReadIndex;

    /**
     * Gain to calculate the real current from the ADC measurement
     */
    Ifx_Math_Fract16Q p_currentGain;

    /**
     * Offset of the amplifier
     */
    uint16_t p_currentOffset;

    /**
     * Accumulator for the current offset calibration
     */
    uint32_t p_currentAccumulator;

    /**
     * Counter for the current calibration cycle
     */
    uint16_t p_cycleCounter;

    /*------------------------------------ ADC --------------------------------------*/
} mha_t;

#endif
