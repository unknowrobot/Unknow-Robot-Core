// Compile the three real sketches together, using the library's button and motor code.
#include <SPACE_RP.h>
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>

static unsigned long nowMs;
static struct {
    unsigned long baud;
    bool connected;
    std::string text;
    void begin(unsigned long rate) { assert(nowMs == 750); baud = rate; }
    explicit operator bool() const { return connected && baud; }
    void print(const char *s) { text += s; }
    void print(bool value) { text += value ? '1' : '0'; }
    void println(bool value) { print(value); text += '\n'; }
} Serial;

unsigned long millis() { return nowMs; }
namespace buttons {
#include "../platform/libraries/SpaceRP/examples/1_ButtonAndLED/1_ButtonAndLED.ino"
}
namespace waitButton {
#include "../platform/libraries/SpaceRP/examples/2_WaitButton/2_WaitButton.ino"
}
namespace motors {
#include "../platform/libraries/SpaceRP/examples/4_MotorControl/4_MotorControl.ino"
}

struct Press { uint8_t pin; unsigned long down, up; };
static std::vector<Press> presses;
static PinStatus levels[30];
static int moving, braked, motorWrites;
static bool motorTest;
static unsigned long expectedMotion;

// Bit 0 denotes left, bit 1 right for both LEDs and motors.
static int leds() { return levels[LED1] + 2 * levels[LED2]; }
void pinMode(uint8_t, PinMode) {}
void digitalWrite(uint8_t pin, PinStatus value) { levels[pin] = value; }
PinStatus digitalRead(uint8_t pin) {
    assert(pin == OK_PIN || pin == MODE_PIN);
    if (motorTest) assert(leds() == 3);
    for (const auto &p : presses)
        if (p.pin == pin && p.down <= nowMs && nowMs < p.up) return LOW;
    return HIGH;
}
void analogWriteFreq(uint32_t) {}
void analogWriteResolution(int) {}
void analogWrite(uint8_t pin, int value) {
    assert(motorTest && nowMs >= expectedMotion && !leds());
    assert(pin == PWMA || pin == PWMB);
    const int bit = pin == PWMA ? 1 : 2;
    const auto in1 = levels[pin == PWMA ? AIN1 : BIN1];
    const auto in2 = levels[pin == PWMA ? AIN2 : BIN2];
    // Each command writes both wheels: forward, brake, reverse, brake.
    assert(motorWrites < 8);
    const int phase = motorWrites++ / 2;
    if (phase == 1 || phase == 3) {
        assert(in1 == HIGH && in2 == HIGH);
        assert(value == 255);
        moving &= ~bit;
        braked |= bit;
    } else {
        assert(in1 == (phase == 0 ? LOW : HIGH) && in2 == (phase == 0 ? HIGH : LOW));
        assert(value == 51);  // 20% in either direction.
        moving |= bit;
        braked &= ~bit;
    }
}

struct Step { unsigned long at, ms; int lights, wheels; };
static std::vector<Step> steps;

void delay(unsigned long ms) {
    if (nowMs < 500) {
        assert(ms == 50 && leds() == ((nowMs / 50) % 2 ? 0 : 3));
    } else if (nowMs == 500) {
        assert(ms == 250 && !leds());
    } else if (ms >= 20 || ms == 5) {  // Omit short button polling intervals.
        if (ms == 5) assert(braked == 3);
        steps.push_back({nowMs, ms, leds(), moving});
    }
    nowMs += ms;
    assert(nowMs < 10000 && "Button wait did not finish");
}

static void check(unsigned i, unsigned long at, unsigned long ms, int lights, int wheels = 0) {
    const auto &step = steps.at(i);
    assert(step.at == at && step.ms == ms && step.lights == lights && step.wheels == wheels);
}

static void testButtons() {
    buttons::setup();
    assert(Serial.baud == 115200 && !leds() && steps.size() == 2);
    check(0, 750, 500, 1);
    check(1, 1250, 500, 2);
    presses = {{OK_PIN, 1750, 1760}};
    buttons::loop();  // LEDs work even with Serial Monitor closed.
    assert(leds() == 1 && Serial.text.empty());
    Serial.connected = true;
    for (int keys = 0; keys < 4; ++keys) {
        presses.clear();
        if (keys & 1) presses.push_back({OK_PIN, nowMs, nowMs + 250});
        if (keys & 2) presses.push_back({MODE_PIN, nowMs, nowMs + 250});
        Serial.text.clear();
        for (int i = 0; i < 25; ++i) buttons::loop();
        assert(leds() == keys);
        assert(Serial.text == "Unknow Robot | Space-RP | OK=" + std::to_string(keys & 1)
                            + " MODE=" + std::to_string(keys >> 1) + "\n");
    }
}

static void testWaitButton() {
    nowMs = 0;
    steps.clear();
    // MODE first should do nothing. A five-ms tap precedes each real press.
    presses = {{MODE_PIN, 760, 790}, {OK_PIN, 800, 805}, {OK_PIN, 850, 890},
               {MODE_PIN, 900, 905}, {MODE_PIN, 950, 990}};
    waitButton::setup();
    check(0, 800, 20, 1);
    check(1, 850, 20, 1);
    check(2, 900, 20, 2);
    check(3, 950, 20, 2);
    for (int i = 0; i < 6; ++i) check(4 + i, 970 + i * 100, 100, i % 2 ? 0 : 3);
    waitButton::loop();
    assert(steps.size() == 10 && !leds());
}

static void testMotors(bool heldAtStartup) {
    nowMs = 0;
    steps.clear();
    braked = motorWrites = 0;
    motorTest = true;
    // OK() confirms the pressed level after 20 ms, without waiting for release.
    if (heldAtStartup) {
        presses = {{OK_PIN, 0, 1900}};
        expectedMotion = 770;
    } else {
        presses = {{MODE_PIN, 780, 820}, {OK_PIN, 940, 945}, {OK_PIN, 1130, 1300}};
        expectedMotion = 1150;
    }
    motors::setup();
    unsigned i = 0;
    if (!heldAtStartup) check(i++, 940, 20, 3);  // Short tap ignored.
    const auto first = expectedMotion;
    check(i++, first - 20, 20, 3);
    check(i++, first, 1000, 0, 3);
    check(i++, first + 1000, 5, 0);
    check(i++, first + 1005, 500, 0);
    check(i++, first + 1505, 1000, 0, 3);
    check(i++, first + 2505, 5, 0);
    motors::loop();
    assert(steps.size() == i && motorWrites == 8 && !leds() && !moving && braked == 3);
}

int main() {
    initVariant();
    testButtons();
    testWaitButton();
    testMotors(false);
    testMotors(true);
    std::puts("PASS ButtonAndLED, WaitButton and MotorControl");
}
