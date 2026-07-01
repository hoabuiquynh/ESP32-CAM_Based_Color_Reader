/**
 * @file oled.c
 * @brief Cai dat driver SSD1306. Dung "driver/i2c_master.h" - API I2C moi cua
 *        ESP-IDF (>=5.2); cac ten truong (i2c_port, sda_io_num, scl_io_num,
 *        clk_source, glitch_ignore_cnt, flags.enable_internal_pullup,
 *        dev_addr_length, device_address, scl_speed_hz) da doi chieu lai
 *        voi tai lieu chinh thuc cua Espressif.
 *
 * Khac voi ban truoc: chuoi lenh khoi dong SSD1306 gio duoc gui RO RANG tung
 * lenh mot (oled_write_cmd1 / oled_write_cmd2) thay vi nhung trong 1 mang byte
 * dai roi "doan" lenh nao co tham so - cach cu de gay nham nay du da kiem tra
 * dung nhung de gay loi nguoc nguoi doc va de vo tinh sai khi sua sau nay.
 */
#include "oled.h"
#include "app_config.h"

#include <string.h>
#include <stdbool.h>
#include "driver/i2c_master.h"
#include "esp_log.h"

static const char *TAG = "oled";

#define OLED_PAGES   (OLED_HEIGHT / 8)
static uint8_t s_framebuf[OLED_WIDTH * OLED_PAGES];

static i2c_master_bus_handle_t s_bus = NULL;
static i2c_master_dev_handle_t s_dev = NULL;

#define I2C_CMD_TIMEOUT_MS 100

/* ===================== Font 5x7 toi gian - tu thiet ke =====================
 * Dinh dang: 5 byte/ky tu, moi byte la 1 COT, bit0 = dong tren cung. */
typedef struct {
    char ch;
    uint8_t cols[5];
} font_glyph_t;

static const font_glyph_t FONT_5X7[] = {
    { ' ', {0x00, 0x00, 0x00, 0x00, 0x00} },
    { '%', {0x63, 0x13, 0x28, 0x66, 0x41} },
    { ',', {0x00, 0x40, 0x30, 0x10, 0x00} },
    { '.', {0x00, 0x60, 0x60, 0x00, 0x00} },
    { '0', {0x3E, 0x51, 0x49, 0x45, 0x3E} },
    { '1', {0x00, 0x42, 0x7F, 0x40, 0x00} },
    { '2', {0x42, 0x61, 0x51, 0x49, 0x46} },
    { '3', {0x22, 0x41, 0x49, 0x49, 0x36} },
    { '4', {0x18, 0x14, 0x12, 0x7F, 0x10} },
    { '5', {0x27, 0x45, 0x45, 0x45, 0x39} },
    { '6', {0x3C, 0x4A, 0x49, 0x49, 0x30} },
    { '7', {0x01, 0x71, 0x09, 0x05, 0x03} },
    { '8', {0x36, 0x49, 0x49, 0x49, 0x36} },
    { '9', {0x06, 0x09, 0x49, 0x69, 0x1E} },
    { ':', {0x00, 0x00, 0x36, 0x00, 0x00} },
    { 'A', {0x7C, 0x12, 0x11, 0x12, 0x7C} },
    { 'B', {0x7F, 0x49, 0x49, 0x49, 0x36} },
    { 'C', {0x3E, 0x41, 0x41, 0x41, 0x41} },
    { 'G', {0x3E, 0x41, 0x49, 0x49, 0x79} },
    { 'H', {0x7F, 0x08, 0x08, 0x08, 0x7F} },
    { 'K', {0x7F, 0x08, 0x14, 0x22, 0x41} },
    { 'O', {0x3E, 0x41, 0x41, 0x41, 0x3E} },
    { 'P', {0x7F, 0x09, 0x09, 0x09, 0x06} },
    { 'R', {0x7F, 0x09, 0x19, 0x29, 0x46} },
    { 'S', {0x46, 0x49, 0x49, 0x49, 0x31} },
    { 'U', {0x3F, 0x40, 0x40, 0x40, 0x3F} },
    { 'V', {0x0F, 0x30, 0x40, 0x30, 0x0F} },
    { 'W', {0x7F, 0x20, 0x18, 0x20, 0x7F} },
    { 'Y', {0x03, 0x04, 0x78, 0x04, 0x03} },
    { 'a', {0x20, 0x54, 0x54, 0x54, 0x78} },
    { 'c', {0x38, 0x44, 0x44, 0x44, 0x00} },
    { 'd', {0x38, 0x44, 0x44, 0x44, 0x7F} },
    { 'e', {0x38, 0x54, 0x54, 0x54, 0x18} },
    { 'g', {0x18, 0x24, 0x24, 0x24, 0x7C} },
    { 'h', {0x7F, 0x08, 0x04, 0x04, 0x78} },
    { 'i', {0x00, 0x44, 0x7D, 0x40, 0x00} },
    { 'k', {0x7F, 0x10, 0x28, 0x44, 0x00} },
    { 'l', {0x00, 0x41, 0x7F, 0x40, 0x00} },
    { 'm', {0x7C, 0x04, 0x38, 0x04, 0x78} },
    { 'n', {0x7C, 0x08, 0x04, 0x04, 0x78} },
    { 'o', {0x38, 0x44, 0x44, 0x44, 0x38} },
    { 'p', {0x7C, 0x14, 0x14, 0x14, 0x08} },
    { 'r', {0x7C, 0x08, 0x04, 0x04, 0x00} },
    { 't', {0x04, 0x3F, 0x44, 0x44, 0x00} },
    { 'u', {0x3C, 0x40, 0x40, 0x40, 0x7C} },
    { 'w', {0x3C, 0x40, 0x30, 0x40, 0x3C} },
    { 'y', {0x1C, 0x20, 0x20, 0x20, 0x7C} },
};
#define FONT_5X7_COUNT (sizeof(FONT_5X7) / sizeof(FONT_5X7[0]))

