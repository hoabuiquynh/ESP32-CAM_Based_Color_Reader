#include "app_tasks.h"

#include "freertos/task.h"
#include "esp_log.h"

#include "camera.h"
#include "color_detect.h"

QueueHandle_t color_queue = NULL;

static const char *TAG = "COLOR_READER";

static void camera_task(void *pv)
{
    rgb_data_t rgb;

    while (1)
    {
        if (camera_capture(&rgb) == ESP_OK)
        {
            xQueueSend(color_queue,
                       &rgb,
                       portMAX_DELAY);
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void process_task(void *pv)
{
    rgb_data_t rgb;

    while (1)
    {
        if (xQueueReceive(color_queue,
                          &rgb,
                          portMAX_DELAY))
        {
            ESP_LOGI(TAG,
                     "RGB(%d,%d,%d)",
                     rgb.r,
                     rgb.g,
                     rgb.b);
        }
    }
}

void app_tasks_start(void)
{
        camera_init();

    color_queue =
        xQueueCreate(5,
                     sizeof(rgb_data_t));

    xTaskCreatePinnedToCore(
        camera_task,
        "CameraTask",
        4096,
        NULL,
        5,
        NULL,
        0);

    xTaskCreatePinnedToCore(
        process_task,
        "ProcessTask",
        4096,
        NULL,
        5,
        NULL,
        1);
}