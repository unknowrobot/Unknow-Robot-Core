#include <SPACE_RP.h>
#include <cassert>
#include <climits>
#include <cstdio>

static PinMode modes[30];
static int values[30], bits, freq, ledPulses, reads;
static unsigned long elapsed;

void pinMode(uint8_t p, PinMode m) {
    modes[p] = m;
    if (m == INPUT_PULLUP) values[p] = HIGH;
}
void digitalWrite(uint8_t p, PinStatus s) {
    if (p == 17 && s == HIGH) ++ledPulses;
    values[p] = s;
}
PinStatus digitalRead(uint8_t p) {
    if (reads) {
        // A bouncing contact followed by a stable press.
        assert(p == 7 && reads <= 5);
        const PinStatus sample[] = {HIGH, LOW, HIGH, LOW, LOW};
        return sample[reads++ - 1];
    }
    return values[p] ? HIGH : LOW;
}
void analogWrite(uint8_t p, int v) {
    assert((p == 10 || p == 13) && v >= 0 && v <= 255);
    values[p] = v;
}
void analogWriteFreq(uint32_t hz) { freq = hz; }
void analogWriteResolution(int n) { bits = n; }
void delay(unsigned long ms) {
    elapsed += ms;
    assert(elapsed < 10000);
}

static void checkMotors(int left, int right, int pwm) {
    // Zero brakes with both direction pins high and full PWM.
    assert(values[8] == (left <= 0) && values[9] == (left >= 0) && values[10] == pwm);
    assert(values[11] == (right <= 0) && values[12] == (right >= 0) && values[13] == pwm);
}

int main() {
    initVariant();
    assert(bits == 8 && freq == 20000 && elapsed == 0);
    assert(MOTOR_PWM_MAX == 255 && MOTOR_DUTY_RESOLUTION == 100);
    for (int p = 0; p < 30; ++p) {
        if (p == 6 || p == 7) assert(modes[p] == INPUT_PULLUP);
        else if ((p >= 8 && p <= 13) || p == 17 || p == 18)
            assert(modes[p] == OUTPUT && values[p] == LOW);
        else assert(modes[p] == INPUT && values[p] == 0);
    }
    assert(!OKPressed() && !ModePressed());
    values[6] = LOW;
    assert(ModePressed() && !OKPressed());
    MODE();
    assert(elapsed == 20);
    reads = 1;
    OK();
    assert(elapsed == 61 && reads == 6);
    reads = 0;
    values[7] = LOW;
    assert(OKPressed());

    elapsed = 0;
    Blink(3, 50);
    assert(elapsed == 300 && ledPulses == 3 && !values[17] && !values[18]);
    LED1_ON();
    assert(values[17] && !values[18]);
    LED2_ON();
    LED1_OFF();
    assert(!values[17] && values[18]);
    LED_OFF();

    Motor1(50);
    assert(!values[8] && values[9] && values[10] == 127 && !values[13]);
    Motor2(-100);
    assert(values[11] && !values[12] && values[13] == 255 && values[10] == 127);
    RobotSetup();
    assert(values[10] == 127 && values[13] == 255);

    // All commands use the same signed percentages, clamped before PWM conversion.
    const struct { int left, right, pwm; } cases[] = {
        {0, 0, 255}, {1, -1, 2}, {-20, 20, 51}, {25, -25, 63}, {-50, 50, 127},
        {100, -100, 255}, {-100, 100, 255}, {101, -101, 255}, {-101, 101, 255},
        {200, -200, 255}, {-200, 200, 255}, {INT_MAX, INT_MIN, 255}, {INT_MIN, INT_MAX, 255}
    };
    for (const auto &c : cases) {
        Motor1(c.left);
        Motor2(c.right);
        checkMotors(c.left, c.right, c.pwm);
        Motor(c.right, c.left);
        checkMotors(c.right, c.left, c.pwm);
        Move(c.left, c.right, 0);
        checkMotors(c.left, c.right, c.pwm);
    }
    Motor(0, 20);
    assert(values[8] && values[9] && values[10] == 255);
    assert(!values[11] && values[12] && values[13] == 51);
    Move(-20, 0, 0);
    assert(values[8] && !values[9] && values[10] == 51);
    assert(values[11] && values[12] && values[13] == 255);
    Move(-25, 50, 400);
    assert(elapsed == 700 && values[10] == 63 && values[13] == 127);
    assert(values[8] && !values[9] && !values[11] && values[12]);
    MotorStop();
    assert(elapsed == 705 && values[8] && values[9] && values[11] && values[12]);
    assert(values[10] == 255 && values[13] == 255);
    Move(50, 50, -1);
    assert(elapsed == 710 && values[8] && values[9] && values[11] && values[12]);
    puts("PASS startup, button bounce, LEDs, 8-bit PWM at 20 kHz, motor direction, clamping, timing and braking");
}
