#ifndef LED_H
#define LED_H

#include "color_detect.h"

void led_init(void);

void led_show_color(color_result_t *result);

#endif