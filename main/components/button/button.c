/**
 * @file button.c
 * @brief Cai dat xu ly nut nhan bang ngat phan cung GPIO.
 * * Ly do dung ngat MUC (GPIO_INTR_LOW_LEVEL) thay vi ngat SUON (edge):
 * esp_sleep_enable_gpio_wakeup() cua ESP32 (ban goc, khong phai S2/S3/C3) CHI ho tro
 * nguon thuc day kieu muc (LOW_LEVEL/HIGH_LEVEL), khong ho tro suon. Vi vay ta dung
 * chung 1 kieu ngat muc cho ca luc dang thuc (xu ly nhan nut binh thuong qua ISR)
 * va luc dang ngu (lam nguon thuc day Light Sleep) de code don gian, thong nhat.
 */


#include "button.h"
#include "app_config.h"
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "esp_log.h"
#include "freertos/semphr.h"


static const char *TAG = "button";


static SemaphoreHandle_t s_button_sem = NULL;


static void IRAM_ATTR button_isr_handler(void *arg)
{
    (void)arg;
    
    /* Tắt ngắt ngay lập tức để tránh bão ngắt do trigger theo mức */
    gpio_intr_disable(BUTTON_GPIO);


    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(s_button_sem, &woken);
    if (woken == pdTRUE) {
        portYIELD_FROM_ISR();
    }
}


esp_err_t button_init(void)
{
    s_button_sem = xSemaphoreCreateBinary();
    if (s_button_sem == NULL) {
        return ESP_ERR_NO_MEM;
    }


    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_LOW_LEVEL, /* nhan nut = keo xuong GND = muc LOW */
    };
    
    esp_err_t err = gpio_config(&io_conf);
    if (err != ESP_OK) {
        return err;
    }


    /* gpio_install_isr_service co the da duoc goi boi module khac trong he thong;
     * bo qua loi ESP_ERR_INVALID_STATE (= da cai roi) de tranh fail ca chuong trinh.
     */
    err = gpio_install_isr_service(0);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        return err;
    }


    err = gpio_isr_handler_add(BUTTON_GPIO, button_isr_handler, NULL);
    if (err != ESP_OK) {
        return err;
    }


    /* Dang ky chan nay la nguon thuc day cho Light Sleep (xem app_config.h, main.c) */
    err = gpio_wakeup_enable(BUTTON_GPIO, GPIO_INTR_LOW_LEVEL);
    if (err != ESP_OK) {
        return err;
    }


    err = esp_sleep_enable_gpio_wakeup();
    if (err != ESP_OK) {
        return err;
    }


    ESP_LOGI(TAG, "San sang: nhan nut GPIO%d de chup mau", BUTTON_GPIO);
    return ESP_OK;
}


bool button_wait_press(TickType_t timeout)
{
    if (xSemaphoreTake(s_button_sem, timeout) != pdTRUE) {
        return false;
    }


    /* Lệnh gpio_intr_disable(BUTTON_GPIO); ở đây đã được chuyển lên ISR */


    /* Debounce: doi mot khoang on dinh, roi doi nut duoc nha (tro ve muc HIGH) */
    vTaskDelay(pdMS_TO_TICKS(BUTTON_DEBOUNCE_MS));
    
    while (gpio_get_level(BUTTON_GPIO) == 0) {
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    
    vTaskDelay(pdMS_TO_TICKS(BUTTON_DEBOUNCE_MS));


    /* Xa rong semaphore (phong truong hop bi "bao" them lan nua trong luc cho nha nut) */
    xSemaphoreTake(s_button_sem, 0);
    
    gpio_intr_enable(BUTTON_GPIO);
    return true;
}



