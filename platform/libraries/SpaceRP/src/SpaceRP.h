#pragma once
#include <Arduino.h>

#ifndef ARDUINO_UNKNOW_ROBOT_SPACE_RP
#error "Select Tools > Board > Unknow Robot > Space-RP"
#endif

namespace SpaceRP {
// Kept for sketches written with SpaceRP 0.1.0. Startup calls it automatically.
void begin();

inline bool okPressed()   { return digitalRead(SPACE_RP_BUTTON_OK) == LOW; }
inline bool modePressed() { return digitalRead(SPACE_RP_BUTTON_MODE) == LOW; }

inline void leds(bool left, bool right) {
    digitalWrite(SPACE_RP_LED_LEFT, left ? HIGH : LOW);
    digitalWrite(SPACE_RP_LED_RIGHT, right ? HIGH : LOW);
}
}  // namespace SpaceRP
