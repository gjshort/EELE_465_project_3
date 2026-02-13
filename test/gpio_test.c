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
    
    __enable_interrupt();	//Enable global IRQs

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
        if((P1IN & BIT4) != 0)
        {
            P3OUT &= ~BIT2;
            P3OUT &= ~BIT3;
        }

    }
}


// Change LED pattern state
#pragma vector = TIMER0_B0_VECTOR
__interrupt void ISR_TB0_CCR0() {
    P3OUT ^= BIT3;          //
    TB0CCTL0 &= ~CCIFG;     //Clear IRQ flag
}

// Toggle heartbeat LED
#pragma vector = TIMER1_B0_VECTOR
__interrupt void ISR_TB1_CCR0() {
    P3OUT ^= BIT2;          // Toggle P3.2 LED
    TB1CCTL0 &= ~CCIFG;     //Clear IRQ flag
}