static const font_glyph_t *font_find(char ch)
{
    for (size_t i = 0; i < FONT_5X7_COUNT; i++) {
        if (FONT_5X7[i].ch == ch) {
            return &FONT_5X7[i];
        }
    }
    return NULL;
}

/* ===================== Ham I2C muc thap ===================== */

static esp_err_t oled_write_cmds(const uint8_t *cmds, size_t len)
{
    uint8_t buf[1 + 16];
    if (len + 1 > sizeof(buf)) {
        return ESP_ERR_INVALID_SIZE;
    }
    buf[0] = 0x00; /* control byte: che do lenh */
    memcpy(&buf[1], cmds, len);
    return i2c_master_transmit(s_dev, buf, len + 1, I2C_CMD_TIMEOUT_MS);
}

static esp_err_t oled_write_cmd1(uint8_t c0)
{
    return oled_write_cmds(&c0, 1);
}

static esp_err_t oled_write_cmd2(uint8_t c0, uint8_t c1)
{
    uint8_t cmds[2] = {c0, c1};
    return oled_write_cmds(cmds, 2);
}

static esp_err_t oled_write_data_page(const uint8_t *data, size_t len)
{
    uint8_t buf[1 + 128];
    buf[0] = 0x40; /* control byte: che do du lieu */
    memcpy(&buf[1], data, len);
    return i2c_master_transmit(s_dev, buf, len + 1, I2C_CMD_TIMEOUT_MS);
}

/* ===================== API ===================== */

