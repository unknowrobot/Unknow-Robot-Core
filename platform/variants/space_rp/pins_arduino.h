#pragma once

// Space-RP GPIO numbers.
#define PICO_RP2350A 1

#define SPACE_RP_LED_LEFT     18u  // LED1, active high
#define SPACE_RP_LED_RIGHT    17u  // LED2, active high
#define PIN_LED               SPACE_RP_LED_LEFT
#define SPACE_RP_BUTTON_OK     7u  // OK, active low
#define SPACE_RP_BUTTON_MODE   6u  // MODE, active low

// Keep these names separate from the macros in legacy SPACE_RP.h sketches.
#define SPACE_RP_AIN1          8u
#define SPACE_RP_AIN2          9u
#define SPACE_RP_PWMA         10u
#define SPACE_RP_BIN1         11u
#define SPACE_RP_BIN2         12u
#define SPACE_RP_PWMB         13u

// Choose one function per pin on A0–A3 and D21–D24.
#define PIN_WIRE0_SDA         28u
#define PIN_WIRE0_SCL         29u
#define PIN_WIRE1_SDA         22u
#define PIN_WIRE1_SCL         23u
#define PIN_SERIAL1_TX        28u
#define PIN_SERIAL1_RX        29u
#define PIN_SERIAL2_TX        26u
#define PIN_SERIAL2_RX        27u
#define PIN_SPI1_MISO         24u
#define PIN_SPI1_SS           29u
#define PIN_SPI1_SCK          26u
#define PIN_SPI1_MOSI         27u

// Use SPI1 for external devices. The default SPI0 pins are unavailable.
#define PIN_SPI0_MISO          0u
#define PIN_SPI0_SS            1u
#define PIN_SPI0_SCK           2u
#define PIN_SPI0_MOSI          3u

#define SERIAL_HOWMANY 3u
#define SPI_HOWMANY    2u
#define WIRE_HOWMANY   2u

// Arduino-Pico supplies the standard D0..D29, A0..A3 and bus aliases.
#include <generic/common.h>
