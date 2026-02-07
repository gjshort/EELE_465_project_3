#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

// P3.2 = Heartbeat LED
// P3.3 = LED_Bar status LED
// P3.5 = LED_Bar mode change button
// P3.6 = LED_Bar state change button
// P3.7 = LED_Bar color change button

extern const uint16_t TB0_1_SEC;
extern const uint16_t TB0_750_MS;
extern const uint16_t TB0_500_MS;
extern const uint16_t TB0_250_MS;

void init_heartbeat_led();
void init_bar_status_led();
void init_bar_mode_button();
void init_bar_state_button();
void init_bar_color_button();
void init_gpio_timers();
void init_gpio();

#endif
