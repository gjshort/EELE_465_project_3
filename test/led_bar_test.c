#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "led_bar.h"
#include "gpio.h"


volatile LED_BAR led_bar = {.red = true, .green = false, 
                            .seg_data = {0b1100, 0b0110, 0b0011}, 
                            .seg_ptr = 0};

volatile bool change_led_bar_seg = false;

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
        }
        if((P3IN & BIT6) != 0)  // Turn bar Green
        {
            led_bar.red = false;
            led_bar.green = true;
        }
        if((P3IN & BIT7) != 0)  // Turn bar Yellow
        {
            led_bar.red = true;
            led_bar.green = true;
        }

        if(change_led_bar_seg == true)
        {
            led_bar_clear_anodes();
            led_bar_set_cathode(&led_bar);
            led_bar_write_anodes(&led_bar);
            // Activate next segment on the LED bar
            if(led_bar.seg_ptr <= 1) 
            {
                led_bar.seg_ptr++;
            }
            else 
            {
                led_bar.seg_ptr = 0;
            }
            change_led_bar_seg = false;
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
    change_led_bar_seg = true;
    TB2CCTL0 &= ~CCIFG;     //Clear IRQ flag
}
