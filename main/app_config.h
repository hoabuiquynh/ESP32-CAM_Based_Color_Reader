/**
 * @file app_config.h
 * @brief  Cau hinh trung tam: chan GPIO, hang so phan cung va tham so he thong.
 */
#pragma once

#include "driver/gpio.h"

/* =======================================================================
 *  1. CHAN CAMERA (AI-Thinker ESP32-CAM)
 * ======================================================================= */
#define CAM_PIN_PWDN     32
#define CAM_PIN_RESET    -1
#define CAM_PIN_XCLK      0
#define CAM_PIN_SIOD     26
#define CAM_PIN_SIOC     27
#define CAM_PIN_D7       35
#define CAM_PIN_D6       34
#define CAM_PIN_D5       39
#define CAM_PIN_D4       36
#define CAM_PIN_D3       21
#define CAM_PIN_D2       19
#define CAM_PIN_D1       18
#define CAM_PIN_D0        5
#define CAM_PIN_VSYNC    25
#define CAM_PIN_HREF     23
#define CAM_PIN_PCLK     22

#define CAM_XCLK_FREQ_HZ   10000000
#define CAM_FRAME_WIDTH    160     /* FRAMESIZE_QQVGA */
#define CAM_FRAME_HEIGHT   120

/* =======================================================================
 *  2. CHAN OLED SSD1306 (I2C)
 * ======================================================================= */
#define OLED_I2C_SDA_GPIO   15
#define OLED_I2C_SCL_GPIO   14
#define OLED_I2C_ADDR       0x3C
#define OLED_I2C_FREQ_HZ    400000
#define OLED_WIDTH          128
#define OLED_HEIGHT         64

/* =======================================================================
 *  3. CHAN LED WS2812 (NeoPixel)
 * ======================================================================= */
#define LED_STRIP_GPIO      2
#define LED_STRIP_NUM_LEDS  1
#define LED_STRIP_BRIGHTNESS_PERCENT  60

/* =======================================================================
 *  4. CHAN NUT NHAN
 *  GPIO13 la 1 trong vai chan con "trong" tren board AI-Thinker (khong dung
 *  cho camera/OLED/LED, khong phai chan strapping boot quan trong). Doi tai
 *  day neu board cua ban da dung GPIO13 cho viec khac.
 * ======================================================================= */
#define BUTTON_GPIO         GPIO_NUM_13
#define BUTTON_DEBOUNCE_MS  60

/* =======================================================================
 *  5. THAM SO PHIEN DOC MAU
 * ======================================================================= */
#define SESSION_WARMUP_FRAMES     6
#define SESSION_STABLE_FRAMES     6
#define SESSION_HOLD_MS           3000
#define FRAME_PERIOD_MS           120
#define CAMERA_POWERUP_SETTLE_MS  400

#define COLOR_EMA_ALPHA           0.35f

/* ROI (Region Of Interest) trung tam khung hinh */
#define ROI_X0_NUM 1
#define ROI_X0_DEN 4
#define ROI_X1_NUM 3
#define ROI_X1_DEN 4
#define ROI_Y0_NUM 1
#define ROI_Y0_DEN 4
#define ROI_Y1_NUM 3
#define ROI_Y1_DEN 4
