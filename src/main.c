/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>
#include "define.h"

uint16_t tst_counter;

void DelayMs(volatile uint32_t ms);
/**************************************/
/**************************************/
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
void SysTick_Handler(void)
{
    static uint8_t count = 0;

    if((++count % 100) == 0)
    {
        count = 0;
        port_pin_toggle_output_level(LED_0_PIN);
    }
    Ms_Tick_Modbus();

    QC_SystemTickISR();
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
static void Timer_Init(void)
{

}
/**************************************/
static void Adc_Init(void)
{

}
/**************************************/
int main(void)
{
    DelayMs(16); //~100mSn

    WDT_Init();

    system_init();    

    GPIO_Init();

    Modbus_Init();    

    Adc_Init();

    Timer_Init();    

    SysTick_Config(system_gclk_gen_get_hz(GCLK_GENERATOR_0) / 1000);

    eMB_AddReadWriteReg((void *)&tst_counter, 1, 1); //Test

    //uint8_t *ptr = (uint8_t *)0x40000402; // RESET pin output
    //*ptr |= 0x1;

    while(true)
    {
        tst_counter++;

        wdt_reset_count();

        Modbus_Procces();

        QC_RunTime_Procces();
    }
}
/**************************************/
/**************************************/
/**************************************/
