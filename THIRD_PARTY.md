# Third-party components · Unknow Robot Core 1.0.1

Space-RP is an independent board package for the Raspberry Pi RP2350A. It includes third-party software under its respective licenses. No endorsement by the upstream projects is implied. Paths below are relative to the top of the board ZIP.

## Arduino-Pico 6.5.0

[Earle F. Philhower, III and contributors](https://github.com/earlephilhower/arduino-pico/releases/tag/6.5.0) · [Original release archive](https://github.com/earlephilhower/arduino-pico/releases/download/6.5.0/rp2040-6.5.0.zip) · [Space-RP packaging source](https://github.com/unknowrobot/Unknow-Robot-Core/tree/v1.0.1)

The Arduino-Pico core and our modifications to its LGPL-covered files are distributed under the GNU Lesser General Public License version 2.1 or later, without warranty. The full license is included in LICENSE. Original copyright notices and the upstream README.md are retained in the board archive. Other files retain their respective terms.

Unknow Robot made the following changes on 2026-12-22.

- Adapted boards.txt and platform.txt for Space-RP, including board menus, local tool selection and a dedicated UF2 discovery ID. Supplied a Space-RP pin variant and the SpaceRP library.
- Removed the unused BTstack include and forwarding wrapper from cores/rp2040/lwip_wrap.cpp. Omitted BlueKitchen BTstack, the Bluetooth-enabled lwIP archive, Bluetooth-specific libraries, unrelated firmware, other board definitions, examples and selected test data. Space-RP does not provide the Pico W Bluetooth stack.
- Bundled the core source and build inputs. See cores/rp2040, ota/ota.c, ota/make-ota.sh, pico-sdk, tools/libpico, tools/libbearssl and the packaging script in tools/space_rp. Use the tagged repository for the original directory layout and build instructions.

See ArduinoCore-API/LICENSE, FreeRTOS-Kernel/LICENSE.md, pico-sdk/LICENSE.TXT and the individual library notices. For CYW43 components, retain pico-sdk/lib/cyw43-driver/LICENSE and LICENSE.RP. This package targets Raspberry Pi silicon only. Each component's own license applies.

## Build tools downloaded by Boards Manager

The [Arduino-Pico catalog](https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json) supplies version, host, URL, size and SHA-256 data. Boards Manager fetches the original archives directly from [pico-quick-toolchain](https://github.com/earlephilhower/pico-quick-toolchain/releases). We list the Arm compiler, LittleFS utility, OpenOCD, picotool, pioasm and Python under our package ID for independent installation. The board ZIP does not contain those tool archives. See the original project and each distribution for its source and license terms.

## Arduino libraries

The following upstream archives are copied without their example sketches. Download the matching versions for source builds and place their ZIP files together in the folder passed to `--library-cache`.

| Library and upstream archive | Credits | Notices inside libraries/ |
|---|---|---|
| [Ethernet 2.0.2](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/Ethernet-2.0.2.zip) | Arduino LLC, Paul Stoffregen and contributors | Ethernet/AUTHORS, Ethernet/README.adoc, Ethernet/src/Ethernet.cpp |
| [Firmata 2.5.9](https://downloads.arduino.cc/libraries/github.com/firmata/Firmata-2.5.9.zip) | Firmata Developers, Hans-Christoph Steiner and Jeff Hoefs | Firmata/LICENSE.txt, Firmata/Firmata.cpp |
| [LiquidCrystal 1.0.7](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/LiquidCrystal-1.0.7.zip) | Arduino, Adafruit and Hans-Christoph Steiner | LiquidCrystal/README.adoc |
| [Stepper 1.1.3](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/Stepper-1.1.3.zip) | Arduino LLC, Sebastian Gassner, Noah Shibley and contributors | Stepper/README.adoc, Stepper/src/Stepper.cpp |
| [TFT 1.0.6](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/TFT-1.0.6.zip) | Arduino LLC, Enrico Gueli and Adafruit Industries | TFT/README.adoc, TFT/extras/Adafruit-license.txt, TFT/src/TFT.cpp, TFT/src/utility/Adafruit_ST7735.cpp |
