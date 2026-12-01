/*
 * SPDX-FileCopyrightText: 2026 Waveshare
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <string.h>

#include "driver/gpio.h"
#include "esp_lcd_st7306.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "st7306_rgb565.h"

#define LCD_HOST SPI3_HOST
#define LCD_SCLK GPIO_NUM_11
#define LCD_MOSI GPIO_NUM_12
#define LCD_DC   GPIO_NUM_5
#define LCD_CS   GPIO_NUM_40
#define LCD_RST  GPIO_NUM_41

static bool on_color_done(esp_lcd_panel_io_handle_t io,
                          esp_lcd_panel_io_event_data_t *event_data, void *context)
{
    (void)io;
    (void)event_data;
    BaseType_t task_woken = pdFALSE;
    xSemaphoreGiveFromISR(context, &task_woken);
    return task_woken == pdTRUE;
}

void app_main(void)
{
    const spi_bus_config_t bus_config =
        ST7306_PANEL_BUS_SPI_CONFIG(LCD_SCLK, LCD_MOSI, ST7306_RGB565_FRAME_BYTES);
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &bus_config, SPI_DMA_CH_AUTO));

    SemaphoreHandle_t frame_sent = xSemaphoreCreateBinary();
    ESP_ERROR_CHECK(frame_sent ? ESP_OK : ESP_ERR_NO_MEM);
    const esp_lcd_panel_io_spi_config_t io_config =
        ST7306_PANEL_IO_SPI_CONFIG(LCD_CS, LCD_DC, on_color_done, frame_sent);
    esp_lcd_panel_io_handle_t io = NULL;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_config, &io));

    const esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = LCD_RST,
        .bits_per_pixel = 2,
    };
    esp_lcd_panel_handle_t panel = NULL;
    ESP_ERROR_CHECK(esp_lcd_new_panel_st7306(io, &panel_config, &panel));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel, true));
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel, false));

    uint8_t *frame = heap_caps_malloc(ST7306_RGB565_FRAME_BYTES, MALLOC_CAP_DMA);
    ESP_ERROR_CHECK(frame ? ESP_OK : ESP_ERR_NO_MEM);
    const struct {
        const char *name;
        uint8_t native_byte;
    } colors[] = {
        {"black", 0xff},
        {"white", 0x33},
        {"red", 0xcc},
    };
    while (true) {
        for (size_t i = 0; i < sizeof(colors) / sizeof(colors[0]); ++i) {
            memset(frame, colors[i].native_byte, ST7306_RGB565_FRAME_BYTES);
            ESP_LOGI("st7306_test", "Fill %s", colors[i].name);
            ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(panel, 0, 0, ST7306_RGB565_WIDTH,
                                                      ST7306_RGB565_HEIGHT, frame));
            ESP_ERROR_CHECK(xSemaphoreTake(frame_sent, pdMS_TO_TICKS(1000)) == pdTRUE
                                ? ESP_OK : ESP_ERR_TIMEOUT);
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}
