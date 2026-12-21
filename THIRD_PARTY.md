# Third-party components · Unknow Robot 1.0.0

The Space-RP board archive is built from the inputs below. It retains the bundled license and attribution files from those components. Each reference to a path inside the archive is relative to `unknowrobot-rp2040-1.0.0/`. The top-level LICENSE and README.md in that archive come from Arduino-Pico. Refer to each component’s own terms.

## Arduino-Pico 6.5.0

[Earle F. Philhower, III and contributors](https://github.com/earlephilhower/arduino-pico/releases/tag/6.5.0) · [upstream archive](https://github.com/earlephilhower/arduino-pico/releases/download/6.5.0/rp2040-6.5.0.zip)

See LICENSE, README.md, cores/rp2040/main.cpp and platform.txt. The Space-RP package supplies board definitions and a variant, adapts the build recipes, and omits upstream examples, unrelated variants, selected test data and unused binaries. See package.py for the full list of packaging changes and input checksums.

Additional notices are included in ArduinoCore-API/LICENSE, pico-sdk/LICENSE.TXT and FreeRTOS-Kernel/LICENSE.md. The bundled SDK also contains components with separate terms, including pico-sdk/lib/btstack/LICENSE, pico-sdk/src/rp2_common/pico_btstack/LICENSE.RP, pico-sdk/lib/cyw43-driver/LICENSE and pico-sdk/lib/cyw43-driver/LICENSE.RP. Review the applicable terms for the intended board and distribution before publication.

## Arduino libraries

The following upstream archives are copied without their example sketches. Download the matching versions for source builds and place their ZIP files together in the folder passed to `--library-cache`.

| Library and upstream archive | Credits | Notices inside libraries/ |
|---|---|---|
| [Ethernet 2.0.2](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/Ethernet-2.0.2.zip) | Arduino LLC, Paul Stoffregen and contributors | Ethernet/AUTHORS, Ethernet/README.adoc, Ethernet/src/Ethernet.cpp |
| [Firmata 2.5.9](https://downloads.arduino.cc/libraries/github.com/firmata/Firmata-2.5.9.zip) | Firmata Developers, Hans-Christoph Steiner and Jeff Hoefs | Firmata/LICENSE.txt, Firmata/Firmata.cpp |
| [LiquidCrystal 1.0.7](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/LiquidCrystal-1.0.7.zip) | Arduino, Adafruit and Hans-Christoph Steiner | LiquidCrystal/README.adoc |
| [Stepper 1.1.3](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/Stepper-1.1.3.zip) | Arduino LLC, Sebastian Gassner, Noah Shibley and contributors | Stepper/README.adoc, Stepper/src/Stepper.cpp |
| [TFT 1.0.6](https://downloads.arduino.cc/libraries/github.com/arduino-libraries/TFT-1.0.6.zip) | Arduino LLC, Enrico Gueli and Adafruit Industries | TFT/README.adoc, TFT/extras/Adafruit-license.txt, TFT/src/TFT.cpp, TFT/src/utility/Adafruit_ST7735.cpp |
