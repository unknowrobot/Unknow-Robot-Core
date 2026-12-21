#include "SPACE_RP.h"

namespace {
void outputLow(uint8_t pin) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
}

struct MotorChannel {
    uint8_t in1, in2, pwm;
    int direction = 0;

    void drive(int percent) {
        percent = constrain(percent, -MOTOR_DUTY_RESOLUTION, MOTOR_DUTY_RESOLUTION);
        const int next = (percent > 0) - (percent < 0);
        if (direction != next) {
            // Switch away from PWM before changing the direction inputs.
            digitalWrite(pwm, LOW);
        }
        digitalWrite(in1, next <= 0 ? HIGH : LOW);
        digitalWrite(in2, next >= 0 ? HIGH : LOW);
        const int magnitude = percent < 0 ? -percent : percent;
        const int level = next == 0 ? MOTOR_PWM_MAX
                                    : magnitude * MOTOR_PWM_MAX / MOTOR_DUTY_RESOLUTION;
        analogWrite(pwm, level);
        direction = next;
    }
};

MotorChannel left{AIN1, AIN2, PWMA};
MotorChannel right{BIN1, BIN2, PWMB};
}  // namespace

void SpaceRP::begin() {
    static bool initialized = false;
    if (initialized) return;

    // Keep both motors off while setting their direction pins.
    outputLow(PWMA);
    outputLow(PWMB);
    outputLow(AIN1);
    outputLow(AIN2);
    outputLow(BIN1);
    outputLow(BIN2);
    analogWriteResolution(MOTOR_PWM_BITS);
    analogWriteFreq(20000);
    outputLow(LED1);
    outputLow(LED2);
    pinMode(OK_PIN, INPUT_PULLUP);
    pinMode(MODE_PIN, INPUT_PULLUP);
    initialized = true;
}

// Arduino-Pico calls this after clock setup and before USB, Serial and setup().
// This strong definition is linked only into sketches using the library.
extern "C" void initVariant() {
    SpaceRP::begin();
}

void WaitButton(int pin) {
    for (;;) {
        while (digitalRead(pin) != PRESS) delay(1);
        delay(20);
        if (digitalRead(pin) == PRESS) return;
    }
}

void Blink(int count, int intervalMs) {
    if (count <= 0 || intervalMs < 0) return;
    for (int i = 0; i < count; ++i) {
        LED_ON();
        delay(intervalMs);
        LED_OFF();
        delay(intervalMs);
    }
}

void Motor1(int percent) { left.drive(percent); }
void Motor2(int percent) { right.drive(percent); }

void Motor(int leftPercent, int rightPercent) {
    Motor1(leftPercent);
    Motor2(rightPercent);
}

void Move(int leftPercent, int rightPercent, int durationMs) {
    if (durationMs < 0) {
        MotorStop();
        return;
    }
    Motor(leftPercent, rightPercent);
    if (durationMs > 0) delay(durationMs);
}

void MotorStop() {
    Motor(0, 0);
    delay(5);
}
