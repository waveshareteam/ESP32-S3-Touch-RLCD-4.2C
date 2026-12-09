# ESP LCD Touch CST836U 驱动

[English](README.md) | [简体中文](README_ZH.md)

本组件通过 `esp_lcd_touch` 使用 CST836U。I2C 地址为 `0x15`，最多同时报告两个触点。

## 接入工程

将 `esp_lcd_touch_cst836u` 放在工程的 `components` 目录，在调用方的
`REQUIRES` 或 `PRIV_REQUIRES` 中添加本组件。组件清单已声明
`espressif/esp_lcd_touch` 依赖。使用 ESP-IDF v6.0.2，并将
`CONFIG_ESP_LCD_TOUCH_MAX_POINTS` 设为至少 2。

## 使用示例

先在板级代码中初始化 I2C 主总线 `i2c_bus`。采用轮询且未连接复位和中断脚时，
将对应 GPIO 设置为 `GPIO_NUM_NC`。驱动的寄存器写入和读取分为两次 I2C 事务，
两者之间有 STOP。

```c
#include "esp_lcd_touch_cst836u.h"

esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_CST836U_CONFIG();
io_config.scl_speed_hz = 400000;
esp_lcd_panel_io_handle_t io = NULL;
ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus, &io_config, &io));

const esp_lcd_touch_config_t tp_cfg = {
    .x_max = 400,
    .y_max = 300,
    .rst_gpio_num = GPIO_NUM_NC,
    .int_gpio_num = GPIO_NUM_NC,
};
esp_lcd_touch_handle_t tp = NULL;
ESP_ERROR_CHECK(esp_lcd_touch_new_i2c_cst836u(io, &tp_cfg, &tp));
```

轮询控制器后，从缓存读取触点坐标和追踪 ID。

```c
ESP_ERROR_CHECK(esp_lcd_touch_read_data(tp));

esp_lcd_touch_point_data_t points[2];
uint8_t point_count = 0;
ESP_ERROR_CHECK(esp_lcd_touch_get_data(tp, points, &point_count, 2));
```

`points` 的前 `point_count` 项包含 `x`、`y` 和 `track_id`。
由 LVGL port 负责轮询时，在 LVGL 任务中直接调用 `esp_lcd_touch_get_data()`。
如需校正板级坐标，可设置 `process_coordinates` 回调。

释放时依次调用 `esp_lcd_touch_del()` 和 `esp_lcd_panel_io_del()`，最后删除 I2C 总线。
