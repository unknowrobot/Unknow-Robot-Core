// Host-only Arduino API for checking the library's GPIO calls.
#pragma once
#include <stdint.h>
#define ARDUINO_UNKNOW_ROBOT_SPACE_RP 1
#define PICO_RP2350 1
#include <pins_arduino.h>

enum PinMode { INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN };
enum PinStatus { LOW, HIGH };
extern "C" void initVariant();
void pinMode(uint8_t pin, PinMode mode);
void digitalWrite(uint8_t pin, PinStatus status);
PinStatus digitalRead(uint8_t pin);
void analogWrite(uint8_t pin, int value);
void analogWriteFreq(uint32_t freq);
void analogWriteResolution(int bits);
void delay(unsigned long duration);
inline int constrain(int x, int lo, int hi) { return x < lo ? lo : (x > hi ? hi : x); }
