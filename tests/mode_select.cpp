// Run the actual sketch and SpaceRP library against active-low buttons and a virtual clock.
#include <SPACE_RP.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>

unsigned long millis();
#include "../platform/libraries/SpaceRP/examples/3_SelectProgram/3_SelectProgram.ino"

static bool modeDown, okDown;
static unsigned long nowMs;
static PinStatus levels[30];
static int startupFlashes;
static int expectedLeft, expectedRight, pwmWrites;
static bool brakeDelay;
static unsigned long startedAt;
static uint8_t runningProgram;

void pinMode(uint8_t, PinMode) {}
void analogWriteFreq(uint32_t) {}
void analogWriteResolution(int) {}

void digitalWrite(uint8_t pin, PinStatus value) {
    assert(pin == LED1 || pin == LED2 || runningProgram || value == LOW);
    levels[pin] = value;
}

static void checkSelection(uint8_t expected) {
    assert(selectedProgram == expected);
    assert(bool(levels[LED1]) == (expected == 1 || expected == 3));
    assert(bool(levels[LED2]) == (expected == 2 || expected == 3));
}

void analogWrite(uint8_t pin, int value) {
    // Move writes left and right, then MotorStop brakes both exactly one second later.
    assert(runningProgram && okDown && !modeDown && pwmWrites < 4);
    checkSelection(runningProgram);
    const bool left = pwmWrites % 2 == 0;
    const bool braking = pwmWrites >= 2;
    const int percent = braking ? 0 : (left ? expectedLeft : expectedRight);
    assert(pin == (left ? PWMA : PWMB));
    assert(levels[left ? AIN1 : BIN1] == (percent <= 0 ? HIGH : LOW));
    assert(levels[left ? AIN2 : BIN2] == (percent >= 0 ? HIGH : LOW));
    assert(value == (braking ? MOTOR_PWM_MAX : std::abs(percent) * MOTOR_PWM_MAX / 100));
    if (pwmWrites == 0) startedAt = nowMs;
    assert(nowMs - startedAt == (braking ? 1000UL : 0UL));
    ++pwmWrites;
}

PinStatus digitalRead(uint8_t pin) {
    assert(pin == MODE_PIN || pin == OK_PIN);
    return (pin == MODE_PIN ? modeDown : okDown) ? LOW : HIGH;
}

unsigned long millis() { return nowMs; }

void delay(unsigned long ms) {
    if (ms == 50 && levels[LED1] && levels[LED2]) ++startupFlashes;
    if (runningProgram && pwmWrites == 2) checkSelection(runningProgram);
    if (runningProgram && pwmWrites == 4 && ms == 5) brakeDelay = true;
    nowMs += ms;
    assert(nowMs < 60000 && "Unexpected blocking wait");
}

static void sample(bool mode, bool ok, unsigned long duration = 60) {
    modeDown = mode;
    okDown = ok;
    const auto start = nowMs;
    while (nowMs - start < duration) {
        loop();
        ++nowMs;
    }
}

static void selectNext(uint8_t expected) {
    sample(true, false, 500);  // Holding MODE must advance exactly once.
    sample(false, false);
    checkSelection(expected);
}

static void runSelected(int left, int right) {
    runningProgram = selectedProgram;
    expectedLeft = left;
    expectedRight = right;
    pwmWrites = 0;
    brakeDelay = false;
    sample(false, true);
    assert(pwmWrites == 4 && brakeDelay);
    runningProgram = 0;
    checkSelection(0);
    sample(false, true, 500);  // Keep holding OK after the program finishes.
    sample(false, false);
    checkSelection(0);
}

int main() {
    initVariant();
    modeDown = true;
    setup();
    assert(startupFlashes == 5);
    sample(true, false, 500);  // Already pressed at startup.
    sample(false, false);
    sample(false, true);       // OK with no selection.
    sample(false, false);
    sample(true, false, 15);   // Shorter than the debounce interval.
    sample(false, false);
    checkSelection(0);

    selectNext(1);
    selectNext(2);
    selectNext(3);
    selectNext(1);
    sample(true, true);        // Conflicting buttons.
    sample(false, true);       // OK still held as MODE is released.
    sample(false, false);
    sample(false, true, 15);   // Bouncing OK must not launch a program.
    sample(false, false);
    checkSelection(1);
    runSelected(20, 20);

    selectNext(1);
    selectNext(2);
    runSelected(-20, -20);
    selectNext(1);
    selectNext(2);
    selectNext(3);
    runSelected(20, -20);
    std::puts("PASS 3_SelectProgram startup, debounce, selection, OK, LEDs, timed moves and braking");
}
