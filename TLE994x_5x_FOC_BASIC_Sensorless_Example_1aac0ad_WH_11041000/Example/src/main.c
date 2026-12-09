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
/* CMSIS */
#include "cmsis_compiler.h"

/* Peripheral configuration */
#include "ifx_pdl.h"
#include "ifxcfg.h"

/* Motor Control Embedded Software Library */
#include "Ifx_FHA_TbStreaming.h"
// #include "Ifx_MS_FocSolution_F16_types.h"
// #include "Ifx_MS_FocSolution_F16_Cfg.h"
// #include "Ifx_MHA_DriverGroup_F16.h"
#include "Ifx_MHA_PatternGen_F16_TLE994x_5x_Cfg.h"

/* Application includes */
#include "ComApp.h"
// #include "MctrlExample.h"
#include "SignalList.h"
#include "timing.h"

#include "mha_tle994x_5x.h"
#include "Ifx_MS_SimpleAsFOC.h"
#include "errorCollect.h"
#include "FocExampleControlInput.h"

#include <stdint.h>

extern volatile uint32_t TimTest_currentLoopDuration_ticks;
extern volatile uint32_t TimTest_speedLoopDuration_ticks;

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/* ISR priorities (range: 0..3) */
/* Re-trigger SPI (for continuous SPI data stream of one SPI block) */
#define ISR_USER_PRIO_SSC         0

/* PWM interrupt */
#define ISR_USER_PRIO_CCU7        1

/* Current control loop */
#define ISR_USER_PRIO_PENDSV      2

/* Speed control loop */
#define ISR_USER_PRIO_GPT12_T6    3

/*System Tick interrupt*/
#define ISR_USER_PRIO_SYSTICK     3

/* Workaround for invalid handling of interrupt priorities in PDL:
 * __NVIC_PRIO_BITS should be 2, but is defined as 3 in PDL, which leads to
 * invalid handling of interrupt priority in function NVIC_SetPriority
 */
#if __NVIC_PRIO_BITS == 2
#define ISR_NVIC_PRIO_SSC         (ISR_USER_PRIO_SSC)
#define ISR_NVIC_PRIO_CCU7        (ISR_USER_PRIO_CCU7)
#define ISR_NVIC_PRIO_PENDSV      (ISR_USER_PRIO_PENDSV)
#define ISR_NVIC_PRIO_GPT12_T6    (ISR_USER_PRIO_GPT12_T6)
#define ISR_NVIC_PRIO_SYSTICK     (ISR_USER_PRIO_SYSTICK)
#elif __NVIC_PRIO_BITS == 3
#define ISR_NVIC_PRIO_SSC         (ISR_USER_PRIO_SSC << 1)
#define ISR_NVIC_PRIO_CCU7        (ISR_USER_PRIO_CCU7 << 1)
#define ISR_NVIC_PRIO_PENDSV      (ISR_USER_PRIO_PENDSV << 1)
#define ISR_NVIC_PRIO_GPT12_T6    (ISR_USER_PRIO_GPT12_T6 << 1)
#define ISR_NVIC_PRIO_SYSTICK     (ISR_USER_PRIO_SYSTICK << 1)
#else
#error "Invalid interrupt priority settings."
#endif

/**
 * Set SysTick frequency to 1000 Hz or 1ms period.
 * If this is changed also SCALE_WD needs to be recalculated.
 */
#define SYS_TICK_FREQUENCY_Hz     1000U

/**
 * Factor for scaling WD period value from register value in DU to ms.
 */
#define SCALE_WD_PER_DU_TO_MS     (16)

