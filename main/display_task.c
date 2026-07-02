/**
 * @file display_task.c
 * @brief TASK 3 (Core 0 - PRO_CPU, cung nhom "ngoai vi" voi camera_task):
 *        nhan ket qua da xu ly tu process_task, hien thi ra OLED + dieu khien LED.
 *
 * Tach rieng khoi camera_task de mot task chi lo 1 viec duy nhat (de doc, de
 * debug, de bao ve do an: "task nay chi dung de xuat du lieu ra ngoai vi hien thi").
 */
#include "app_tasks.h"
#include "app_config.h"
#include "led.h"
#include "oled.h"

#include <stdio.h>
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "display_task";

void display_task(void *arg)
{
    (void)arg;
    ESP_LOGI(TAG, "display_task bat dau tren core %d", xPortGetCoreID());

    char line1[24];
    char line2[24];

    for (;;) {
        xEventGroupWaitBits(g_system_event_group, SYSTEM_ACTIVE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

        while (xEventGroupGetBits(g_system_event_group) & SYSTEM_ACTIVE_BIT) {
            color_result_t result;
            if (xQueueReceive(g_result_queue, &result, pdMS_TO_TICKS(200)) != pdTRUE) {
                continue;
            }

            led_set_color(result.r, result.g, result.b);

            oled_clear();
            snprintf(line1, sizeof(line1), "RGB:%3d,%3d,%3d", result.r, result.g, result.b);
            oled_draw_text(0, 0, 1, line1);

            snprintf(line2, sizeof(line2), "H:%3.0f S:%3.0f%%V:%3.0f%%",
                     result.h, result.s * 100.0f, result.v * 100.0f);
            oled_draw_text(0, 10, 1, line2);

            oled_draw_hline(0, 21, OLED_WIDTH);
            oled_draw_text(0, 28, 2, result.color_name);
            oled_flush();
        }
    }
}
