/**
 * @file main.c
 * @brief Diem vao chuong trinh - chi goi system_manager, khong chua logic nghiep vu.
 */
#include "system_manager.h"
#include "esp_log.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "=== He thong nhan dien mau cho nguoi mu mau (ESP-IDF) ===");

    ESP_ERROR_CHECK(system_manager_init());
    system_manager_run(); /* khong bao gio tra ve */
}
