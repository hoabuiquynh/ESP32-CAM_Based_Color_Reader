#ifndef CAMERA_H
#define CAMERA_H

#include "esp_err.h"
#include "color_detect.h"

esp_err_t camera_init(void);

esp_err_t camera_capture(rgb_data_t *rgb);

#endif