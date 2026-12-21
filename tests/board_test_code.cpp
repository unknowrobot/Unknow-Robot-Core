// Run the actual self-test and SpaceRP motor driver with a scripted clock and inputs.
#include <SPACE_RP.h>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static unsigned long nowMs;
static PinStatus levels[30];
struct Press {
    unsigned long down, up;
    bool held() const { return down <= nowMs && nowMs < up; }
};
static Press ok, mode, startMotors;
static void (*onFirstButtonRead)();

struct MockSerial {
    unsigned long disconnectAt = 90000;
    // One reply per prompt, with optional extra bytes in the first submission.
    const char *replies = "";
    const char *suffix = "";
    size_t lastPromptSize = 0;
    bool sent = false;
    std::string text;
    void begin(unsigned long) {}
    operator bool() const { return nowMs < disconnectAt; }
    int available() const {
        if (!*this) return 0;
        if (sent && *suffix) return static_cast<int>(std::strlen(suffix));
        if (!*replies || (sent && text.size() == lastPromptSize)) return 0;
        return nowMs >= 5000;
    }
    int read() {
        if (!available()) return -1;
        if (sent && *suffix) return *suffix++;
        lastPromptSize = text.size();
        sent = true;
        return *replies++;
    }
    void print(const char *s) { text += s; }
    void print(char c) { text += c; }
    void print(int n) { text += std::to_string(n); }
    void println() { text += '\n'; }
    template<typename T> void println(T v) { print(v); println(); }
} Serial;

unsigned long millis() { return nowMs; }
static struct {
    PinMode modes[30];
    int bits, reads, writes, rows, stopAfter;
    const char *stop;
    bool settled;
} mux;

void delay(unsigned long ms) {
    nowMs += ms;
    assert(nowMs < 90000 && "Unexpected blocking wait");
    if (mux.reads > mux.rows * 16) {
        assert(ms == 100 && mux.reads == (mux.rows + 1) * 16);
        if (++mux.rows == mux.stopAfter) {
            if (mux.stop) Serial.replies = mux.stop;
            else Serial.disconnectAt = nowMs;
        }
    }
}

void delayMicroseconds(unsigned int us) {
    assert(us == 5 && !mux.settled);
    mux.settled = true;
}
void pinMode(uint8_t pin, PinMode m) { mux.modes[pin] = m; }
void digitalWrite(uint8_t pin, PinStatus value) {
    if (pin >= 21 && pin <= 24) {
        assert(!mux.settled);
        ++mux.writes;
    }
    levels[pin] = value;
}
PinStatus digitalRead(uint8_t pin) {
    assert(pin == MODE_PIN || pin == OK_PIN);
    if (onFirstButtonRead) {
        onFirstButtonRead();
        onFirstButtonRead = nullptr;
    }
    const bool held = pin == MODE_PIN ? mode.held() : ok.held() || startMotors.held();
    return held ? LOW : HIGH;
}
void analogReadResolution(int bits) { mux.bits = bits; }
static int sensorValue(int channel, int row) {
    return ((channel + row) % 16) * 1023 / 15;
}
int analogRead(uint8_t pin) {
    assert(Serial && pin == 29 && mux.bits == 10 && mux.settled);
    assert(mux.rows < mux.stopAfter && mux.reads < (mux.rows + 1) * 16);
    mux.settled = false;
    int channel = 0;
    for (int bit = 0; bit < 4; ++bit) {
        assert(mux.modes[24 - bit] == OUTPUT);
        channel |= levels[24 - bit] << bit;
    }
    assert(channel == mux.reads % 16);
    ++mux.reads;
    return sensorValue(channel, mux.rows);
}
void analogWriteFreq(uint32_t) {}
void analogWriteResolution(int) {}

struct Drive {
    uint8_t pin;
    int direction;
    unsigned long start, stop;
};
static std::vector<Drive> drives;

void analogWrite(uint8_t pin, int value) {
    assert(!mux.reads);
    assert(pin == PWMA || pin == PWMB);
    const auto in1 = levels[pin == PWMA ? AIN1 : BIN1];
    const auto in2 = levels[pin == PWMA ? AIN2 : BIN2];
    if (in1 && in2) {
        assert(value == 255);
        for (auto &drive : drives)
            if (drive.pin == pin && !drive.stop) drive.stop = nowMs;
    } else {
        assert(in1 != in2 && value == 51);  // 20% PWM
        assert(Serial && !mode.held() && !ok.held());
        if (startMotors.up) assert(nowMs >= startMotors.up + 25);
        drives.push_back({pin, in2 ? 1 : -1, nowMs, 0});
    }
}

#include "../platform/libraries/SpaceRP/examples/6_BoardTestCode/6_BoardTestCode.ino"

static void reset(Press okPress = {}, Press modePress = {}) {
    nowMs = 0;
    ok = okPress;
    mode = modePress;
    startMotors = {};
    onFirstButtonRead = nullptr;
    Serial = {};
    mux = {};
    drives.clear();
}

static void checkAbort(unsigned long cutoff) {
    assert(testMotors(true) == 0);
    assert(drives.size() == 1 && drives[0].start < cutoff);
    assert(drives[0].stop >= cutoff && drives[0].stop <= cutoff + 10);
}