/**
 * Factor (mantissa / exponent) for scaling WD period to WD trigger time , range = [0.575; 0.85]
 *
 * Theoretically closed / open window in normal window (NW) state is:
 *         0 .. T_NW/2 -> closed window
 *    T_NW/2 .. T_NW   -> open window
 *
 * According to user manual Rev 0.02 the effective open window in normal window (NW) state is in range [B;A]:
 *    A = T_NW * (1-TOL)   = 0.85  * T_NW
 *    B = T_NW * (1+TOL)/2 = 0.575 * T_NW
 *    -> for TOL = 0.15
 *
 * Trigger time is set to:
 *    T_trigger = T_WD_PERIOD * 0.7
 *    T_trigger = T_WD_PERIOD * 45875 * 2^-16
 *
 * Note:
 * SCALE_WD_PER_TO_TRG_T_MAN is scale watchdog period to trigger time mantissa
 * SCALE_WD_PER_TO_TRG_T_EXP is scale watchdog period to trigger time exponent
 */
#define SCALE_WD_PER_TO_TRG_T_MAN (45875)
#define SCALE_WD_PER_TO_TRG_T_EXP (16)

/******************************************************************************/
/*------------------------------Type Definitions------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*-----------------------Private Function Prototypes--------------------------*/
/******************************************************************************/
static void     releaseSafeShutdownSignals(void);
static uint32_t calculateWDTriggerTime_1ms(ifx_pmu_wdctrl_wdp_t wdPeriod);
static void     updateErrorStatusAndMctrlReference(void);
static void     startSysTick(void);

/******************************************************************************/
/*------------------------Private Variables/Constants-------------------------*/
/******************************************************************************/
uint32_t                  wdTriggerTime_1ms;
const ifx_sysint_irqcfg_t sysTickIrqCfg = {
    SysTick_IRQn, ISR_NVIC_PRIO_SYSTICK
};

/**
 * Reset error request
 */
//ToDo: define common interface for control input
bool g_resetError = false;

/******************************************************************************/
/*-----------------------Exported Variables/Constants-------------------------*/
/******************************************************************************/
/* 0: streaming is stopped; 1: streaming is active  */
__USED volatile uint8_t                 u8StreamingON = 1;

/* new foc stuff*/
extern Modulator_Param                  g_modulatorParam;
extern Ifx_MDA_FluxEstimator_F16_Param  g_fluxEstimatorParam;
extern Ifx_MDA_SpeedEstimator_F16_Param g_speedEstimatorParam;
extern Ifx_MDA_FocController_F16_Param  g_focControllerParam;
extern Ifx_MDA_IToFController_F16_Param g_iToFParam;
extern Ifx_MDA_RefCurrentGen_F16_Param  g_refCurrentGenParam;
extern PowerLimitation_Param            g_powerLimitationParam;
extern Ifx_MS_SimpleAsFOC_Param         g_focParam;
mha_t                                   g_mha;
Ifx_MS_SimpleAsFOC                      g_foc;
Ifx_MS_SimpleAsFOC_ParamComposition     g_paramComposition2 = {
    .modulatorParam       = &g_modulatorParam, .fluxEstimatorParam = &g_fluxEstimatorParam,
    .speedEstimatorParam  = &g_speedEstimatorParam, .focControllerParam = &g_focControllerParam,
    .iToFControllerParam  = &g_iToFParam, .refCurrentGenParam = &g_refCurrentGenParam,
    .powerLimitationParam = &g_powerLimitationParam
};
__USED volatile ErrorCollection         g_errorCollection = {
    .csa = {                        //
        .faultBist        = false,  //
        .faultOverCurrent = false   //
    },                              //
    .bdrv = {                       //
        .faultOverCurrent  = false, //
        .faultOverVoltage  = false, //
        .faultUnderVoltage = false  //
    },                              //
    .ccu7 = {                       //
        .faultTrap = false          //
    },                              //
    .errorActive = false            //
};

/* FOC example control input */
extern FocExampleControlInput_Param     g_focExampleControlInputParam;

