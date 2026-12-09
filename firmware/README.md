# Firmware

[English](README.md) | [简体中文](README_ZH.md)

For ESP32-S3-Touch-RLCD-4.2C (ESP32-S3, 16 MB Flash). Each BIN is a complete factory image you can flash at `0x0`. The date in the filename identifies the version.

| File | Purpose |
| --- | --- |
| [ESP32-S3-Touch-RLCD-4.2C_FactoryOnly_20261202.bin](ESP32-S3-Touch-RLCD-4.2C_FactoryOnly_20261202.bin) | Complete factory firmware |

Download the BIN and open a terminal in its directory. Connect the board using a USB data cable, then run:

```sh
python -m pip install esptool
python -m esptool --chip esp32s3 erase-flash
python -m esptool --chip esp32s3 write-flash --flash-mode dio --flash-freq 80m --flash-size 16MB 0x0 ESP32-S3-Touch-RLCD-4.2C_FactoryOnly_20261202.bin
```

After flashing, power the board on again and follow the [factory firmware user guide](../examples/factory/README.md) to try the apps.

Erasing the flash clears saved Wi-Fi, volume, and activation information. Set these up again afterward. Files on the SD card are unaffected. The image includes the speech model and leaves NVS and user storage blank.

The corresponding ESP-IDF v6.0.2 source is in [examples/factory](../examples/factory/).
