# 固件

[English](README.md) | [简体中文](README_ZH.md)

适用于 ESP32-S3-Touch-RLCD-4.2C（ESP32-S3，16 MB Flash）。每个 BIN 均为完整的出厂固件，可从 `0x0` 烧录。文件名中的日期即版本。

| 文件 | 用途 |
| --- | --- |
| [ESP32-S3-Touch-RLCD-4.2C_FactoryOnly_20261202.bin](ESP32-S3-Touch-RLCD-4.2C_FactoryOnly_20261202.bin) | 综合出厂固件 |

下载 BIN 后，在文件所在目录打开终端。连接开发板，使用支持数据传输的 USB 线，执行：

```sh
python -m pip install esptool
python -m esptool --chip esp32s3 erase-flash
python -m esptool --chip esp32s3 write-flash --flash-mode dio --flash-freq 80m --flash-size 16MB 0x0 ESP32-S3-Touch-RLCD-4.2C_FactoryOnly_20261202.bin
```

烧录完成后重新上电，按照[出厂固件使用说明](../examples/factory/README_ZH.md)体验各应用。

擦除 Flash 会清除保存的 Wi-Fi、音量和激活信息，之后需要重新设置。SD 卡里的文件不受影响。镜像包含语音模型，NVS 和用户存储区域为空白。

对应的 ESP-IDF v6.0.2 源码在 [examples/factory](../examples/factory/) 目录。
