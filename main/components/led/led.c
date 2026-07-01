/**
 * @file led.c
 * @brief Cai dat dieu khien LED WS2812 bang component "led_strip" (RMT backend).
 *        Da doi chieu lai field name voi tai lieu chinh thuc (led_pixel_format,
 *        led_model, flags.invert_out, flags.with_dma) - khop voi cac ban
 *        2.2.x - 2.5.x hien tai cua espressif/led_strip.
 */
#include "led.h"
#include "app_config.h"

#include "led_strip.h"
#include "esp_log.h"

static const char *TAG = "led";
static led_strip_handle_t s_strip = NULL;

esp_err_t led_init(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_STRIP_GPIO,
        .max_leds       = LED_STRIP_NUM_LEDS,
        .led_pixel_format = LED_PIXEL_FORMAT_GRB,
        .led_model         = LED_MODEL_WS2812,
        .flags = {
            .invert_out = false,
        },
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src       = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10 * 1000 * 1000, /* 10MHz, du do phan giai cho WS2812 */
        .flags = {
            .with_dma = false,
        },
    };

    esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &s_strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Khong the khoi tao led_strip (err=0x%x)", err);
        return err;
    }

    return led_off();
}

esp_err_t led_set_color(uint8_t r, uint8_t g, uint8_t b)
{
    if (s_strip == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    uint16_t r_scaled = ((uint16_t)r * LED_STRIP_BRIGHTNESS_PERCENT) / 100;
    uint16_t g_scaled = ((uint16_t)g * LED_STRIP_BRIGHTNESS_PERCENT) / 100;
    uint16_t b_scaled = ((uint16_t)b * LED_STRIP_BRIGHTNESS_PERCENT) / 100;

    esp_err_t err = led_strip_set_pixel(s_strip, 0, (uint8_t)r_scaled, (uint8_t)g_scaled, (uint8_t)b_scaled);
    if (err != ESP_OK) {
        return err;
    }
    return led_strip_refresh(s_strip);
}

esp_err_t led_off(void)
{
    if (s_strip == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    return led_strip_clear(s_strip);
}
