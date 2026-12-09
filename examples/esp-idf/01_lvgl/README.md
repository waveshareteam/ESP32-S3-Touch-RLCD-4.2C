# LVGL touch test

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Shows up to two CST836U contacts on the 400 x 300 LVGL 9 screen, with black and red crosshairs and live coordinates.

## Hardware Required

ESP32-S3-Touch-RLCD-4.2C development board and a USB data cable.

## How to Run

Use **ESP-IDF v6.0.2** (see the [product README](../../../README.md)), then run from this example directory:

```sh
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Slide one finger along the edges, then drag two fingers independently. Lift one finger and check that its crosshair disappears while the other follows your touch.

## Troubleshooting

The reflective display requires ambient light and has no backlight.
