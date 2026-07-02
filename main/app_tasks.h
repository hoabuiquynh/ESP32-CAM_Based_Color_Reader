/**
 * @file app_tasks.h
 * @brief Kieu du lieu chia se + handle Queue/EventGroup dung chung giua 3 task:
 *
 *   camera_task   (Core 0) --frame_queue--> process_task (Core 1)
 *   process_task  (Core 1) --result_queue-> display_task (Core 0)
 *
 * system_manager.c la noi THUC SU tao (define) cac handle nay va spawn 3 task.
 * camera_task.c / process_task.c / display_task.c chi "extern" de dung lai.
 */
#pragma once

#include <stdint.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Mau RGB tho lay truc tiep tu camera (chua loc). */
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} raw_rgb_t;

/** Ket qua da xu ly day du (sau EMA + HSV + phan loai). */
typedef struct {
    uint8_t r, g, b;
    float   h, s, v;
    char    color_name[12];
} color_result_t;

/** Bit bao hieu "dang trong 1 phien doc mau" - 3 task deu cho bit nay truoc khi chay. */
#define SYSTEM_ACTIVE_BIT (1 << 0)

/* Handle dung chung - duoc TAO va GAN GIA TRI trong system_manager.c */
extern QueueHandle_t      g_frame_queue;   /* camera_task -> process_task */
extern QueueHandle_t      g_result_queue;  /* process_task -> display_task */
extern EventGroupHandle_t g_system_event_group;

/* Ham task - dinh nghia trong camera_task.c / process_task.c / display_task.c,
 * duoc system_manager.c spawn bang xTaskCreatePinnedToCore(). */
void camera_task(void *arg);
void process_task(void *arg);
void display_task(void *arg);

#ifdef __cplusplus
}
#endif
