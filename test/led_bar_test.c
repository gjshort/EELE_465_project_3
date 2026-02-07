#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "led_bar.h"
#include "gpio.h"

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    init_gpio();
    init_led_bar();

    // Disable low-power mode
    PM5CTL0 &= ~LOCKLPM5;
    __enable_interrupt();	//Enable global IRQs

    while(true)
    {
        if((P3IN & BIT5) != 0)  // TUrn bar Red
        {
            P2OUT |= BIT7;
            P2OUT |= BIT6;
            P2OUT |= BIT5;
            P2OUT |= BIT4;
            P4OUT &= ~BIT7;
            P4OUT &= ~BIT6;
            P4OUT &= ~BIT5;
            P4OUT &= ~BIT4;

        }
        if((P3IN & BIT6) != 0)  // Turn bar Green
        {
            P2OUT &= ~BIT7;
            P2OUT &= ~BIT6;
            P2OUT &= ~BIT5;
            P2OUT &= ~BIT4;
            P4OUT |= BIT7;
            P4OUT |= BIT6;
            P4OUT |= BIT5;
            P4OUT |= BIT4;
        }
        if((P3IN & BIT7) != 0)  // Turn bar Yellow
        {
            P2OUT |= BIT7;
            P2OUT |= BIT6;
            P2OUT |= BIT5;
            P2OUT |= BIT4;
            P4OUT |= BIT7;
            P4OUT |= BIT6;
            P4OUT |= BIT5;
            P4OUT |= BIT4;
        }
    }
}

// Change LED pattern state
#pragma vector = TIMER0_B0_VECTOR
__interrupt void ISR_TB0_CCR0() {
    
    TB0CCTL0 &= ~CCIFG;     //Clear IRQ flag
}

// Toggle heartbeat LED
#pragma vector = TIMER1_B0_VECTOR
__interrupt void ISR_TB1_CCR0() {
    P3OUT ^= BIT2;          // Toggle P3.2 LED
    TB1CCTL0 &= ~CCIFG;     //Clear IRQ flag
}