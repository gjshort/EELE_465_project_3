#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "utils.h"

const uint16_t TB1_1_SEC  = 50000;

const uint16_t TB2_5_MS = 5000;

const uint16_t TB0_1_SEC  = 50000;
const uint16_t TB0_750_MS = 37500;
const uint16_t TB0_500_MS = 25000;
const uint16_t TB0_250_MS = 12500;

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
