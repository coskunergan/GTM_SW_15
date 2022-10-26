/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>
#include "define.h"
#include "string.h"

#define PWM_PERIOD_MAX    2500
#define MB_CHANNEL_ADR_OFFSET   16

#define FB_ISR_PIN_A  PORT_PA24
#define FB_ISR_PIN_B  PORT_PA09

#define REG_PWM_PERIOD_A    tcc_instance.hw->COUNT.reg
#define REG_PWM_PERIOD_B    tc_instance.hw->COUNT16.CC[0].reg

#define REG_PULSE_WIDTH_A   tcc_instance.hw->COUNT.reg
#define REG_PULSE_WIDTH_B   tc_instance.hw->COUNT16.CC[1].reg

#define PWM_COUNTER_RESTART_A
#define PWM_COUNTER_RESTART_B tc_instance.hw->COUNT16.CTRLBSET.reg = TC_CTRLBSET_CMD(TC_CTRLBSET_CMD_RETRIGGER_Val)

uint16_t *SetPower[NUMBER_OF_CH];
uint16_t *ActivePower[NUMBER_OF_CH];


struct extint_events extint_event_conf_chA;
struct extint_events extint_event_conf_chB;
struct tc_module tc_instance;
struct tcc_module tcc_instance;
static struct adc_module adc_instance;
static struct adc_config conf_adc;

static uint16_t raw_result;

