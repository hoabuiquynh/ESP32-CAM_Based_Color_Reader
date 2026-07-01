/**
 * @file color_detect.h
 * @brief  Xu ly mau: RGB -> HSV, phan loai ten mau, va bo loc EMA lam muot tin hieu.
 *
 * Module nay KHONG phu thuoc esp32-camera hay bat ky header ESP-IDF nao,
 * nen co the bien dich va kiem thu doc lap tren PC bang gcc thuong
 * truoc khi nhung vao firmware (da kiem thu rieng truoc khi giao).
 */
#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float h;
    float s;
    float v;
} hsv_t;

typedef struct {
    float r;
    float g;
    float b;
    bool  initialized;
} ema_filter_t;

hsv_t color_rgb_to_hsv(uint8_t r, uint8_t g, uint8_t b);
const char *color_get_name(hsv_t hsv);
void color_ema_reset(ema_filter_t *f);
void color_ema_apply(ema_filter_t *f, uint8_t r_raw, uint8_t g_raw, uint8_t b_raw,
                      float alpha, uint8_t *r_out, uint8_t *g_out, uint8_t *b_out);

#ifdef __cplusplus
}
#endif
