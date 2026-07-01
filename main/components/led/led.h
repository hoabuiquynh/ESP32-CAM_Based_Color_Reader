/**
 * @file led.h
 * @brief Dieu khien den LED WS2812 (NeoPixel) bao sang theo mau camera doc duoc.
 */
#pragma once

#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t led_init(void);
esp_err_t led_set_color(uint8_t r, uint8_t g, uint8_t b);
esp_err_t led_off(void);

#ifdef __cplusplus
}
#endif
