// Run the actual 5_ReadSensor16CH sketch against a simulated CD74HC4067 and serial port.
#include <SPACE_RP.h>
#include <cassert>
#include <cstdio>
#include <string>

static struct {
    unsigned long baud = 0;
    std::string text;
    void begin(unsigned long rate) { baud = rate; }
    explicit operator bool() const { return baud != 0; }
    void print(const char *s) { text += s; }
    void print(char c) { text += c; }
    void print(int n) { text += std::to_string(n); }
    void println() { text += '\n'; }
} Serial;

static PinMode modes[30];
static PinStatus levels[30];
static int resolution, waits, samples, frames;
static bool settled;

void pinMode(uint8_t pin, PinMode mode) { modes[pin] = mode; }
void analogWriteFreq(uint32_t) {}
void analogWriteResolution(int) {}
void analogReadResolution(int bits) { resolution = bits; }
void analogWrite(uint8_t, int) { assert(false && "Unexpected motor command"); }
PinStatus digitalRead(uint8_t pin) { return levels[pin]; }

void digitalWrite(uint8_t pin, PinStatus value) {
    if (pin >= 8 && pin <= 13) assert(value == LOW);
    if (pin >= 21 && pin <= 24) assert(!settled);
    levels[pin] = value;
}

void delay(unsigned long ms) {
    if (waits < 11) {
        const auto state = waits < 10 && waits % 2 == 0 ? HIGH : LOW;
        assert(levels[LED1] == state && levels[LED2] == state);
        assert(ms == (waits < 10 ? 50UL : 250UL));
        ++waits;
    } else {
        assert(ms == 100 && samples == 16 && !Serial.text.empty() && Serial.text.back() == '\n');
        ++frames;
    }
}

void delayMicroseconds(unsigned long us) {
    assert(us == 5 && !settled);
    settled = true;
}

int analogRead(uint8_t pin) {
    assert(pin == 29 && resolution == 10 && settled && samples < 16);
    assert(Serial.text.empty());  // Acquire all channels before printing this frame.
    settled = false;
    int selected = 0;
    for (int bit = 0; bit < 4; ++bit) {
        assert(modes[24 - bit] == OUTPUT);
        selected |= levels[24 - bit] << bit;
    }
    assert(selected == samples);
    ++samples;
    return (frames ? 15 - selected : selected) * 1023 / 15;
}

#include "../platform/libraries/SpaceRP/examples/5_ReadSensor16CH/5_ReadSensor16CH.ino"

int main() {
    initVariant();
    setup();
    assert(waits == 11 && Serial.baud == 115200 && samples == 0);
    for (int frame = 0; frame < 2; ++frame) {
        samples = 0;
        Serial.text.clear();
        loop();
        assert(samples == 16 && !settled && frames == frame + 1);
        std::string expected;
        for (int i = 0; i < 16; ++i) {
            const int value = (frame ? 15 - i : i) * 1023 / 15;
            if (i > 0) expected += " | ";
            expected += "F[" + std::to_string(i) + "] = " + std::to_string(value);
        }
        expected += '\n';
        assert(Serial.text == expected);
    }
    puts("PASS 5_ReadSensor16CH startup, 16 channels, ADC timing, serial output and idle motors");
}
