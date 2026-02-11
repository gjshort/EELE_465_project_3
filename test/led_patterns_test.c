#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "led_bar.h"
#include "gpio.h"

volatile LED_BAR led_bar = {.red = true, .green = false, 
                            .seg_data = {0}, 
                            .seg_ptr = 0};

// Default LED pattern state
LED_PATTERN led_bar_pattern = { .pattern_num = 0,
                                .pattern_dir = 0,
                                .pattern = 0x0AAA };

volatile bool change_led_bar_seg = false;
volatile bool update_led_bar_pat_state = false;

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    init_gpio();

    init_led_bar();

    // Disable low-power mode
    PM5CTL0 &= ~LOCKLPM5;
    __enable_interrupt();	//Enable global IRQs

    bool is_pattern_change_button_low = true;
    while(true)
    {
        
        if((P3IN & BIT5) != 0 && is_pattern_change_button_low == true)  // Change pattern number
        {
            led_bar_change_pattern(&led_bar_pattern);
            int i;
            for (i = 0; i < 5000; i++) {}
            is_pattern_change_button_low = false;
        }
        if((P3IN & BIT5) == 0 && is_pattern_change_button_low == false)
        {
            is_pattern_change_button_low = true;
            int i;
            for (i = 0; i < 5000; i++) {}
        }
        /*
        if((P3IN & BIT6) != 0)
        {
            
        }
        if((P3IN & BIT7) != 0)
        {
            
        }
        */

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

        if(update_led_bar_pat_state == true)
        {
            // Change pattern state and update LED bar segment data
            led_bar_change_pat_state(&led_bar_pattern);
            led_bar.seg_data[0] = (uint8_t)(led_bar_pattern.pattern >> 8);
            led_bar.seg_data[1] = (uint8_t)(led_bar_pattern.pattern >> 4);
            led_bar.seg_data[2] = (uint8_t)(led_bar_pattern.pattern);
            update_led_bar_pat_state = false;
        }

    }
}

// Change LED pattern state - TB0
#pragma vector = TIMER0_B0_VECTOR
__interrupt void ISR_TB0_CCR0() {
    update_led_bar_pat_state = true;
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
