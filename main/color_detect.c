#include "color_detect.h"
#include "esp_camera.h"

void color_detect_from_frame(camera_fb_t *fb, rgb_data_t *out)
{
    uint16_t *pixels = (uint16_t *)fb->buf;
    int count = fb->len / 2;

    uint32_t r_sum = 0, g_sum = 0, b_sum = 0;

    for (int i = 0; i < count; i++)
    {
        uint16_t p = pixels[i];

        uint8_t r5 = (p >> 11) & 0x1F;
        uint8_t g6 = (p >> 5) & 0x3F;
        uint8_t b5 = p & 0x1F;

        r_sum += (r5 * 255) / 31;
        g_sum += (g6 * 255) / 63;
        b_sum += (b5 * 255) / 31;
    }

    out->r = r_sum / count;
    out->g = g_sum / count;
    out->b = b_sum / count;
}