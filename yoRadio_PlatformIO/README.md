# yoRadio Fusion mod v0.6.2 – PlatformIO project

Converted from [dxter2000/yoRadio_mod](https://github.com/dxter2000/yoRadio_mod)
(`yoRadio-Fusion-mod-v.0.6.2/yoRadio` + the `Setup samples` platformio.ini files merged into one).

## Layout

| Path | What |
|---|---|
| `platformio.ini` | one shared config + one env per display family |
| `myoptions.h` | **your hardware config** (pins, display, language). Default: ESP32-S3 + ILI9488 |
| `mytheme.h` | display colour theme |
| `src/` | firmware sources (unchanged from upstream) |
| `data/` | web UI + playlist/wifi files → SPIFFS image |
| `partitions/` | partition tables |
| `samples/<display>/myoptions.h` | example configs from upstream "Setup samples" |
| `extras/Audio_IDF_MOD/` | patched `liblwip.a` / `libesp_netif.a` for high-bitrate stations |
| `tools/audio_idf_mod.py` | optional script that installs the files above into the framework |

## Envs

| Env | Use for |
|---|---|
| `esp32s3-n16r8` (default) | ILI9488, ST7789 (all sizes), ST7735, ST7796 |
| `esp32s3-n16r8-ili9341` | ILI9341 |
| `esp32s3-n16r8-gc9a01` | GC9A01 round (SPI / I80) with CST8xx touch |
| `esp32s3-n16r8-guition` | Guition NV3041A, 16 MB flash |
| `esp32s3-guition-4mb` | Guition NV3041A, 4 MB flash |

All envs target an ESP32-S3 N16R8 using the **pioarduino** platform (Arduino core 3.3.6).

## Use

1. Open this folder in VS Code with the PlatformIO extension.
2. Edit `myoptions.h` (or copy one from `samples/`).
3. Pick the env, then **Upload Filesystem Image** once, then **Upload**.

CLI:

```
pio run -e esp32s3-n16r8 -t uploadfs
pio run -e esp32s3-n16r8 -t upload
pio device monitor
```

## High-bitrate audio fix (optional)

Upstream says to copy `liblwip.a` and `libesp_netif.a` by hand into
`~/.platformio/packages/framework-arduinoespressif32-libs/esp32s3/lib/`.
Set `custom_audio_idf_mod = yes` in `platformio.ini` and the build does it for you
(originals kept as `*.orig`). Note this changes the shared framework package, so it
affects every project that uses it.
