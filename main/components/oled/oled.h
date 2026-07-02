/**
 * @file oled.h
 * @brief Driver SSD1306 128x64 qua I2C (driver i2c_master moi cua ESP-IDF >=5.2).
 */
#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t oled_init(void);
void oled_clear(void);
esp_err_t oled_flush(void);
esp_err_t oled_set_power(bool on);
void oled_draw_text(int x, int y, int scale, const char *text);
void oled_draw_hline(int x, int y, int w);

#ifdef __cplusplus
}
#endif
