/**
 * @file button.h
 * @brief Xu ly nut nhan bang Ngat phan cung GPIO (Hardware Interrupt) - day la phan
 *        "Xu ly ngat phan cung" theo yeu cau nang cap cua do an.
 *
 * Co che: ISR chi lam viec toi thieu (tat ngat + bao hieu semaphore tu ISR), moi
 * xu ly debounce/logic thuc su duoc lam ben ngoai ISR trong button_wait_press().
 * Cung 1 chan nay duoc dang ky lam nguon thuc day (wakeup source) cho Light Sleep.
 */
#pragma once

#include <stdbool.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Khoi tao chan nut nhan: input + pull-up noi, ngat muc thap (level-trigger),
 *        cai dat ISR service va dang ky lam nguon thuc day cho esp_light_sleep_start().
 *
 * Lap day: 1 chan cua nut noi vao GPIO (xem BUTTON_GPIO trong app_config.h),
 *          chan con lai noi xuong GND. Nhan nut = muc LOW.
 */
esp_err_t button_init(void);

/**
 * @brief Cho den khi nut duoc nhan (block tren semaphore, KHONG choan CPU trong luc cho).
 *        Tu dong debounce va doi nha nut + bat lai ngat truoc khi tra ve.
 * @param timeout  thoi gian cho toi da (dung portMAX_DELAY de cho vo han).
 * @return true neu phat hien nhan nut, false neu het timeout.
 */
bool button_wait_press(TickType_t timeout);

#ifdef __cplusplus
}
#endif
