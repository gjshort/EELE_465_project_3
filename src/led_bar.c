#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "led_bar.h"

// * (P2.7, P2.6, P2.5, P2.4), (P4.7, P4.6, P4.5, P4.4)
//   used for 12 seg. LED bar anodes (RED), (GREEN)
// * P5.0, P5.1, P3.4 
//   used for 12 seg. LED bar cathodes

const uint16_t TB2_5_MS = 5000;

const uint16_t TB0_1_SEC  = 50000;
const uint16_t TB0_750_MS = 37500;
const uint16_t TB0_500_MS = 25000;
const uint16_t TB0_250_MS = 12500;

// Red pins occupying upper half of P2
#define RED_SEL0 P2SEL0
#define RED_SEL1 P2SEL1
#define RED_DIR  P2DIR
#define RED_OUT  P2OUT
const uint16_t LED_BAR_RED_PINS = 0x00F0;

// Green pins occupying upper half of P4
#define GRN_SEL0 P4SEL0
#define GRN_SEL1 P4SEL1
#define GRN_DIR  P4DIR
#define GRN_OUT  P4OUT
const uint16_t LED_BAR_GRN_PINS = 0x00F0;

// Segment cathode enable values
#define SEG_0_EN 0
#define SEG_1_EN 1
#define SEG_2_EN 2

// LED Pattern macros
#define PAT_2_MOVE_OUT 0
#define PAT_2_MOVE_IN  1
#define PAT_2_EDGES    0x0801   // xxxx |1000 0000 0001
#define PAT_2_MIDDLE   0x0060   // xxxx |0000 0110 0000
#define PAT_2_LEFT     0x0FC0   // xxxx |[oooo oo]xx xxxx
#define PAT_2_RIGHT    0x003F   // xxxx |xxxx  xx[oo oooo]

/**
 * Init TB0 and TB2 for use by the LED bar
 */
void init_led_bar_timers()
{
    // --------- TB0 ----------
    // LED_bar pattern state change time (default 1 sec.)
    TB0CTL |= TBCLR;            // Clear timers and dividers
    TB0CTL |= TBSSEL__SMCLK;    // Use SMCLK (1 MHz)
    TB0CTL |= MC__UP;           // Use UP mode for compares

    TB0CTL |= CNTL_0;           // 16-bit counter
    TB0CTL |= ID__4;            // Divide by 4
    TB0EX0 |= TBIDEX__5;        // Divide by 5

    TB0CCR0 = TB0_1_SEC;        // 1 sec. - LED_bar pattern period

    TB0CCTL0 &= ~CCIFG;         //Clear IRQ flag       
    TB0CCTL0 |= CCIE;           //Enable local interrupt

    // --------- TB2 ----------
    // LED_bar segment change rate
    TB2CTL |= TBCLR;            // Clear timers and dividers
    TB2CTL |= TBSSEL__SMCLK;    // Use SMCLK (1 MHz)
    TB2CTL |= MC__UP;           // Use UP mode for compares

    TB2CTL |= CNTL_0;           // 16-bit counter
    TB2CCR0 = TB2_5_MS;         // 5 ms. - LED_bar update rate

    TB2CCTL0 &= ~CCIFG;         //Clear IRQ flag       
    TB2CCTL0 |= CCIE;           //Enable local interrupt
}

/**
 * Initializes the GPIO ports used for
 * the 12 segment LED bar.
 */
void init_led_bar()
{
    // Init Red Anodes
    RED_SEL0 &= ~LED_BAR_RED_PINS;    // Set to Digital IO
    RED_SEL1 &= ~LED_BAR_RED_PINS;
    RED_DIR |= LED_BAR_RED_PINS;      // Set as output
    RED_OUT &= ~LED_BAR_RED_PINS;     // Clear output

    // Init Green Anodes
    GRN_SEL0 &= ~LED_BAR_GRN_PINS;
    GRN_SEL1 &= ~LED_BAR_GRN_PINS;
    GRN_DIR |= LED_BAR_GRN_PINS;
    GRN_OUT &= ~LED_BAR_GRN_PINS;

    // Init Segment 0 Cathode
    P5SEL0 &= ~BIT0;
    P5SEL1 &= ~BIT0;
    P5DIR |= BIT0;
    P5OUT &= ~BIT0;

    // Init Segment 1 Cathode
    P5SEL0 &= ~BIT1;
    P5SEL1 &= ~BIT1;
    P5DIR |= BIT1;
    P5OUT &= ~BIT1;

    // Init Segment 2 Cathode
    P3SEL0 &= ~BIT4;
    P3SEL1 &= ~BIT4;
    P3DIR |= BIT4;
    P3OUT &= ~BIT4;

    init_led_bar_timers();
}

/**
 * Clears the anodes of both colors
 * for the LED Bar
 */
void led_bar_clear_anodes()
{
    RED_OUT &= ~LED_BAR_RED_PINS;
    GRN_OUT &= ~LED_BAR_GRN_PINS;
}

/**
 * Updates the values on the anode bus
 * for the LED bar. 
 * @param led_bar - main's instance of the LED bar
 *
 * Updates the red/green anodes with the value to be displayed
 * in seg_data at the index pointed to by seg_ptr.
 */
