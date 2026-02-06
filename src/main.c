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
    }
}
