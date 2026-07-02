/**
 * @file system_manager.h
 * @brief Dieu phoi toan he thong: khoi tao phan cung, tao Queue/EventGroup,
 *        spawn 3 task (camera_task/process_task/display_task) ghim Core0/Core1,
 *        va chay vong lap chinh Ngu (Light Sleep) <-> Doc mau (1 phien).
 */
#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Khoi tao toan bo: LED, OLED, camera, nut nhan, Queue, EventGroup, 3 task. Goi 1 lan trong app_main. */
esp_err_t system_manager_init(void);

/** Vong lap dieu khien chinh - KHONG BAO GIO TRA VE. Goi sau system_manager_init(). */
void system_manager_run(void);

#ifdef __cplusplus
}
#endif