static void checkReadings() {
    assert(mux.rows == mux.stopAfter && mux.reads == mux.rows * 16 && !mux.settled);
    assert(mux.writes == 4 * mux.reads);
    for (int pin = 21; pin <= 24; ++pin) assert(mux.modes[pin] == INPUT_PULLDOWN);
    for (const char *old : {"พื้นขาว", "พื้นดำ", "ผลต่าง", "[SKIP] Sensor",
                            "[PASS] Sensor", "[FAIL] Sensor", "[PASS] LED", "[FAIL] LED",
                            "[PASS] Motor", "[FAIL] Motor"})
        assert(Serial.text.find(old) == std::string::npos);
    size_t at = 0;
    for (int frame = 0; frame < mux.rows; ++frame) {
        std::string row;
        for (int ch = 0; ch < 16; ++ch) {
            if (ch) row += " | ";
            row += "F[" + std::to_string(ch) + "] = " + std::to_string(sensorValue(ch, frame));
        }
        at = Serial.text.find("F[0] = ", at);
        assert(at != std::string::npos && Serial.text.compare(at, row.size() + 1, row + '\n') == 0);
        at += row.size() + 1;
    }
    assert(Serial.text.find("F[0] = ", at) == std::string::npos);
}

static void checkSensor(int rows, const char *stop) {
    reset();
    Serial.replies = rows ? "fx" : "fs";  // Ignore x, or stop before the first sample.
    mux.stopAfter = rows;
    mux.stop = stop;
    loop();
    assert(drives.empty() && !*Serial.replies);
    if (!stop) assert(!Serial);
    checkReadings();
}

static void checkMotorSequence() {
    assert(drives.size() == 6);
    const uint8_t pins[] = {PWMA, PWMB, PWMA, PWMB, PWMA, PWMB};
    const int directions[] = {1, 1, -1, -1, 1, 1};
    for (unsigned i = 0; i < drives.size(); ++i) {
        const auto &drive = drives[i];
        assert(drive.pin == pins[i] && drive.direction == directions[i]);
        assert(drive.stop - drive.start == 400);
        if (i == 3 || i == 5) assert(drive.start == drives[i - 1].start);
        else if (i) assert(drive.start >= drives[i - 1].stop + 500);
    }
}

static void checkFullBoard() {
    reset();
    Serial.replies = "b";  // No confirmations before the automatic sensor stream.
    mux.stopAfter = 3;
    mux.stop = "s";
    onFirstButtonRead = [] {
        // Start only when the sketch polls the buttons, regardless of LED test duration.
        ok = {nowMs + 100, nowMs + 180};
        mode = {nowMs + 2100, nowMs + 2180};
        startMotors = {nowMs + 4100, nowMs + 4180};
    };
    loop();
    assert(!onFirstButtonRead && !*Serial.replies);
    checkMotorSequence();
    checkReadings();
    const auto firstRow = Serial.text.find("F[0] = ");
    for (const char *label : {"[PASS] OK", "[PASS] MODE"}) {
        const auto at = Serial.text.find(label);
        assert(at < firstRow && at == Serial.text.rfind(label));
    }
    assert(Serial.text.find("[FAIL]") == std::string::npos);
}

static void checkDisconnect() {
    reset();
    Serial.replies = "b";
    onFirstButtonRead = [] { Serial.disconnectAt = nowMs + 50; };
    loop();
    assert(!onFirstButtonRead && !Serial && nowMs < Serial.disconnectAt + 100);
    assert(drives.empty() && !mux.reads && !mux.writes);
    for (const char *status : {"[PASS]", "[FAIL]", "[SKIP]"})
        assert(Serial.text.find(status) == std::string::npos);
}

int main() {
    initVariant();
    reset();
    setup();
    assert(nowMs == 750 && !levels[LED1] && !levels[LED2] && drives.empty());
    // With unresponsive buttons the stream is still reachable without moving.
    Serial.replies = "bs";
    Serial.suffix = "\r\n";
    loop();
    assert(drives.empty() && !mux.reads && !mux.writes);
    for (const char *label : {"[FAIL] OK", "[FAIL] MODE"}) {
        const auto at = Serial.text.find(label);
        assert(at != std::string::npos && at == Serial.text.rfind(label));
    }
    checkReadings();

    checkFullBoard();
    checkDisconnect();

    checkSensor(0, "s");
    checkSensor(3, "S");
    checkSensor(2, nullptr);  // Disconnect between rows.

    const Press click{100, 180};
    reset(click);
    assert(waitButtonClick(500) == 1 && nowMs >= click.up + 25);
    reset({}, click);
    assert(waitButtonClick(500) == 2);
    reset({100, 115});  // Contact bounce
    assert(waitButtonClick(500) == 0);
    reset(click);
    Serial.disconnectAt = 150;
    assert(waitButtonClick(500) == 0 && nowMs < 500);

    reset(click);
    assert(testMotors(false) == 0 && drives.empty());  // Button checks failed
    reset({0, 180});   // Held before the prompt
    assert(testMotors(true) == 0 && drives.empty());
    reset({100, 20000});  // Never released
    assert(testMotors(true) == 0 && drives.empty() && nowMs == 15000);
    reset(click, {100, 145});  // Both buttons, then OK alone
    assert(testMotors(true) == 0 && drives.empty());
    reset({}, click);  // MODE skips
    assert(testMotors(true) == 0 && drives.empty() && nowMs < 15000);

    reset(click, {350, 500});
    checkAbort(350);
    reset(click);
    Serial.disconnectAt = 350;
    checkAbort(350);

    reset(click);
    assert(testMotors(true) == 1);
    assert(!*Serial.replies);
    checkMotorSequence();
    std::puts("PASS 6_BoardTestCode button gate, skip, abort, motor phases, braking and raw 16-channel stream");
}