/* Keep the first fault snapshot in RAM for the Keil debugger. */
__USED volatile struct
{
    uint32_t valid;
    uint32_t bdrvStatus;
    int16_t referenceSpeed_rpm;
    uint8_t enable;
    uint8_t motorState;
    int16_t estimatedSpeedQ15;
    int16_t dcLinkVoltageQ15;
    int16_t voltageDQ15;
    int16_t voltageQQ15;
    int16_t currentDQ15;
    int16_t currentQQ15;
    int16_t currentCommandDQ15;
    int16_t currentCommandQQ15;
} g_focFaultSnapshot;

#define FOC_TRACE_SAMPLES 12U
#define FOC_TRACE_POST_SWITCH_SAMPLES 7U
#define FOC_TRACE_RUN_FOC_STATE 4U /* MC_STATE_RUN_FOC in Ifx_MS_SimpleAsFOC.c */

typedef struct
{
    uint32_t tick_ms;
    uint32_t i2fAngle;
    uint32_t estimatedAngle;
    int16_t estimatedSpeedQ15;
    int16_t currentCommandQQ15;
    int16_t currentQQ15;
    uint8_t motorState;
    uint8_t bdrvVdsStatus;
} FocTraceSample;

typedef struct
{
    FocTraceSample samples[FOC_TRACE_SAMPLES];
    uint8_t next;
    uint8_t count;
} FocTraceWindow;

__USED volatile struct
{
    FocTraceWindow transition;
    FocTraceWindow fault;
    uint32_t switchTick_ms;
    uint8_t switchSeen;
    uint8_t postSwitchSamples;
} g_focTrace;

#define FOC_TREND_SAMPLES 10U
#define FOC_TREND_PERIOD_MS 100U

typedef struct
{
    uint16_t elapsed_ms;
    int16_t estimatedSpeedQ15;
    int16_t currentCommandQQ15;
    int16_t fluxSinQ15;
    int16_t fluxCosQ15;
} FocTrendSample;

__USED volatile struct
{
    FocTrendSample samples[FOC_TREND_SAMPLES];
    FocTrendSample firstReverse;
    uint8_t next;
    uint8_t count;
    uint8_t reverseSeen;
} g_focTrend;

static void recordFocTrend(uint32_t elapsed_ms, bool faultActive)
{
    bool reverse = ((g_foc.rateLimitInSpeedQ15 > 0) && (g_foc.estimatedSpeed < 0)) ||
                   ((g_foc.rateLimitInSpeedQ15 < 0) && (g_foc.estimatedSpeed > 0));
    bool firstReverse = reverse && !g_focTrend.reverseSeen;
    bool periodicSample = ((elapsed_ms % FOC_TREND_PERIOD_MS) == 0U);
    if (!firstReverse && !periodicSample && !faultActive)
    {
        return;
    }

    FocTrendSample sample = {
        .elapsed_ms = (uint16_t)elapsed_ms,
        .estimatedSpeedQ15 = g_foc.estimatedSpeed,
        .currentCommandQQ15 = g_foc.dqCommand.imag,
        .fluxSinQ15 = g_foc.fluxEstimator.p_output.sinCos.sin,
        .fluxCosQ15 = g_foc.fluxEstimator.p_output.sinCos.cos
    };
    if (firstReverse)
    {
        g_focTrend.firstReverse = sample;
        g_focTrend.reverseSeen = 1U;
    }
    if (periodicSample || faultActive)
    {
        g_focTrend.samples[g_focTrend.next] = sample;
        g_focTrend.next = (g_focTrend.next + 1U) % FOC_TREND_SAMPLES;
        if (g_focTrend.count < FOC_TREND_SAMPLES)
        {
            g_focTrend.count++;
        }
    }
}

static void appendFocTraceSample(volatile FocTraceWindow *window, const FocTraceSample *sample)
{
    window->samples[window->next] = *sample;
    window->next = (window->next + 1U) % FOC_TRACE_SAMPLES;
    if (window->count < FOC_TRACE_SAMPLES)
    {
        window->count++;
    }
}

