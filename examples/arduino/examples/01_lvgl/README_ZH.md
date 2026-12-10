# LVGL 触摸测试

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 400×300 的 LVGL 9 界面上显示最多两个 CST836U 触点，用黑、红十字靶标及实时坐标区分。

## 硬件需求

ESP32-S3-Touch-RLCD-4.2C 开发板和 USB 数据线。

## 怎么运行

安装 Arduino-ESP32 **3.3.12**，在「文件 → 首选项」中把项目文件夹位置设为仓库的 `examples/arduino` 目录，或将仓库提供的库复制到当前项目文件夹的 `libraries` 目录。打开 `01_lvgl.ino`，按以下设置上传。

| 工具菜单 | 取值 |
| --- | --- |
| 开发板 | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
| USB Mode | Hardware CDC and JTAG |
| USB CDC On Boot | Enabled |
| 端口 | 开发板的 USB 串口 |

## 预期现象

先用一根手指沿屏幕边缘滑动，再用两根手指分别拖动。抬起一指时，对应靶标消失，另一指的靶标继续跟随。

## 常见问题

反射式屏幕没有背光，需要在环境光下观察。

若串口提示 `Cannot allocate 240000-byte RGB565 framebuffer in PSRAM`，在「工具 → PSRAM」选择 **OPI PSRAM**，然后重新编译并上传。
