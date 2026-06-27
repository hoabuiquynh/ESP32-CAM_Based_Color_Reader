#ifndef COLOR_DETECT_H
#define COLOR_DETECT_H

#include <stdint.h>
#include "esp_camera.h"

typedef struct
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_data_t;

typedef struct
{
    rgb_data_t rgb;
    char color_name[16];
} color_result_t;

void color_detect_from_frame(camera_fb_t *fb,
                             rgb_data_t *out);

void detect_color(rgb_data_t *rgb,
                  color_result_t *result);

#endif