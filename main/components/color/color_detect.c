/**
 * @file color_detect.c
 * @brief Cai dat thuat toan xu ly mau - port 1:1 tu logic Arduino (rgbToHSV / getColorName / EMA)
 *        sang C chuan ESP-IDF, chi thay String -> const char*.
 */
#include "color_detect.h"

#include <math.h>

#ifndef MAX3
#define MAX3(a, b, c) ((a) > (b) ? ((a) > (c) ? (a) : (c)) : ((b) > (c) ? (b) : (c)))
#endif
#ifndef MIN3
#define MIN3(a, b, c) ((a) < (b) ? ((a) < (c) ? (a) : (c)) : ((b) < (c) ? (b) : (c)))
#endif

hsv_t color_rgb_to_hsv(uint8_t r, uint8_t g, uint8_t b)
{
    float rf = r / 255.0f;
    float gf = g / 255.0f;
    float bf = b / 255.0f;

    float cmax  = MAX3(rf, gf, bf);
    float cmin  = MIN3(rf, gf, bf);
    float delta = cmax - cmin;

    hsv_t hsv;
    hsv.v = cmax;
    hsv.s = (cmax < 0.001f) ? 0.0f : (delta / cmax);

    if (delta < 0.001f) {
        hsv.h = 0.0f;
    } else if (cmax == rf) {
        hsv.h = 60.0f * ((gf - bf) / delta);
    } else if (cmax == gf) {
        hsv.h = 60.0f * (((bf - rf) / delta) + 2.0f);
    } else {
        hsv.h = 60.0f * (((rf - gf) / delta) + 4.0f);
    }

    if (hsv.h < 0.0f) {
        hsv.h += 360.0f;
    }

    return hsv;
}

const char *color_get_name(hsv_t hsv)
{
    float h = hsv.h;
    float s = hsv.s;
    float v = hsv.v;

    /* 1. Nhom khong mau (achromatic) - xet do sang v va do bao hoa s truoc */
    if (v < 0.15f) {
        return "Black";
    }
    if (v > 0.75f && s < 0.15f) {
        return "White";
    }
    if (s < 0.20f) {
        return "Gray";
    }

    /* 2. Truong hop dac biet: mau nau (ve ban chat la do/cam nhung toi mau) */
    if (h >= 0.0f && h < 40.0f && s > 0.28f && v < 0.50f) {
        return "Brown";
    }

    /* 3. Xet theo vong tron mau Hue (0 - 360 do) */
    if (h >= 335.0f || h < 15.0f) {
        return "Red";
    }
    if (h >= 15.0f && h < 45.0f) {
        return "Orange";
    }
    if (h >= 45.0f && h < 65.0f) {
        return "Yellow";
    }
    if (h >= 65.0f && h < 155.0f) {
        return "Green";
    }
    if (h >= 155.0f && h < 195.0f) {
        return "Cyan";
    }
    if (h >= 195.0f && h < 245.0f) {
        return "Blue";
    }
    if (h >= 245.0f && h < 295.0f) {
        return "Purple";
    }
    if (h >= 295.0f && h < 335.0f) {
        return "Pink";
    }

    return "Unknown";
}

void color_ema_reset(ema_filter_t *f)
{
    f->r = 0.0f;
    f->g = 0.0f;
    f->b = 0.0f;
    f->initialized = false;
}

void color_ema_apply(ema_filter_t *f, uint8_t r_raw, uint8_t g_raw, uint8_t b_raw,
                      float alpha, uint8_t *r_out, uint8_t *g_out, uint8_t *b_out)
{
    if (!f->initialized) {
        /* Chay lan dau (hoac sau khi reset luc thuc day): khoi tao bien loc bang gia tri tho */
        f->r = (float)r_raw;
        f->g = (float)g_raw;
        f->b = (float)b_raw;
        f->initialized = true;
    } else {
        f->r = (alpha * r_raw) + ((1.0f - alpha) * f->r);
        f->g = (alpha * g_raw) + ((1.0f - alpha) * f->g);
        f->b = (alpha * b_raw) + ((1.0f - alpha) * f->b);
    }

    *r_out = (uint8_t)f->r;
    *g_out = (uint8_t)f->g;
    *b_out = (uint8_t)f->b;
}
