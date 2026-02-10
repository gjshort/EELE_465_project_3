#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "led_bar.h"

// * P2.7, P2.6, P2.5, P2.4, P4.7, P4.6, P4.5, P4.4
//   used for 12 seg. LED bar anodes
// * P5.0, P5.1, P3.4 
//   used for 12 seg. LED bar cathodes

const uint16_t TB2_1_MS = 1000;

void init_led_bar_timer()
{
    // --------- TB2 ----------
    // LED_bar pattern state change time (default 1 sec.)
    TB2CTL |= TBCLR;            // Clear timers and dividers
    TB2CTL |= TBSSEL__SMCLK;    // Use SMCLK (1 MHz)
    TB2CTL |= MC__UP;           // Use UP mode for compares

    TB2CTL |= CNTL_0;           // 16-bit counter
    //TB2CTL |= ID__4;            // Divide by 4
    //TB2EX0 |= TBIDEX__5;        // Divide by 5

    TB2CCR0 = 5000;         // 1 ms. - LED_bar update rate

    TB2CCTL0 &= ~CCIFG;         //Clear IRQ flag       
    TB2CCTL0 |= CCIE;           //Enable local interrupt
}

/**
 * Initializes the GPIO ports used for
 * the 12 segment LED bar.
 */
void init_led_bar()
{
    // P2.7 (Red 0)
    P2SEL0 &= ~BIT7;    // Set to Digital IO
    P2SEL1 &= ~BIT7;
    P2DIR |= BIT7;      // Set as output
    P2OUT &= ~BIT7;     // Clear output

    // P2.6 (Red 1)
    P2SEL0 &= ~BIT6;
    P2SEL1 &= ~BIT6;
    P2DIR |= BIT6;
    P2OUT &= ~BIT6;

    // P2.5 (Red 2)
    P2SEL0 &= ~BIT5;
    P2SEL1 &= ~BIT5;
    P2DIR |= BIT5;
    P2OUT &= ~BIT5;

    // P2.4 (Red 3)
    P2SEL0 &= ~BIT4;
    P2SEL1 &= ~BIT4;
    P2DIR |= BIT4;
    P2OUT &= ~BIT4;

    // P4.7 (Green 0)
    P4SEL0 &= ~BIT7;
    P4SEL1 &= ~BIT7;
    P4DIR |= BIT7;
    P4OUT &= ~BIT7;

    // P4.6 (Green 1)
    P4SEL0 &= ~BIT6;
    P4SEL1 &= ~BIT6;
    P4DIR |= BIT6;
    P4OUT &= ~BIT6;

    // P4.5 (Green 2)
    P4SEL0 &= ~BIT5;
    P4SEL1 &= ~BIT5;
    P4DIR |= BIT5;
    P4OUT &= ~BIT5;

    // P4.4 (Green 3)
    P4SEL0 &= ~BIT4;
    P4SEL1 &= ~BIT4;
    P4DIR |= BIT4;
    P4OUT &= ~BIT4;

    // P5.0 (Seg 0)
    P5SEL0 &= ~BIT0;
    P5SEL1 &= ~BIT0;
    P5DIR |= BIT0;
    P5OUT &= ~BIT0;

    // P5.1 (Seg 1)
    P5SEL0 &= ~BIT1;
    P5SEL1 &= ~BIT1;
    P5DIR |= BIT1;
    P5OUT &= ~BIT1;

    // P3.4 (Seg 2)
    P3SEL0 &= ~BIT4;
    P3SEL1 &= ~BIT4;
    P3DIR |= BIT4;
    P3OUT &= ~BIT4;

    init_led_bar_timer();
}

const uint16_t CLEAR_RED = 0x00F0;
const uint16_t CLEAR_GREEN = 0x00F0;

void led_bar_clear_anodes()
{
    P2OUT &= ~CLEAR_RED;
    P4OUT &= ~CLEAR_GREEN;
}

/**
 * Updates the values on the anode bus
 * for the LED bar
 */
void led_bar_write_anodes(LED_BAR *led_bar)
{
    // P2.7, P2.6, P2.5, P2.4 (Red)
    // P4.7, P4.6, P4.5, P4.4 (Green)
    if(led_bar->red == true)
    {
        P2OUT |= (led_bar->seg_data[led_bar->seg_ptr] << 4);
    }
    if(led_bar->green == true)
    {
        P4OUT |= (led_bar->seg_data[led_bar->seg_ptr] << 4);
    }
}

void led_bar_set_cathode(LED_BAR *led_bar)
{
    // P5.0, P5.1, P3.4 (Seg 0,1,2)
    switch(led_bar->seg_ptr)
    {
    case 0:
        P3OUT |= BIT4;
        P5OUT |= BIT1;
        P5OUT &= ~BIT0;
        break;
    case 1:
        P5OUT |= BIT0;
        P3OUT |= BIT4;
        P5OUT &= ~BIT1;
        break;
    case 2:
        P5OUT |= BIT1;
        P5OUT |= BIT0;
        P3OUT &= ~BIT4;
        break;
    default:
        break;
    }
}
