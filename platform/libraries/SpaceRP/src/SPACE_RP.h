#pragma once
#include "SpaceRP.h"

// Arduino GPIO numbers from the Space-RP board variant.
constexpr uint8_t OK_PIN = SPACE_RP_BUTTON_OK;
constexpr uint8_t MODE_PIN = SPACE_RP_BUTTON_MODE;
constexpr auto PRESS = LOW;
constexpr uint8_t LED1 = SPACE_RP_LED_LEFT;
constexpr uint8_t LED2 = SPACE_RP_LED_RIGHT;
constexpr uint8_t AIN1 = SPACE_RP_AIN1, AIN2 = SPACE_RP_AIN2, PWMA = SPACE_RP_PWMA;
constexpr uint8_t BIN1 = SPACE_RP_BIN1, BIN2 = SPACE_RP_BIN2, PWMB = SPACE_RP_PWMB;
constexpr int MOTOR_DUTY_RESOLUTION = 100;
constexpr int MOTOR_PWM_BITS = 8;
constexpr int MOTOR_PWM_MAX = (1 << MOTOR_PWM_BITS) - 1;

// Optional compatibility with older sketches. No call is needed in setup().
inline void RobotSetup() { SpaceRP::begin(); }

// Read the current level immediately or explicitly wait for a debounced press.
inline bool OKPressed()   { return SpaceRP::okPressed(); }
inline bool ModePressed() { return SpaceRP::modePressed(); }
void WaitButton(int pin);
inline void OK()   { WaitButton(OK_PIN); }
inline void MODE() { WaitButton(MODE_PIN); }

inline void LED1_ON()  { digitalWrite(LED1, HIGH); }
inline void LED1_OFF() { digitalWrite(LED1, LOW); }
inline void LED2_ON()  { digitalWrite(LED2, HIGH); }
inline void LED2_OFF() { digitalWrite(LED2, LOW); }
inline void LED_ON()   { SpaceRP::leds(true, true); }
inline void LED_OFF()  { SpaceRP::leds(false, false); }
void Blink(int count, int intervalMs);

// All motor inputs are clamped to -100..100 percent. Zero brakes.
void Motor1(int percent);   // Left motor
void Motor2(int percent);   // Right motor
void Motor(int leftPercent, int rightPercent);
void MotorStop();

// Move holds the last speed after the delay until changed.
void Move(int leftPercent, int rightPercent, int durationMs);
