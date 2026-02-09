#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "led_bar.h"
#include "gpio.h"

LED_BAR led_bar = {true, false, {0b1100, 0b0110, 0b0011}, 0};
int update_display = 0;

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
        if((P3IN & BIT5) != 0)  // Turn bar Red
        {
            led_bar.red = true;
            led_bar.green = false;
            /*
            P2OUT |= BIT7;
            P2OUT |= BIT6;
            P2OUT |= BIT5;
            P2OUT |= BIT4;
            P4OUT &= ~BIT7;
            P4OUT &= ~BIT6;
            P4OUT &= ~BIT5;
            P4OUT &= ~BIT4;
            */
        }
        if((P3IN & BIT6) != 0)  // Turn bar Green
        {
            led_bar.red = false;
            led_bar.green = true;
            /*
            P2OUT &= ~BIT7;
            P2OUT &= ~BIT6;
            P2OUT &= ~BIT5;
            P2OUT &= ~BIT4;
            P4OUT |= BIT7;
            P4OUT |= BIT6;
            P4OUT |= BIT5;
            P4OUT |= BIT4;
            */
        }
        if((P3IN & BIT7) != 0)  // Turn bar Yellow
        {
            led_bar.red = true;
            led_bar.green = true;
            /*
            P2OUT |= BIT7;
            P2OUT |= BIT6;
            P2OUT |= BIT5;
            P2OUT |= BIT4;
            P4OUT |= BIT7;
            P4OUT |= BIT6;
            P4OUT |= BIT5;
            P4OUT |= BIT4;
            */
        }
        if(update_display = 1)
        {
            led_bar_write_anodes(&led_bar);
            led_bar_set_cathode(&led_bar);
            led_bar.seg_ptr++;
            if(led_bar.seg_ptr > 2) led_bar.seg_ptr = 0;
            update_display = 0;
        }
    }
}

// Change LED pattern state - TB0
#pragma vector = TIMER0_B0_VECTOR
__interrupt void ISR_TB0_CCR0() {
    
    TB0CCTL0 &= ~CCIFG;     //Clear IRQ flag
}

// Toggle heartbeat LED - TB1
#pragma vector = TIMER1_B0_VECTOR
__interrupt void ISR_TB1_CCR0() {
    P3OUT ^= BIT2;          // Toggle P3.2 LED
    TB1CCTL0 &= ~CCIFG;     //Clear IRQ flag
}

// Change segment on LED Bar - TB2
#pragma vector = TIMER2_B0_VECTOR
__interrupt void ISR_TB2_CCR0() {
    update_display = 1;
    TB2CCTL0 &= ~CCIFG;     //Clear IRQ flag
}
