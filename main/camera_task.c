/**
 * @file camera_task.c
 * @brief TASK 1 (Core 0 - PRO_CPU): chuyen trach lay anh tu camera.
 *
 * Chi lam 1 viec: goi esp32-camera lay khung hinh, tinh trung binh ROI, gui
 * RGB tho cho process_task qua g_frame_queue. KHONG dung toi OLED/LED (viec
 * do la cua display_task.c) - tach rieng de moi task chi lam 1 nhiem vu.
 */
#include "app_tasks.h"
#include "app_config.h"
#include "camera.h"

#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "camera_task";

void camera_task(void *arg)
{
    (void)arg;
    ESP_LOGI(TAG, "camera_task bat dau tren core %d", xPortGetCoreID());

    for (;;) {
        /* Cho den khi co phien doc mau dang active (khong choan CPU trong luc cho) */
        xEventGroupWaitBits(g_system_event_group, SYSTEM_ACTIVE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

        while (xEventGroupGetBits(g_system_event_group) & SYSTEM_ACTIVE_BIT) {
            raw_rgb_t raw;
            if (camera_capture_roi_average(&raw.r, &raw.g, &raw.b) == ESP_OK) {
                /* Mailbox 1-cho: luon ghi de bang khung MOI NHAT */
                xQueueOverwrite(g_frame_queue, &raw);
            }
            vTaskDelay(pdMS_TO_TICKS(FRAME_PERIOD_MS));
        }

        ESP_LOGI(TAG, "camera_task: ket thuc phien");
    }
}