static void recordFocTrace(bool faultActive)
{
    static uint32_t tick_ms;
    tick_ms++;
    if (g_focFaultSnapshot.valid != 0U ||
        (!g_focExampleControlInputParam.enable && !faultActive))
    {
        return;
    }

    uint8_t motorState = g_foc.state_machine.par_actual_state;
    bool firstClosedLoop = !g_focTrace.switchSeen && (motorState == FOC_TRACE_RUN_FOC_STATE);
    if (firstClosedLoop)
    {
        g_focTrace.switchSeen = 1U;
        g_focTrace.switchTick_ms = tick_ms;
    }

    if ((motorState == FOC_TRACE_RUN_FOC_STATE) ||
        (g_focTrace.switchSeen && g_foc.closedLoopDirectionLost))
    {
        recordFocTrend(tick_ms - g_focTrace.switchTick_ms, faultActive);
    }

    if ((tick_ms % 2U) != 0U && !faultActive && !firstClosedLoop)
    {
        return;
    }

    FocTraceSample sample = {
        .tick_ms = tick_ms,
        .i2fAngle = Ifx_MDA_IToFController_F16_getAnglePreviousValue(&g_foc.iToF),
        .estimatedAngle = g_foc.speedEstimator.p_output.estimatedAngle,
        .estimatedSpeedQ15 = g_foc.estimatedSpeed,
        .currentCommandQQ15 = g_foc.dqCommand.imag,
        .currentQQ15 = g_foc.currentsDQ.imag,
        .motorState = motorState,
        .bdrvVdsStatus = BDRV->STS.reg & 0x3FU
    };
    appendFocTraceSample(&g_focTrace.fault, &sample);
    if (g_focTrace.postSwitchSamples < FOC_TRACE_POST_SWITCH_SAMPLES)
    {
        appendFocTraceSample(&g_focTrace.transition, &sample);
        if (g_focTrace.switchSeen)
        {
            g_focTrace.postSwitchSamples++;
        }
    }
}

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/
/* Fast time base execution call back, PendSV_Handler software interrupt defined in start up file */
__USED void PendSV_Handler(void)
{
    //Ifx_Test_startTimingMeasurement();
    uint32_t tmp1 = 0;
    Ifx_startTimingMeasurement(&tmp1);
    Ifx_MS_SimpleAsFOC_executeFast(&g_foc);
    // Ifx_MS_FocSolution_F16_executeControlMode(&FocDemoClosedLoop);
    TimTest_currentLoopDuration_ticks = Ifx_stopTimingMeasurement(&tmp1);

    //Ifx_Test_stopTimingMeasurement();
    if (u8StreamingON != 0)
    {
        /* Streaming is called after execute to send newest values immediately.
         * When called at last streaming has sometimes a 3us gap in clock, due to runtime changes
         * in functions that are called before. But this 3us gap can be tolerated without loosing sync.
         */
        Ifx_FHA_TbStreaming_tick();
    }

    /* Clear PendSV pending */
    SCB->ICSR = SCB->ICSR | SCB_ICSR_PENDSVCLR_Msk;
}


