#ifndef LED_BAR_H
#define LED_BAR_H

// * P2.7, P2.6, P2.5, P2.4, P4.7, P4.6, P4.5, P4.4
//   used for 12 seg. LED bar anodes
// * P5.0, P5.1, P3.4 
//   used for 12 seg. LED bar cathodes

extern const uint16_t TB2_1_MS;

extern const uint16_t TB0_1_SEC;
extern const uint16_t TB0_750_MS;
extern const uint16_t TB0_500_MS;
extern const uint16_t TB0_250_MS;

typedef struct LED_PATTERN 
{
    uint8_t pattern_num;
    uint8_t pattern_dir;
    uint16_t pattern;
} LED_PATTERN;

/**
 * Data structure to hold color and data
 * information about the 12 segment LED bar.
 */
typedef struct LED_BAR
{
    bool    red;            // Display color
    bool    green;
    uint8_t seg_data[3];    // Segment data
    uint8_t seg_ptr;        // Current active segment
} LED_BAR;

void init_led_bar_timers();
void init_led_bar();
void led_bar_clear_anodes();
void led_bar_write_anodes(volatile LED_BAR*);
void led_bar_set_cathode(volatile LED_BAR*);
void led_bar_change_pat_state(volatile LED_PATTERN*);
void led_bar_change_pattern(volatile LED_PATTERN*);
void led_bar_pat_to_anodes(volatile LED_PATTERN*, volatile LED_BAR*);

#endif
