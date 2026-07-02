/**
 * @file camera.c
 * @brief Cai dat camera. Da doi chieu tat ca ten truong camera_config_t voi
 *        header chinh thuc esp_camera.h (pin_sccb_sda/scl la ten hien hanh,
 *        khong phai pin_sscb_sda/scl da bi deprecated; ledc_timer/ledc_channel
 *        van con; fb_location/grab_mode/jpeg_quality deu hop le).
 */
#include "camera.h"
#include "app_config.h"

#include "esp_camera.h"
#include "esp_log.h"
#include "driver/gpio.h"

static const char *TAG = "camera";

esp_err_t camera_init(void)
{
    camera_config_t config = {
        .pin_pwdn  = CAM_PIN_PWDN,
        .pin_reset = CAM_PIN_RESET,
        .pin_xclk  = CAM_PIN_XCLK,
        .pin_sccb_sda = CAM_PIN_SIOD,
        .pin_sccb_scl = CAM_PIN_SIOC,
        .pin_d7 = CAM_PIN_D7,
        .pin_d6 = CAM_PIN_D6,
        .pin_d5 = CAM_PIN_D5,
        .pin_d4 = CAM_PIN_D4,
        .pin_d3 = CAM_PIN_D3,
        .pin_d2 = CAM_PIN_D2,
        .pin_d1 = CAM_PIN_D1,
        .pin_d0 = CAM_PIN_D0,
        .pin_vsync = CAM_PIN_VSYNC,
        .pin_href  = CAM_PIN_HREF,
        .pin_pclk  = CAM_PIN_PCLK,

        .xclk_freq_hz = CAM_XCLK_FREQ_HZ,
        .ledc_timer   = LEDC_TIMER_0,
        .ledc_channel = LEDC_CHANNEL_0,

        .pixel_format = PIXFORMAT_RGB565,
        .frame_size   = FRAMESIZE_QQVGA,    /* 160x120 */
        .jpeg_quality = 12,                 /* khong dung JPEG nhung van dien cho day du */
        .fb_count     = 2,                  /* bo dem doi, giong code Arduino goc */
        .fb_location  = CAMERA_FB_IN_DRAM,   /* QQVGA RGB565 x2 buffer ~75KB - vua du DRAM,
                                               * KHONG can PSRAM (board nay dang chua bat PSRAM
                                               * trong sdkconfig hien tai - xem README muc Debug) */
        .grab_mode    = CAMERA_GRAB_WHEN_EMPTY,
    };

    ESP_LOGI(TAG, "Bat dau esp_camera_init() - neu log dung lai day qua lau, "
                   "kha nang cao la camera khong phan hoi (xem README muc Debug)");
    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Khoi tao camera THAT BAI! (err=0x%x)", err);
        return err;
    }

    sensor_t *s = esp_camera_sensor_get();
    if (s != NULL) {
        s->set_whitebal(s, 1);
        s->set_awb_gain(s, 1);
        s->set_wb_mode(s, 0);
        s->set_exposure_ctrl(s, 1);
        s->set_aec2(s, 1);
        s->set_gain_ctrl(s, 1);
        s->set_bpc(s, 1);
        s->set_wpc(s, 1);
        s->set_lenc(s, 1);
        s->set_saturation(s, 2);
        s->set_contrast(s, 1);
    } else {
        ESP_LOGW(TAG, "Khong lay duoc sensor_t, bo qua tinh chinh AWB/AEC");
    }

    ESP_LOGI(TAG, "Khoi tao camera thanh cong");
    return ESP_OK;
}

void camera_power_up(void)
{
    gpio_set_level((gpio_num_t)CAM_PIN_PWDN, 0);
}

void camera_power_down(void)
{
    gpio_set_level((gpio_num_t)CAM_PIN_PWDN, 1);
}

esp_err_t camera_capture_roi_average(uint8_t *r_avg, uint8_t *g_avg, uint8_t *b_avg)
{
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
        ESP_LOGW(TAG, "Capture loi (khong lay duoc framebuffer)");
        return ESP_FAIL;
    }

    const int frame_w = CAM_FRAME_WIDTH;
    const int frame_h = CAM_FRAME_HEIGHT;

    const int roi_x0 = (frame_w * ROI_X0_NUM) / ROI_X0_DEN;
    const int roi_x1 = (frame_w * ROI_X1_NUM) / ROI_X1_DEN;
    const int roi_y0 = (frame_h * ROI_Y0_NUM) / ROI_Y0_DEN;
    const int roi_y1 = (frame_h * ROI_Y1_NUM) / ROI_Y1_DEN;

    uint32_t r_sum = 0, g_sum = 0, b_sum = 0, count = 0;

    for (int row = roi_y0; row < roi_y1; row++) {
        for (int col = roi_x0; col < roi_x1; col++) {
            int idx = (row * frame_w + col) * 2; /* RGB565 = 2 byte/pixel */
            if (idx + 1 >= (int)fb->len) {
                continue;
            }
            uint8_t b1 = fb->buf[idx];
            uint8_t b2 = fb->buf[idx + 1];

            r_sum += ((b1 & 0xF8) >> 3) * 255 / 31;
            g_sum += (((b1 & 0x07) << 3) | ((b2 & 0xE0) >> 5)) * 255 / 63;
            b_sum += (b2 & 0x1F) * 255 / 31;
            count++;
        }
    }

    esp_camera_fb_return(fb);

    if (count == 0) {
        return ESP_FAIL;
    }

    *r_avg = (uint8_t)(r_sum / count);
    *g_avg = (uint8_t)(g_sum / count);
    *b_avg = (uint8_t)(b_sum / count);
    return ESP_OK;
}
