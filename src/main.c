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
