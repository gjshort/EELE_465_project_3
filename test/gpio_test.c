#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "gpio.h"

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    init_gpio();

    // Disable low-power mode
    PM5CTL0 &= ~LOCKLPM5;

    while(true)
    {
        if((P3IN & BIT5) != 0)
        {
            P3OUT |= BIT2;
            P3OUT |= BIT3;
        }
        if((P3IN & BIT6) != 0)
        {
            P3OUT &= ~BIT2;
            P3OUT |= BIT3;
        }
        if((P3IN & BIT7) != 0)
        {
            P3OUT |= BIT2;
            P3OUT &= ~BIT3;
        }

    }
}