void DelayMs(volatile uint32_t ms);
static void extint_A_callback(void) {}
static void extint_B_callback(void) {}
static void extint_HV_callback(void) {}
static void ChA_Timeout(struct tcc_module *const module);
static void ChA_Callback(struct tcc_module *const module);
static void ChB_Timeout(struct tc_module *const module);
static void ChB_Callback(struct tc_module *const module);
/**************************************/
/**************************************/
/**************************************/
static void ChA_Timeout(struct tcc_module *const module)
{
}
/**************************************/
static void ChA_Callback(struct tcc_module *const module)// ChB period timer 3/4 ISR
{
}
/**************************************/
static void ChB_Timeout(struct tc_module *const module)
{
}
/**************************************/
static void ChB_Callback(struct tc_module *const module)// ChB period timer 3/4 ISR
{
}
/**************************************/
void DelayMs(volatile uint32_t ms)
{
    ms <<= 12;
    ms *= 5;
    ms /= 4;
    while(ms--)
    {
        asm volatile("");
    }
}
/**************************************/
static void ADC_Start_ChA(ADC_t adc)
{

}
/**************************************/
static void ADC_Start_ChB(ADC_t adc)
{

}
/**************************************/
static void adc_complete_callback(struct adc_module *const module)
{
    // static uint8_t Plate_Switch = 0;
    // static ADC_List_t ADCs = ePNTC_ADC;
    // ADC_List_t LastReadADC;
    // volatile int32_t temp;

    // Adc_Buffer[ADCs] = raw_result;
    // if(ADCs == ePNTC_ADC)
    // {
    //     Plate_Switch++;
    //     if(Plate_Switch == 127)
    //     {
    //         Adc_Plate_ChA = Adc_Buffer[ePNTC_ADC];
    //         //PIN_LOW(PORT_PA23);
    //         //PIN_OUTPUT(PORT_PA23);// coskun TEST
    //         //PIN_INPUT(PORT_PA22);
    //     }
    //     else if(Plate_Switch == 255)
    //     {
    //         Adc_Plate_ChB = Adc_Buffer[ePNTC_ADC];
    //         //PIN_LOW(PORT_PA22);
    //         //PIN_OUTPUT(PORT_PA22);// coskun TEST
    //         //PIN_INPUT(PORT_PA23);
    //     }
    // }
    // LastReadADC = ADCs;
    // ADCs++;
    // ADCs %= NUMBEROFADC;
    // switch(ADCs)
    // {
    //     case ePNTC_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN7);
    //         break;
    //     case eCURR1_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN2);
    //         break;
    //     case eVCE1_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN1);
    //         break;
    //     case eNTC1_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN0);
    //         break;
    //     case eVIN_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN6);
    //         break;
    //     case eCURR2_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN3);
    //         break;
    //     case eVCE2_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN4);
    //         break;
    //     case eNTC2_ADC:
    //         adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN5);
    //         break;
    //     default:
    //         break;
    // }
    // if((ADCs == eCURR1_ADC) || (ADCs == eCURR2_ADC))
    // {
    //     adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_8X);
    // }
    // else if((ADCs == eVCE1_ADC) || (ADCs == eVCE2_ADC))
    // {
    //     adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_1X);
    // }
    adc_read_buffer_job(&adc_instance, &raw_result, 1);

    raw_result++;
    // //----------------------------
    // switch(LastReadADC)
    // {
    //     case ePNTC_ADC:

    //         break;
    //     case eCURR1_ADC:
    //         break;
    //     case eVCE1_ADC:

    //         break;
    //     case eNTC1_ADC:

    //         break;
    //     case eVIN_ADC:

    //         break;
    //     case eCURR2_ADC:

    //         break;
    //     case eVCE2_ADC:

    //         break;
    //     case eNTC2_ADC:

    //         break;
    //     default:
    //         break;
    // }

    // PIN_TOGGLE(PORT_PA16);
}
/******************************************************************/
void EIC_Handler(void)
{
    if(EIC->INTFLAG.reg & (0x1 << 4)) // ChA Falling Trig Pin ISR
    {
        EIC->INTFLAG.reg = (0x1 << 4);
        //ChA_FB_ISR();
    }
    else if(EIC->INTFLAG.reg & (0x1 << 7)) // ChB Falling Trig Pin ISR
    {
        EIC->INTFLAG.reg = (0x1 << 7);
        // ChB_FB_ISR();
    }
    else if(EIC->INTFLAG.reg & (0x1 << 6)) // High Voltage Trig Pin ISR
    {
        EIC->INTFLAG.reg = (0x1 << 6);
        //---------------
        //HV_Dedect = 1;
        //Emc_Stop = 1;

        //PIN_HIGH(PORT_PA25);
        (PORT->Group[0]).PMUX[12].reg = 0x0; // pin periph. off PA24
        (PORT->Group[0]).PINCFG[25].reg = 0x0; // pin periph. off PA24

        //PIN_HIGH(PORT_PA16);
        (PORT->Group[0]).PMUX[8].reg = 0x0; // pin periph. off PA16
        (PORT->Group[0]).PINCFG[16].reg = 0x0; // pin periph. off PA16
        //---------------
    }
}
/**************************************/
void SysTick_Handler(void)
{
    static uint8_t count = 0;

    if((++count % 100) == 0)
    {
        count = 0;
        port_pin_toggle_output_level(LED_0_PIN);
    }
    Ms_Tick_Modbus();

    QC_SystemTickISR(CHA);
    QC_SystemTickISR(CHB);
}
/**************************************/
static void GPIO_Init(void)
{
    struct port_config pin_conf;
    port_get_config_defaults(&pin_conf);

    pin_conf.direction  = PORT_PIN_DIR_OUTPUT;
    port_pin_set_config(LED_0_PIN, &pin_conf);
    port_pin_set_output_level(LED_0_PIN, LED_0_INACTIVE);
}
/**************************************/
static void WDT_Init(void)
{
    struct wdt_conf config_wdt;

    if((WDT->CTRL.reg & WDT_CTRL_ALWAYSON) == 0)
    {
    }

    wdt_get_config_defaults(&config_wdt);

    config_wdt.always_on   = false;
    config_wdt.enable      = true;
    config_wdt.clock_source   = GCLK_GENERATOR_0;
    config_wdt.timeout_period = WDT_PERIOD_16384CLK; // ~500mSn

    wdt_set_config(&config_wdt);

    wdt_reset_count();
}
/**************************************/
static void Extint_Init(void)
{
    struct extint_chan_conf eint_chan_conf;
    extint_chan_get_config_defaults(&eint_chan_conf);

    eint_chan_conf.gpio_pin           = PIN_PA24A_EIC_EXTINT4;
    eint_chan_conf.gpio_pin_mux       = MUX_PA24A_EIC_EXTINT4;
    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(4, &eint_chan_conf);

    eint_chan_conf.gpio_pin           = PIN_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_mux       = MUX_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(7, &eint_chan_conf);

//    eint_chan_conf.gpio_pin           = PIN_PA08A_EIC_EXTINT6;
//    eint_chan_conf.gpio_pin_mux       = MUX_PA08A_EIC_EXTINT6;
//    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_NONE;
//    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
//    eint_chan_conf.filter_input_signal = true;
//    extint_chan_set_config(6, &eint_chan_conf);

    extint_register_callback(extint_A_callback, 4, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(4, EXTINT_CALLBACK_TYPE_DETECT);

    extint_register_callback(extint_B_callback, 7, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(7, EXTINT_CALLBACK_TYPE_DETECT);

    extint_register_callback(extint_HV_callback, 6, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(6, EXTINT_CALLBACK_TYPE_DETECT);

    NVIC_SetPriority(EIC_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/**************************************/
static void TimerA_Init(void)
{
    struct tcc_config config_tcc;

    tcc_reset(&tcc_instance);
    tcc_get_config_defaults(&config_tcc, TCC0);
    config_tcc.counter.clock_source = GCLK_GENERATOR_0;
    config_tcc.counter.oneshot = false;
    config_tcc.double_buffering_enabled  = false;
    config_tcc.compare.wave_polarity[0] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[1] = TCC_WAVE_POLARITY_1;
    config_tcc.compare.wave_polarity[2] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[3] = TCC_WAVE_POLARITY_0;
    config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV1;
    config_tcc.counter.period = PWM_PERIOD_MAX;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_0] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_1] = 1;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_2] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_3] = 0;
    config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_0] = TCC_CHANNEL_FUNCTION_COMPARE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_0] = false;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_1] = TCC_CHANNEL_FUNCTION_COMPARE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_1] = true;

    config_tcc.pins.wave_out_pin[1] = PIN_PA25F_TCC0_WO5;
    config_tcc.pins.wave_out_pin_mux[1] = MUX_PA25F_TCC0_WO5;

    tcc_init(&tcc_instance, TCC0, &config_tcc);

    tcc_register_callback(&tcc_instance, ChA_Timeout, TCC_CALLBACK_OVERFLOW);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_OVERFLOW);

    tcc_register_callback(&tcc_instance, ChA_Callback, TCC_CALLBACK_CHANNEL_2);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_CHANNEL_2);

    struct tcc_events tcc_events =
    {
        .on_input_event_perform_action[0] = true,
        .input_config[0].modify_action = true,
        .input_config[0].action = TCC_EVENT_ACTION_RETRIGGER
    };
    tcc_enable_events(&tcc_instance, &tcc_events);

    memset(&extint_event_conf_chA, 0, sizeof(struct extint_events));
    extint_event_conf_chA.generate_event_on_detect[4] = true;
    extint_enable_events(&extint_event_conf_chA);

    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    memset(&event_res, 0, sizeof(struct events_resource));

    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_4; // sag PA25 ex4
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    events_attach_user(&event_res, EVSYS_ID_USER_TCC0_EV_0);

    tcc_enable(&tcc_instance);

    NVIC_SetPriority(TCC0_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/**************************************/
static void TimerB_Init(void)
{
    struct tc_config config_tc;

    tc_get_config_defaults(&config_tc);
    config_tc.clock_prescaler = TC_CLOCK_PRESCALER_DIV1;
    config_tc.wave_generation = TC_WAVE_GENERATION_MATCH_PWM;
    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
    config_tc.oneshot = false;
    config_tc.run_in_standby           = true;
    config_tc.waveform_invert_output   = TC_WAVEFORM_INVERT_OUTPUT_CHANNEL_1;
    config_tc.pwm_channel[1].enabled   = true;
    config_tc.pwm_channel[1].pin_mux   = MUX_PA23E_TC1_WO1;
    config_tc.pwm_channel[1].pin_out   = PIN_PA23E_TC1_WO1;
    config_tc.count_direction          = TC_COUNT_DIRECTION_UP;
    config_tc.counter_16_bit.value     = 0;
    config_tc.counter_16_bit.compare_capture_channel[1] = 0;
    config_tc.counter_16_bit.compare_capture_channel[0] = PWM_PERIOD_MAX;
    tc_init(&tc_instance, TC1, &config_tc);

    tc_register_callback(&tc_instance, ChB_Timeout, TC_CALLBACK_CC_CHANNEL0);
    tc_enable_callback(&tc_instance, TC_CALLBACK_CC_CHANNEL0);

    tc_register_callback(&tc_instance, ChB_Callback, TC_CALLBACK_CC_CHANNEL1);
    tc_enable_callback(&tc_instance, TC_CALLBACK_CC_CHANNEL1);

    struct tc_events conf_tcev;

    conf_tcev.event_action = TC_EVENT_ACTION_RETRIGGER;
    conf_tcev.generate_event_on_compare_channel[0] = false;
    conf_tcev.generate_event_on_compare_channel[1] = false;
    conf_tcev.generate_event_on_overflow           = true;
    conf_tcev.invert_event_input                   = false;
    conf_tcev.on_event_perform_action              = true;

    tc_enable_events(&tc_instance, &conf_tcev);

    memset(&extint_event_conf_chB, 0, sizeof(struct extint_events));
    extint_event_conf_chB.generate_event_on_detect[7] = true;
    extint_enable_events(&extint_event_conf_chB);

    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    memset(&event_res, 0, sizeof(struct events_resource));

    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_7;  // sol P08 ex7
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    events_attach_user(&event_res, EVSYS_ID_USER_TC1_EVU);

    tc_start_counter(&tc_instance);

    tc_enable(&tc_instance);

    NVIC_SetPriority(TC1_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/**************************************/
static void Adc_Init(void)
{
    adc_get_config_defaults(&conf_adc);
    conf_adc.accumulate_samples = ADC_AVGCTRL_SAMPLENUM_1024;
    //.divide_result = ADC_DIVIDE_RESULT_16;
    conf_adc.resolution  = ADC_RESOLUTION_CUSTOM;
    conf_adc.clock_source = GCLK_GENERATOR_0;
    conf_adc.reference = ADC_REFERENCE_INT1V;
    conf_adc.clock_prescaler = ADC_CLOCK_PRESCALER_DIV64;
    conf_adc.positive_input = ADC_POSITIVE_INPUT_PIN7;
    conf_adc.negative_input = ADC_NEGATIVE_INPUT_GND;
    adc_init(&adc_instance, ADC, &conf_adc);
    adc_enable(&adc_instance);

    adc_register_callback(&adc_instance, (adc_callback_t)adc_complete_callback, ADC_CALLBACK_READ_BUFFER);
    adc_enable_callback(&adc_instance, ADC_CALLBACK_READ_BUFFER);
    adc_read_buffer_job(&adc_instance, &raw_result, 1);
    NVIC_SetPriority(ADC_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_1); // high prio.
}
/**************************************/
int main(void)
{
    DelayMs(16);  //~100mSn

    WDT_Init();    // %2 MEM

    system_init(); // %7 MEM

    GPIO_Init();

    Modbus_Init(); // %20 MEM

    Extint_Init(); // %2 MEM

    Adc_Init();    // %10 MEM

    TimerA_Init(); // %13 MEM

    TimerB_Init(); // %6 MEM
    //--------
    QC_ControlStructure control = {0};
    control.QC_ADC_Start = ADC_Start_ChA;
    control.PulseWidth = (uint16_t *)&REG_PULSE_WIDTH_A;
    control.SetPower = &SetPower[CHA];
    control.ActivePower = &ActivePower[CHA];
    QC_Init(&control, CHA);
    //--------
    control.QC_ADC_Start = ADC_Start_ChB;
    control.PulseWidth = (uint16_t *)&REG_PULSE_WIDTH_B;
    control.SetPower = &SetPower[CHB];
    control.ActivePower = &ActivePower[CHB];
    QC_Init(&control, CHB);
    //--------
    SysTick_Config(system_gclk_gen_get_hz(GCLK_GENERATOR_0) / 1000);
    uint8_t offset;
    for(QC_Channel_t c = 0; c < NUMBER_OF_CH; c++)
    {
        offset = c * MB_CHANNEL_ADR_OFFSET;
        eMB_AddReadWriteReg(SetPower[c], ++offset, 1);
        eMB_AddReadWriteReg(ActivePower[c], ++offset, 1);
    }
    //uint8_t *ptr = (uint8_t *)0x40000402; // RESET pin output
    //*ptr |= 0x1;

    while(true)
    {
        wdt_reset_count();

        Modbus_Procces();

        QC_RunTime_Procces();
    }
}
/**************************************/
/**************************************/
/**************************************/