void led_bar_write_anodes(volatile LED_BAR *led_bar)
{
    if(led_bar == NULL)
    {
        return;
    }

    if(led_bar->red == true)
    {
        // Move lower nibble of value to upper nibble of xOUT
        RED_OUT |= (led_bar->seg_data[led_bar->seg_ptr] << 4);
    }
    if(led_bar->green == true)
    {
        GRN_OUT |= (led_bar->seg_data[led_bar->seg_ptr] << 4);
    }
}

/**
 * Activates the proper segment on the LED bar
 * by pulling its cathode low.
 * @param led_bar - main's instance of the LED bar
 */
void led_bar_set_cathode(volatile LED_BAR *led_bar)
{
    if(led_bar == NULL)
    {
        return;
    }

    switch(led_bar->seg_ptr)
    {
    case SEG_0_EN:
        P3OUT |= BIT4;
        P5OUT |= BIT1;
        P5OUT &= ~BIT0;
        break;
    case SEG_1_EN:
        P5OUT |= BIT0;
        P3OUT |= BIT4;
        P5OUT &= ~BIT1;
        break;
    case SEG_2_EN:
        P5OUT |= BIT1;
        P5OUT |= BIT0;
        P3OUT &= ~BIT4;
        break;
    default:
        break;
    }
}

/**
 * Updates the state of the currently running LED pattern.
 * @param led_bar_pattern - main's instance of an LED pattern struct
 *
 * Depending on the current pattern specified in led_bar_pattern,
 * the pattern state will be advanced.
 */
void led_bar_change_pat_state(volatile LED_PATTERN *led_bar_pattern)
{
    switch(led_bar_pattern->pattern_num)
    {
    case 0: // Toggle Bits
    {
        led_bar_pattern->pattern ^= 0x0FFF;
        break;
    }
    case 1: // Up Counter
    { 
        if(led_bar_pattern->pattern >= 0x0FFF)
        {
            led_bar_pattern->pattern = 0x0000;
        }
        else
        {
            led_bar_pattern->pattern++;
        }
        break;
    }
    case 2: // Move in/out
    {
        if(led_bar_pattern->pattern == PAT_2_EDGES)         // At edge LEDs
        {
            led_bar_pattern->pattern_dir = PAT_2_MOVE_IN;   // Change dir to inward
        }
        else if(led_bar_pattern->pattern == PAT_2_MIDDLE)   // At middle LEDs
        {
            led_bar_pattern->pattern_dir = PAT_2_MOVE_OUT;  // Change dir to outward
        }

        // Shift bits left and right of middle in opposite directions
        uint16_t left_bits  = (led_bar_pattern->pattern & PAT_2_LEFT);
        uint16_t right_bits = (led_bar_pattern->pattern & PAT_2_RIGHT);
        if(led_bar_pattern->pattern_dir == PAT_2_MOVE_OUT)
        {
            left_bits = left_bits << 1;
            right_bits = right_bits >> 1;
        }
        else if(led_bar_pattern->pattern_dir == PAT_2_MOVE_IN)
        {
            left_bits = left_bits >> 1;
            right_bits = right_bits << 1;
        }
        led_bar_pattern->pattern = left_bits | right_bits;   // Put left and right bits together

        break;
    }
    case 3:
    {
        break;
    }
    case 4:
    {
        break;
    }
    case 5:
    {
        break;
    }
    default:
    {
        break;
    }
    }
}

/**
 * Advances to the next pattern to be displayed
 * on the led bar.
 * @param led_bar_pattern - main's instance of an LED pattern struct
 */
void led_bar_change_pattern(volatile LED_PATTERN* led_bar_pattern)
{
    if(led_bar_pattern->pattern_num >= 5)
    {
        led_bar_pattern->pattern_num = 0;
    }
    else 
    {
        led_bar_pattern->pattern_num++;
    }
    
    TB0CTL &= ~MC__STOP;    // Stop timer while updating CCR
    switch(led_bar_pattern->pattern_num)
    {
    case 0:
        led_bar_pattern->pattern = 0x0AAA;  // Every other bit = 1
        TB0CCR0 = TB0_1_SEC;
        break;
    case 1:
        led_bar_pattern->pattern = 0x0000;  // Start up counter at 0
        TB0CCR0 = TB0_500_MS;
        break;
    case 2:
        led_bar_pattern->pattern = PAT_2_MIDDLE;
        led_bar_pattern->pattern_dir = PAT_2_MOVE_OUT;
        TB0CCR0 = TB0_500_MS;
        break;
    case 3:

        break;
    case 4:

        break;
    case 5:

        break;
    default:
        break;
    }
    TB0CTL |= MC__UP;      // Restart timer
}

/**
 * Writes an LED pattern to the anode data of an LED bar
 * @param led_bar_pattern - main's instance of an LED pattern struct
 * @param led_bar         - main's instance of an LED bar
 * 
 * Maps bits [11:8] to segment 0
 * Maps bits [7:4]  to segment 1
 * Maps bits [3:0]  to segment 2
 */
void led_bar_pat_to_anodes(volatile LED_PATTERN *led_bar_pattern, volatile LED_BAR *led_bar)
{
    led_bar->seg_data[0] = (uint8_t)(led_bar_pattern->pattern >> 8);
    led_bar->seg_data[1] = (uint8_t)(led_bar_pattern->pattern >> 4);
    led_bar->seg_data[2] = (uint8_t)(led_bar_pattern->pattern);
}
