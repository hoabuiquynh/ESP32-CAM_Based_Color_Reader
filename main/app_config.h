#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

/**********************
 * OLED
 **********************/
#define OLED_SDA GPIO_NUM_14
#define OLED_SCL GPIO_NUM_15

/**********************
 * BUTTON
 **********************/
#define BUTTON_GPIO GPIO_NUM_13

/**********************
 * WS2812
 **********************/
#define WS2812_GPIO GPIO_NUM_2

/**********************
 * CAMERA
 **********************/
#define CAMERA_WIDTH   320
#define CAMERA_HEIGHT  240

#endif