/**
 * @file camera.h
 * @brief Quan ly camera OV2640 qua component "esp32-camera".
 */
#pragma once

#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t camera_init(void);
void camera_power_up(void);
void camera_power_down(void);
esp_err_t camera_capture_roi_average(uint8_t *r_avg, uint8_t *g_avg, uint8_t *b_avg);

#ifdef __cplusplus
}
#endif
