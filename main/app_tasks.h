#ifndef APP_TASKS_H
#define APP_TASKS_H

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "color_detect.h"

extern QueueHandle_t camera_queue;
extern QueueHandle_t color_queue;

void app_tasks_start(void);

#endif