esp_err_t oled_init(void)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = -1,
        .sda_io_num = OLED_I2C_SDA_GPIO,
        .scl_io_num = OLED_I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    esp_err_t err = i2c_new_master_bus(&bus_config, &s_bus);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Khong tao duoc I2C bus (err=0x%x)", err);
        return err;
    }

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = OLED_I2C_ADDR,
        .scl_speed_hz = OLED_I2C_FREQ_HZ,
    };
    err = i2c_master_bus_add_device(s_bus, &dev_config, &s_dev);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Khong them duoc thiet bi OLED vao I2C bus (err=0x%x)", err);
        return err;
    }

    /* Chuoi lenh khoi dong chuan SSD1306 128x64 - gui RO RANG tung lenh, khong doan do dai */
    #define OLED_CHK(expr) do { err = (expr); if (err != ESP_OK) { \
        ESP_LOGE(TAG, "Loi gui lenh khoi dong OLED (err=0x%x)", err); return err; } } while (0)

    OLED_CHK(oled_write_cmd1(0xAE));          /* display off */
    OLED_CHK(oled_write_cmd2(0xD5, 0x80));    /* clock divide ratio / oscillator freq */
    OLED_CHK(oled_write_cmd2(0xA8, 0x3F));    /* multiplex ratio = 63 (man 64 dong) */
    OLED_CHK(oled_write_cmd2(0xD3, 0x00));    /* display offset = 0 */
    OLED_CHK(oled_write_cmd1(0x40));          /* display start line = 0 */
    OLED_CHK(oled_write_cmd2(0x8D, 0x14));    /* bat charge pump */
    OLED_CHK(oled_write_cmd2(0x20, 0x02));    /* memory addressing mode = Page Addressing */
    OLED_CHK(oled_write_cmd1(0xA1));          /* segment remap */
    OLED_CHK(oled_write_cmd1(0xC8));          /* COM scan direction nguoc */
    OLED_CHK(oled_write_cmd2(0xDA, 0x12));    /* COM pins hardware config */
    OLED_CHK(oled_write_cmd2(0x81, 0xCF));    /* contrast */
    OLED_CHK(oled_write_cmd2(0xD9, 0xF1));    /* pre-charge period */
    OLED_CHK(oled_write_cmd2(0xDB, 0x40));    /* VCOMH deselect level */
    OLED_CHK(oled_write_cmd1(0xA4));          /* entire display ON = resume noi dung RAM */
    OLED_CHK(oled_write_cmd1(0xA6));          /* normal display (khong dao mau) */
    OLED_CHK(oled_write_cmd1(0xAF));          /* display on */

    #undef OLED_CHK

    oled_clear();
    err = oled_flush();
    if (err == ESP_OK) {
        ESP_LOGI(TAG, "Khoi tao OLED thanh cong");
    }
    return err;
}

void oled_clear(void)
{
    memset(s_framebuf, 0x00, sizeof(s_framebuf));
}

esp_err_t oled_flush(void)
{
    for (int page = 0; page < OLED_PAGES; page++) {
        uint8_t set_page_cmds[3] = {
            (uint8_t)(0xB0 + page),
            0x00,
            0x10,
        };
        esp_err_t err = oled_write_cmds(set_page_cmds, sizeof(set_page_cmds));
        if (err != ESP_OK) {
            return err;
        }
        err = oled_write_data_page(&s_framebuf[page * OLED_WIDTH], OLED_WIDTH);
        if (err != ESP_OK) {
            return err;
        }
    }
    return ESP_OK;
}

esp_err_t oled_set_power(bool on)
{
    return oled_write_cmd1(on ? 0xAF : 0xAE);
}

static inline void oled_set_pixel(int x, int y)
{
    if (x < 0 || x >= OLED_WIDTH || y < 0 || y >= OLED_HEIGHT) {
        return;
    }
    int page = y / 8;
    int bit  = y % 8;
    s_framebuf[page * OLED_WIDTH + x] |= (uint8_t)(1u << bit);
}

static void oled_draw_char(int x, int y, int scale, char ch)
{
    const font_glyph_t *g = font_find(ch);
    if (g == NULL) {
        return;
    }
    for (int col = 0; col < 5; col++) {
        uint8_t bits = g->cols[col];
        for (int row = 0; row < 7; row++) {
            if (bits & (1u << row)) {
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        oled_set_pixel(x + col * scale + dx, y + row * scale + dy);
                    }
                }
            }
        }
    }
}

void oled_draw_text(int x, int y, int scale, const char *text)
{
    if (scale < 1) {
        scale = 1;
    }
    int cursor_x = x;
    const int advance = (5 + 1) * scale;
    for (const char *p = text; *p != '\0'; p++) {
        oled_draw_char(cursor_x, y, scale, *p);
        cursor_x += advance;
    }
}

void oled_draw_hline(int x, int y, int w)
{
    for (int i = 0; i < w; i++) {
        oled_set_pixel(x + i, y);
    }
}
