#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "gpio.h"

// --------------------------------- MAIN -------------------------------------
int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    init_gpio();

    PM5CTL0 &= ~LOCKLPM5;   // Disable low-power mode
    __enable_interrupt();	// Enable global IRQs

    while(true)
    {
    }
}
// ------------------------------- END MAIN -----------------------------------


// ------------------------ Interrupt Service Routines ------------------------
// Toggle heartbeat LED
#pragma vector = TIMER0_B0_VECTOR
__interrupt void ISR_TB0_CCR0() {
    P3OUT ^= BIT2;          // Toggle P3.3 LED
    TB0CCTL0 &= ~CCIFG;     //Clear IRQ flag
}

// Change LED pattern state
#pragma vector = TIMER1_B0_VECTOR
__interrupt void ISR_TB1_CCR0() {
    P3OUT ^= BIT3;          // TO BE UPDATED
    TB1CCTL0 &= ~CCIFG;     //Clear IRQ flag
}
// --------------------- END Interrupt Service Routines ------------------------