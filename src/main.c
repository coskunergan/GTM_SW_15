/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>
#include "define.h"
#include "conf_uart_serial.h"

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
static uint8_t rx_byte;

static struct usart_module cdc_uart_module;

/**************************************/
static void usart_read_callback(const struct usart_module *const usart_module)
{
    usart_read_buffer_job(&cdc_uart_module, (uint8_t *)&rx_byte, 1);

    rx_byte++;

    usart_serial_write_packet(&cdc_uart_module, (uint8_t *)&rx_byte, 1);// TEST
}
/**************************************/
static void usart_write_callback(const struct usart_module *const usart_module)
{

}
/**************************************/
static void configure_usart(void)
{
    struct usart_config usart_conf;

    usart_get_config_defaults(&usart_conf);

    usart_conf.parity = USART_PARITY_EVEN;
    usart_conf.character_size = USART_CHARACTER_SIZE_8BIT;
    usart_conf.stopbits = USART_STOPBITS_1;
    usart_conf.mux_setting = CONF_STDIO_MUX_SETTING;
    usart_conf.pinmux_pad0 = CONF_STDIO_PINMUX_PAD0;
    usart_conf.pinmux_pad1 = CONF_STDIO_PINMUX_PAD1;
    usart_conf.pinmux_pad2 = CONF_STDIO_PINMUX_PAD2;
    usart_conf.pinmux_pad3 = CONF_STDIO_PINMUX_PAD3;
    usart_conf.baudrate    = 9600;

    usart_serial_init(&cdc_uart_module, CONF_STDIO_USART_MODULE, &usart_conf);

    usart_enable(&cdc_uart_module);

    usart_register_callback(&cdc_uart_module, (usart_callback_t)usart_read_callback, USART_CALLBACK_BUFFER_RECEIVED);

    usart_enable_callback(&cdc_uart_module, USART_CALLBACK_BUFFER_RECEIVED);

    usart_read_buffer_job(&cdc_uart_module, (uint8_t *)&rx_byte, 1);

    usart_register_callback(&cdc_uart_module, (usart_callback_t)usart_write_callback, USART_CALLBACK_BUFFER_TRANSMITTED);

    usart_enable_callback(&cdc_uart_module, USART_CALLBACK_BUFFER_TRANSMITTED);

    NVIC_SetPriority(SERCOM1_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_3);	 // low prio.
}
/**************************************/
int main(void)
{
    DelayMs(4); //~100mSn

    configure_wdt();

    system_init();

    uint8_t *ptr = (uint8_t *)0x40000402; // RESET pin output
    *ptr |= 0x1;

    config_led();

    configure_usart();

    //SysTick_Config(system_gclk_gen_get_hz(GCLK_GENERATOR_0) / 10);
    SysTick_Config(system_gclk_gen_get_hz(GCLK_GENERATOR_0) / 50);

    DelayMs(1);

    usart_serial_write_packet(&cdc_uart_module, (uint8_t *)"\nRestart\n", 9);// TEST

    while(true)
    {
        wdt_reset_count();
    }
}
/**************************************/
/**************************************/
/**************************************/