/* PWM time base CCU7 period match callback */
void Ifx_FOC_periodMatchCallback(void)   //50us
{
    bool          runPendSV   = false;
    static int8_t com_counter = 0;
    ComApp_executeTaskPwm();

    if (com_counter >= 3)
    {
        ComApp_executeTaskFast();
        com_counter = 0;
    }
    else
    {
        ++com_counter;
    }

    Ifx_MHA_TLE994x_5x_readCurrentMeasurements(&g_mha);
    Ifx_MS_SimpleAsFOC_startOfPWMCycleCallback(&g_foc);

#if (IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR > 1)
    static uint8_t pwmPeriodCounter = 0;

    /* Synchronize ADC measurement and output of PWM pattern within current control loop and PWM period. */
    if (pwmPeriodCounter == 0)
    {
        /* Swap ADC measurement write index directly at the beginning of the first PWM period of current control loop to
         * ensure stored measurement values from previous current control loop are not overwritten in actual current
         * control loop. */
        Ifx_MHA_TLE994x_5x_swapCurrentMeasurementWriteIndex(&g_mha);

        /* Trigger current control loop*/
        runPendSV = true;
    }

    pwmPeriodCounter++;

    if (pwmPeriodCounter >= IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR)
    {
        /* Reset the counter */
        pwmPeriodCounter = 0u;
    }

#else

    /* Swap ADC measurement write index directly at the beginning of the first PWM period of current control loop to
     * ensure stored measurement values from previous current control loop are not overwritten in actual current
     * control loop. */
    Ifx_MHA_TLE994x_5x_swapCurrentMeasurementWriteIndex(&g_mha);
    runPendSV = true;
#endif /* (IFX_MHA_PATTERNGEN_F16_TLE994X_5X_CFG_CURRENT_LOOP_FACTOR > 1) */

    if (runPendSV)
    {
        /* Trigger PendSV interrupt */
        SCB->ICSR = SCB->ICSR | SCB_ICSR_PENDSVSET_Msk;
    }
		
		//
}


/* Mid time base speed loop execution call back which is called by timer GPT2.T6 */
void Ifx_FOC_speedLoop_callback(void)
{
    uint32_t tmp2 = 0;
    Ifx_startTimingMeasurement(&tmp2);
    // MctrlExample_executeTaskMid();
    Ifx_MS_SimpleAsFOC_executeSlow(&g_foc);
    TimTest_speedLoopDuration_ticks = Ifx_stopTimingMeasurement(&tmp2);
    ComApp_executeTaskMid();
}


void gpt12_timer6_handler()
{
    Ifx_FOC_speedLoop_callback();
}


int main(void)
{
    init_ifxcfg_all();
    init_ifxcfg_peripherals();
    releaseSafeShutdownSignals();
    NVIC_DisableIRQ(CCU7_INP0_IRQn);
    NVIC_SetPriority(CCU7_INP0_IRQn, ISR_NVIC_PRIO_CCU7);
    NVIC_EnableIRQ(CCU7_INP0_IRQn);

    /* Disable overcurrent detection at start up */
    ifx_fsu_csa_oc_impact_set(FSU, FSU_CTRL_CSAOCEN_DISABLED);

    /* Enable global ISRs of NVIC
     * Note: A proper PDL function is missing to enable/disable all interrupts  */
    __enable_irq();

    /* Initialize TraceBox streaming */
    Ifx_FHA_TbStreaming_init();
    SignalList_init();

    /*In PDL versions 0.9 and 0.10, __NVIC_PRIO_BITS is set to 3 instead of 2,
     * which causes NVIC_SetPriority to assign wrong interrupt priorities, hence
     * we reconfigure the SSC interrupt priority here.*/
    NVIC_DisableIRQ(SSC_INP0_IRQn);

    /* Interrupts enable and nodes for ssc streaming because PDL is too slow. */
    NVIC_SetPriority(SSC_INP0_IRQn, ISR_NVIC_PRIO_SSC);
    NVIC_EnableIRQ(SSC_INP0_IRQn);
    ifx_scu_intr_node_25_en(SCU, SCU_INTR_NODE_SSC_SRC0);

#if (IFX_MS_FOCSOLUTION_F16_CFG_CURRENT_LOOP_FACTOR > 1)

    /* Set PendSV interrupt priority to prepares fast time base */
    NVIC_SetPriority(PendSV_IRQn, ISR_NVIC_PRIO_PENDSV);

#endif /* (IFX_MS_FOCSOLUTION_F16_CFG_CURRENT_LOOP_FACTOR > 1) */
/* ----------- new MHA + SimpleAssFOC init  ----------------*/
    // MctrlExample_init();
    Ifx_MHA_init(&g_mha);
    errorCollectInit(&g_errorCollection);
    Ifx_MS_SimpleAsFOC_init(&g_foc, &g_mha, &g_focParam, &g_paramComposition2);

/* ----------- new MHA + SimpleAssFOC init  ----------------*/
    ComApp_init();

    /* Start speed loop timer. Mid time base is running. */
    NVIC_SetPriority(GPT12_INP0_IRQn, ISR_NVIC_PRIO_GPT12_T6);
    ifx_gpt12_intr_en(GPT12, IFX_GPT12_INTR_TIMER_T6);
    NVIC_EnableIRQ(GPT12_INP0_IRQn);
    ifx_gpt12_timer_start(GPT12, IFX_GPT12_TIMER_T6);

    /* Start CCU7
     * PWM time base is running and also triggers the fast time base (PendSV). */
    ifx_ccu7_timer_start(CCU7, IFX_CCU7_TIMER_T12);

    /* Setup Watchdog trigger time and start Systick*/
    wdTriggerTime_1ms = calculateWDTriggerTime_1ms(ifx_wdt_period_get(PMU));
    startSysTick();

    /* init timing measurement */
    Ifx_initTimingMeasurement();

    /* Start slow time base or main loop*/
    for ( ; ;)
    {
        // MctrlExample_executeTaskSlow();
        ComApp_executeTaskSlow();
    }
}


