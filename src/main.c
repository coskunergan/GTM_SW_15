/*
 * GTM Induction Driver
 *
 * Created: 24.02.2021
 * Author : Coskun ERGAN
 */

#include <string.h>
#include <stdio.h>
#include "sam.h"
#include "plib_port.h"

/**************************************/
/**************************************/
/**************************************/
void DelayMs(uint32_t ms)
{
    volatile uint32_t t;
    for(t = 0; t < 1000; t++)
    {
        __NOP();
    }
}
/**************************************/
int main(void)
{
    PORT_GroupOutputEnable(PORT_GROUP_0, PORT_PA28);
    while(1)
    {
        DelayMs(100);
				PORT_GroupToggle(PORT_GROUP_0, PORT_PA28);			
    }
}
/**************************************/
/**************************************/
/**************************************/
