/**
 * @file process_task.c
 * @brief TASK 2 (Core 1 - APP_CPU): chuyen trach tinh toan.
 *
 * Nhan RGB tho tu camera_task qua g_frame_queue, loc EMA, doi sang HSV,
 * phan loai ten mau, gui ket qua cho display_task qua g_result_queue.
 */
#include "app_tasks.h"
#include "app_config.h"
#include "color_detect.h"

#include <string.h>
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "process_task";

void process_task(void *arg)
{
    (void)arg;
    ESP_LOGI(TAG, "process_task bat dau tren core %d", xPortGetCoreID());

    ema_filter_t ema;

    for (;;) {
        xEventGroupWaitBits(g_system_event_group, SYSTEM_ACTIVE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);
        color_ema_reset(&ema); /* moi phien doc mau bat dau lai bo loc tu dau */

        while (xEventGroupGetBits(g_system_event_group) & SYSTEM_ACTIVE_BIT) {
            raw_rgb_t raw;
            if (xQueueReceive(g_frame_queue, &raw, pdMS_TO_TICKS(200)) != pdTRUE) {
                continue;
            }

            color_result_t result;
            color_ema_apply(&ema, raw.r, raw.g, raw.b, COLOR_EMA_ALPHA,
                             &result.r, &result.g, &result.b);

            hsv_t hsv = color_rgb_to_hsv(result.r, result.g, result.b);
            result.h = hsv.h;
            result.s = hsv.s;
            result.v = hsv.v;

            const char *name = color_get_name(hsv);
            strncpy(result.color_name, name, sizeof(result.color_name) - 1);
            result.color_name[sizeof(result.color_name) - 1] = '\0';

            xQueueOverwrite(g_result_queue, &result);
        }
    }
}