/**
 * \brief Release safe shutdown signals (LINDIS, SOFFN) via register STSC and SOSC and leave safe state.
 * Minimalistic implementation without handling faults. We assume everything is ok.
 * BridgeDrv and LINUART will only work after leaving safe state.
 *
 * Note: FSU->STSC.bit.WDFAIL can only be released in watchdog window when watchdog is serviced first time.
 * See UM chapter Cold and warm startup for a more detailed FSU handling procedure.
 */
static void releaseSafeShutdownSignals(void)
{
    ifx_fsu_error_status_clr_all(FSU);
    ifx_fsu_fail_safe_status_clr_all(FSU);
}


/**
 * \brief Calculates the watchdog trigger time in ms depending on the current setting for watchdog period.
 * The trigger time is calculated for servicing the watchdog in inside the (effective) open window in normal window
 * state.
 *
 * \param[in] wd_period current setting for watchdog period
 * \return watchdog trigger time in ms
 */
static uint32_t calculateWDTriggerTime_1ms(ifx_pmu_wdctrl_wdp_t wdPeriod)
{
    uint16_t wd_period_ms;
    uint32_t wd_trigger_time_1ms_U32;
    uint16_t wd_trigger_time_1ms;

    /* Calculate WD period. */
    wd_period_ms = (uint16_t)wdPeriod * (uint16_t)(16);

    /* Calculate WD trigger time. */
    wd_trigger_time_1ms_U32 = ((uint32_t)wd_period_ms * (uint32_t)(45875)) >> (16);
    wd_trigger_time_1ms     = (uint16_t)wd_trigger_time_1ms_U32;

    return wd_trigger_time_1ms;
}


static void startSysTick(void)
{
    uint32_t cpuClockFrequency_Hz = ifx_scu_cpu_clk_get(SCU, OSC);
    uint32_t systick_ticks        = (uint32_t)cpuClockFrequency_Hz / 1000U;
    ifx_systick_init(systick_ticks);
    ifx_sysint_isr_prio_set(&sysTickIrqCfg);
    ifx_systick_en();
}


/**
 * \brief Start SysTick_Handler interrupt with a period of 1 ms.
 */
