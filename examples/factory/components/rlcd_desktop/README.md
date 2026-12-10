# Desktop status bar

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Adds a black 40-pixel desktop status bar with white time, expression, Wi-Fi and battery indicators. The battery outline stays white. Its percentage and fill turn red at 20% or below. Unavailable readings show white `--%` and an empty outline.

The launcher has two pages with native 64×64 black, white and red I2 icons. The first page contains eight apps in a 4×2 grid. The second contains matching switch, display and microphone icons for Button Test, Display Test and Mic Test. A red page marker identifies the current page.

## Hardware Required

ESP32-S3-Touch-RLCD-4.2C with the peripherals used by this application.

## How to Run

Build and flash the [factory application](../../README.md). The status bar appears on the desktop; swipe left or right to change app pages.

## Expected Result

The desktop polls cached state and updates changed values; GPIO18 press counts switch the expression. The BSP samples GPIO4 every 100 ms, restores battery voltage with the x3 divider, and updates its cache from each 20-sample window with at least 16 valid readings, a trimmed mean and 1/8 exponential smoothing.

Battery percentage uses a clamped linear 3.0–4.12 V estimate, 12 mV hysteresis and at most one percentage point per 30 seconds; downward changes can follow the estimate immediately at filtered voltages of 3.3 V or below. The first result takes about two seconds; missing or stale results show `--%`. Per-window voltage, percentage and sample-count details use DEBUG logging and are hidden at the default INFO level; initialization and sampling warnings remain visible. Charging and load affect this estimate; battery presence and charging state are not detected.

## Troubleshooting

See the [Chinese usage guide](README_ZH.md) for the existing detailed component notes.
