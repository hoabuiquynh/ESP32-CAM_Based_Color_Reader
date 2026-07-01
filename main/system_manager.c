/**
 * @file system_manager.c
 * @brief Noi THUC SU tao Queue/EventGroup dung chung (xem app_tasks.h), khoi tao
 * toan bo phan cung, spawn 3 task ghim Core0/Core1, va chay vong lap:
 * * [NGU: tat OLED/LED] -> esp_light_sleep_start() -> [THUC: 1 phien doc mau] -> lap lai
 */


#include "system_manager.h"
#include "app_tasks.h"
#include "app_config.h"
#include "camera.h"
#include "led.h"
#include "oled.h"
#include "button.h"


#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_sleep.h"
#include "esp_log.h"


static const char *TAG = "system_manager";


/* Dinh nghia thuc su cac handle khai bao "extern" trong app_tasks.h */
QueueHandle_t g_frame_queue = NULL;
QueueHandle_t g_result_queue = NULL;
EventGroupHandle_t g_system_event_group = NULL;


esp_err_t system_manager_init(void)
{
    /* ----- 1. Khoi tao tung khoi phan cung ----- */
    ESP_ERROR_CHECK(led_init());
    
    ESP_ERROR_CHECK(oled_init());
    oled_clear();
    oled_draw_text(0, 0, 1, "Khoi dong...");
    oled_flush();


    ESP_ERROR_CHECK(camera_init());
    oled_clear();
    oled_draw_text(0, 0, 1, "Cam Adapting...");
    oled_flush();
    vTaskDelay(pdMS_TO_TICKS(2500)); /* cho AWB/AEC on dinh lan dau - giong code Arduino goc */


    ESP_ERROR_CHECK(button_init());


    /* ----- 2. Tao Queue (kieu "mailbox" 1-cho) + EventGroup ----- */
    g_frame_queue = xQueueCreate(1, sizeof(raw_rgb_t));
    g_result_queue = xQueueCreate(1, sizeof(color_result_t));
    g_system_event_group = xEventGroupCreate();


    if (!g_frame_queue || !g_result_queue || !g_system_event_group) {
        return ESP_ERR_NO_MEM;
    }


    /* ----- 3. Spawn 3 task, ghim cung Core ----- */
    BaseType_t ok;
    ok = xTaskCreatePinnedToCore(camera_task, "camera_task", 4096, NULL, 5, NULL, 0);
    if (ok != pdPASS) return ESP_FAIL;


    ok = xTaskCreatePinnedToCore(display_task, "display_task", 4096, NULL, 5, NULL, 0);
    if (ok != pdPASS) return ESP_FAIL;


    ok = xTaskCreatePinnedToCore(process_task, "process_task", 4096, NULL, 5, NULL, 1);
    if (ok != pdPASS) return ESP_FAIL;


    oled_clear();
    oled_draw_text(0, 0, 1, "San sang!");
    oled_draw_text(0, 10, 1, "Nhan nut de do mau");
    oled_flush();
    vTaskDelay(pdMS_TO_TICKS(1200));


    ESP_LOGI(TAG, "system_manager_init hoan tat");
    return ESP_OK;
}


void system_manager_run(void)
{
    const TickType_t session_active_ticks = pdMS_TO_TICKS(
        (SESSION_WARMUP_FRAMES + SESSION_STABLE_FRAMES) * FRAME_PERIOD_MS + SESSION_HOLD_MS);


    for (;;) {
        /* ----- (a) VAO CHE DO NGU ----- */
        oled_set_power(false);
        led_off();
        
        /* Đã xóa lệnh camera_power_down(); để camera không bị mất cấu hình I2C */


        ESP_LOGI(TAG, "Vao Light Sleep - cho nhan nut...");
        esp_light_sleep_start();


        /* >>>>>> CHIP DANG NGU TAI DAY <<<<<< - code tiep tuc khi co nguon thuc day */


        /* ----- (b) XAC NHAN NUT + CHONG DON (cung tu bat lai ngat cho lan ngu sau) ----- */
        button_wait_press(pdMS_TO_TICKS(500));
        ESP_LOGI(TAG, "Da thuc day - bat dau 1 phien doc mau.");


        /* ----- (c) CAP NGUON LAI CAMERA + OLED ----- */
        
        /* Đã xóa lệnh camera_power_up(); vì camera đã luôn được cấp nguồn */
        
        vTaskDelay(pdMS_TO_TICKS(CAMERA_POWERUP_SETTLE_MS));
        oled_set_power(true);


        /* ----- (d) CHAY 1 PHIEN: 3 task (camera/process/display) lam viec song song ----- */
        xEventGroupSetBits(g_system_event_group, SYSTEM_ACTIVE_BIT);
        vTaskDelay(session_active_ticks);
        xEventGroupClearBits(g_system_event_group, SYSTEM_ACTIVE_BIT);


        /* Quay lai (a) -> tu dong ve lai che do ngu */
    }
}