void SysTick_Handler()
{
    static bool           firstService = true;
    static uint32_t       wdCounter    = 0;
    ifx_fsu_startup_res_t fsuStartupRes;
    wdCounter++;

    if (wdCounter > wdTriggerTime_1ms)
    {
        ifx_wdt_service(PMU);
        wdCounter = 0;

        if (firstService)
        {
            /* The FSU initialization should be called manually after first WDT service in Normal Open Window. This
            * assures WDFAIL input signal from PMU is cleared and hence can be cleared in FSU STS register also. */
            fsuStartupRes = init_ifxcfg_fsu();

            /* Clear safe state manually to enable safe-state release in debug mode.
             * Reason is that debug reset is only resetting core and not peripherals.
             * Consequently, FSU registers are not in reset state, which prevents the FSU driver
             * to perform self-test and consequently release from initial safe-state.
             * However, in debug mode this behavior is expected and can thus be mitigated
             * by a manual safe state release.
             */
            if (fsuStartupRes == IFX_FSU_STARTUP_ALREADY_DONE)
            {
                releaseSafeShutdownSignals();
            }

            firstService = false;
        }
    }

    /* Update error status and reference signals */
    updateErrorStatusAndMctrlReference();
}


static void updateErrorStatusAndMctrlReference(void)
{
    /* error handling */
    if (g_focExampleControlInputParam.resetErrors)
    {
        g_focExampleControlInputParam.resetErrors = false;
        errorCollectResetErrors(&g_errorCollection);
        g_focFaultSnapshot.valid = 0U;
        g_focTrace.transition.next = 0U;
        g_focTrace.transition.count = 0U;
        g_focTrace.fault.next = 0U;
        g_focTrace.fault.count = 0U;
        g_focTrace.switchTick_ms = 0U;
        g_focTrace.switchSeen = 0U;
        g_focTrace.postSwitchSamples = 0U;
        g_focTrend.next = 0U;
        g_focTrend.count = 0U;
        g_focTrend.reverseSeen = 0U;
    }

    errorCollectUpdate(&g_errorCollection);
    bool traceTriggered = g_errorCollection.errorActive || g_foc.closedLoopDirectionRejected ||
                          g_foc.closedLoopDirectionLost;
    recordFocTrace(traceTriggered);

    if (traceTriggered)
    {
        if (g_focFaultSnapshot.valid == 0U)
        {
            g_focFaultSnapshot.bdrvStatus = BDRV->STS.reg;
            g_focFaultSnapshot.referenceSpeed_rpm = g_focExampleControlInputParam.referenceSpeed_rpm;
            g_focFaultSnapshot.enable = g_focExampleControlInputParam.enable;
            g_focFaultSnapshot.motorState = g_foc.state_machine.par_actual_state;
            g_focFaultSnapshot.estimatedSpeedQ15 = g_foc.estimatedSpeed;
            g_focFaultSnapshot.dcLinkVoltageQ15 = g_foc.dcLinkVoltageQ15;
            g_focFaultSnapshot.voltageDQ15 = g_foc.voltageDQ.real;
            g_focFaultSnapshot.voltageQQ15 = g_foc.voltageDQ.imag;
            g_focFaultSnapshot.currentDQ15 = g_foc.currentsDQ.real;
            g_focFaultSnapshot.currentQQ15 = g_foc.currentsDQ.imag;
            g_focFaultSnapshot.currentCommandDQ15 = g_foc.dqCommand.real;
            g_focFaultSnapshot.currentCommandQQ15 = g_foc.dqCommand.imag;
            g_focFaultSnapshot.valid = 1U;
        }
    }

    /* disable motor control in case of active errors */
    if (g_errorCollection.errorActive)
    {
        /* reset user reference in case of active errors */
        g_focExampleControlInputParam.enable             = false;
        g_focExampleControlInputParam.referenceSpeed_rpm = 0;

        /* set MS state machine to error state */
        Ifx_MS_SimpleAsFOC_setErrorState(&g_foc, MC_ERRSTATE_ERROR_OCCURRED);
    }
    else
    {
        Ifx_MS_SimpleAsFOC_setErrorState(&g_foc, MC_ERRSTATE_NO_ERROR);
    }

    /* pass reference signals to MS state machine */
    g_foc.controlInput.enable             = g_focExampleControlInputParam.enable;
    g_foc.controlInput.referenceSpeed_rpm = g_focExampleControlInputParam.referenceSpeed_rpm;
}
