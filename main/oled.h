#ifndef OLED_H
#define OLED_H

#include "color_detect.h"

void oled_init(void);

void oled_show_color(color_result_t *result);

#endif