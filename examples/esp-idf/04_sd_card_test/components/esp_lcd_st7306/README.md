# ST7306 Reflective LCD Driver

[English](README.md) | [简体中文](README_ZH.md)

## Overview

ESP-IDF panel driver for the 400×300 landscape black/white/red ST7306 panel. The default initialization uses HPM with inversion disabled. The product BSP converts RGB565 frames to the native format.

## Hardware

SPI mode 0 at 40 MHz, with CS, DC and reset signals. The Factory BSP owns the product pin assignments and touch configuration.

## Usage

Create the panel with `esp_lcd_new_panel_st7306()` and `bits_per_pixel=2`, then reset, initialize, enable the display and disable inversion. Send a full 30,000-byte native frame using `esp_lcd_panel_draw_bitmap(panel, 0, 0, 400, 300, frame)`.

## Expected Result

The BSP selects the nearest black, white or red for each RGB565 pixel. Logical white, red and black codes are 1, 2 and 3, with uniform native bytes `0x33`, `0xCC` and `0xFF`. Each byte packs a 2×2 pixel group in the panel's subpixel order.

To check the panel directly on the 4.2C, open [test_apps](test_apps/) in ESP-IDF v6.0.2 and run `idf.py set-target esp32s3` followed by `idf.py build flash monitor`. The display cycles through black, white and red.

## Notes

Only full-frame draws are supported. Keep the native buffer valid until the panel IO color-transfer callback completes.

Initialization reference: [OSPTEK ST7306 demo](https://github.com/osptek/display-rlcd-4.2inch-300x400/tree/main/examples/esp32s3-st7306-spi-demo), `Initial_ST7306()`, source blob `fee3aaa5ddf063f58dcd3f5ffe8ce42d6bded6e5`.

The Factory BSP mirrors the packed output vertically while retaining the native horizontal direction and the existing board touch coordinates.
