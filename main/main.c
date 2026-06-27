#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_heap_caps.h"

#include "app_tasks.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "========== SYSTEM START ==========");

    ESP_LOGI(TAG,
             "Free Internal RAM : %u Bytes",
             heap_caps_get_free_size(MALLOC_CAP_INTERNAL));

    ESP_LOGI(TAG,
             "Free PSRAM        : %u Bytes",
             heap_caps_get_free_size(MALLOC_CAP_SPIRAM));

    app_tasks_start();

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}