#ifndef MHA_H
#define MHA_H

#include <stdint.h>
#include <stdbool.h>

#include "mha_types.h"

/* Percent value as uint16_t 0% = 0, 100% = UINT16_MAX*/
typedef uint16_t percent;

/* normalized Q15 */
typedef int16_t Q15;

/* feature definitions */
#define IFX_MHA_FEATURE_DISABLED             0
#define IFX_MHA_FEATURE_ENABLED              1

#define IFX_MHA_CURRENT_TWO_TRIGGER_POINTS   2
#define IFX_MHA_CURRENT_THREE_TRIGGER_POINTS 3

#define IFX_MHA_CURRENT_TRIGGER_TIMES        IFX_MHA_CURRENT_TWO_TRIGGER_POINTS

#define IFX_MHA_FEATURE_BEMF_ADC             IFX_MHA_FEATURE_ENABLED
#define IFX_MHA_FEATURE_BEMF_COMP            IFX_MHA_FEATURE_DISABLED

typedef struct
{
    Q15 measurement[IFX_MHA_CURRENT_TRIGGER_TIMES];
}currentMeasurements;
typedef struct
{
    Q15 measurement[3];
}bemfMeasurements;
typedef struct
{
    bool compValue[3];
}bemfCompValues;
typedef enum
{
    BDRV_MODE_ON, BDRV_MODE_OFF, BDRV_MODE_TRISTATE,
}bridgeDriverMode;

/* functions */
/* mcl outputs */
void     Ifx_MHA_setPWM(mha_t *self, const percent compareValues[6]);
void     Ifx_MHA_setTriggers(mha_t *self, const percent triggerTime[IFX_MHA_CURRENT_TRIGGER_TIMES]);
void     Ifx_MHA_setFrequency_kHz(mha_t *self, uint32_t frequency_kHz);
uint32_t Ifx_MHA_getFrequency_kHz(mha_t *self);

/* mcl inputs */
currentMeasurements Ifx_MHA_getCurrentMeasurements(const mha_t *self);
// -> current reconstruction is done in MCL with knowledge of modulators pattern/measurement topology
Q15 Ifx_MHA_getDCLinkVoltage(const mha_t *self);

#if IFX_MHA_FEATURE_BEMF_ADC == IFX_MHA_FEATURE_ENABLED
bemfMeasurements Ifx_MHA_getBemfMeasurements(const mha_t *self);
#endif

#if IFX_MHA_FEATURE_BEMF_COMP == IFX_MHA_FEATURE_ENABLED
bemfCompValues Ifx_MHA_getBemfCompValues(const mha_t *self);
#endif
// BEMF analysis is done in MCL:
// comparators -> angle -> (maybe interp) -> luenberger -> speed
// adc -> fulxcalc-> atan -> angle -> luenberger -> speed

/* control */
void             Ifx_MHA_setBridgeDriverMode(mha_t *self, bridgeDriverMode mode);
bridgeDriverMode Ifx_MHA_getBridgeDriverMode(mha_t *self);

#if IFX_MHA_FEATURE_BEMF_COMP == IFX_MHA_FEATURE_ENABLED
void Ifx_MHA_enableBemfComparators(mha_t *self, bool enable);
#endif
void Ifx_MHA_init(mha_t *self); // with device specific parameters

/* adc */
void Ifx_MHA_startADCCalibration(mha_t *self);
void Ifx_MHA_doADCCalibration(mha_t *self);
bool Ifx_MHA_isADCCalibrationDone(const mha_t *self);

#endif //MHA_H
