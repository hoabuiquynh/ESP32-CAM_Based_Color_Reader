idf_component_register(
    SRCS
        "main.c"
        "app_tasks.c"
        "camera.c"
        "oled.c"
        "led.c"
        "button.c"
        "color_detect.c"

    INCLUDE_DIRS "."

    REQUIRES
        esp_driver_gpio
        esp_driver_i2c
        esp_driver_ledc
        esp_driver_rmt
        esp_lcd
        esp32-camera
)