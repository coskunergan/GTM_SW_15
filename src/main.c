/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <string.h>
#include <stdio.h>
#include "sam.h"
#include "define.h"

/**************************************/
/**************************************/
/**************************************/
void DelayUs(volatile uint32_t ms)
{
    ms >>= 3;
    while(ms--);
}
/**************************************/
int main(void)
{
    DelayUs(100);

    WDT_INIT();

    RESET_PIN_ASSIGNED_IO(); // RESET pin disable for GPIO.

    PIN_OUTPUT(ENB_PIN);
    PIN_OUTPUT(SEL1_PIN);
    PIN_OUTPUT(SEL2_PIN);

    for(int i = 0; i < 15; i++)
    {
        DelayUs(30000);
        PIN_TOGGLE(SEL1_PIN);
        WDT_CLEAR();
    }

    //((sysctrl_registers_t *)SYSCTRL_BASE_ADDRESS)->SYSCTRL_OSC8M = SYSCTRL_OSC8M_ENABLE(0);
		//((sysctrl_registers_t *)SYSCTRL_BASE_ADDRESS)->SYSCTRL_OSC8M = SYSCTRL_OSC8M_PRESC(SYSCTRL_OSC8M_PRESC_3);
		//((sysctrl_registers_t *)SYSCTRL_BASE_ADDRESS)->SYSCTRL_OSC8M = SYSCTRL_OSC8M_ENABLE(1);

    while(1)
    {
        WDT_CLEAR();
        DelayUs(200000);
        PIN_TOGGLE(SEL1_PIN);
        PIN_TOGGLE(ENB_PIN);
    }
}
/**************************************/
/**************************************/
/**************************************/
