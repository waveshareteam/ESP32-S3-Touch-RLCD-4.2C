# LVGL touch test

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Shows up to two CST836U contacts on the 400 x 300 LVGL 9 screen, with black and red crosshairs and live coordinates.

## Hardware Required

ESP32-S3-Touch-RLCD-4.2C development board and a USB data cable.

## How to Run

Install Arduino-ESP32 **3.3.12** and set the sketchbook location in **File > Preferences** to the repository's `examples/arduino` directory, or copy the bundled libraries into your sketchbook's `libraries` directory. Open `01_lvgl.ino`, apply these settings and upload.

| Tools menu | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
| USB Mode | Hardware CDC and JTAG |
| USB CDC On Boot | Enabled |
| Port | The board's USB serial port |

## Expected Result

Slide one finger along the edges, then drag two fingers independently. Lift one finger and check that its crosshair disappears while the other follows your touch.

## Troubleshooting

The reflective display requires ambient light and has no backlight.

If the serial monitor reports `Cannot allocate 240000-byte RGB565 framebuffer in PSRAM`, select **Tools > PSRAM > OPI PSRAM**, then rebuild and upload.
