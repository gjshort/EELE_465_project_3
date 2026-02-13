#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stdint.h>
#include "led_bar.h"
#include "led_pattern.h"

extern const uint16_t TB1_1_SEC;

extern const uint16_t TB2_5_MS;

extern const uint16_t TB0_1_SEC;
extern const uint16_t TB0_750_MS;
extern const uint16_t TB0_500_MS;
extern const uint16_t TB0_250_MS;

void led_bar_pat_to_anodes(volatile LED_PATTERN*, volatile LED_BAR*);

#endif
