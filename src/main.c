/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>
#include "define.h"

void DelayMs(volatile uint32_t ms);
/**************************************/
/**************************************/
/**************************************/
void DelayMs(volatile uint32_t ms)
{
    ms = ms << 4;
    while(ms--)
    {
        asm volatile("");
    }
}
/**************************************/
void SysTick_Handler(void)
{
    port_pin_toggle_output_level(LED_0_PIN);
}
/**************************************/
static void config_led(void)
{
    struct port_config pin_conf;
    port_get_config_defaults(&pin_conf);

    pin_conf.direction  = PORT_PIN_DIR_OUTPUT;
    port_pin_set_config(LED_0_PIN, &pin_conf);
    port_pin_set_output_level(LED_0_PIN, LED_0_INACTIVE);
}
/**************************************/
static void configure_wdt(void)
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
int main(void)
{
    configure_wdt();

    DelayMs(400);
	
	wdt_reset_count();

    system_init();

    uint8_t *ptr = (uint8_t *)0x40000402; // RESET pin output
    *ptr |= 0x1;

    /*Configure system tick to generate periodic interrupts */
    SysTick_Config(system_gclk_gen_get_hz(GCLK_GENERATOR_0) / 1);

    config_led();

    while(true)
    {
        wdt_reset_count();
    }
}
/**************************************/
/**************************************/
/**************************************/
