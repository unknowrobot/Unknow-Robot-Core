#pragma once
#include <SPACE_RP.h>

// เลือกเมนูครั้งเดียว รับทั้งตัวพิมพ์เล็กและตัวพิมพ์ใหญ่
char readMenu() {
  while (Serial) {
    if (Serial.available() > 0) {
      int key = Serial.read();
      if (key == 'b' || key == 'B') return 'b';
      if (key == 'f' || key == 'F') return 'f';
    }
    delay(5);
  }
  return 0;  // ปิด Serial Monitor
}

// 1. ไฟซ้าย ไฟขวา และทั้งสองดวง
void testLights() {
  Serial.println("สังเกตไฟซ้าย → ไฟขวา → ทั้งสองดวง → ดับทั้งคู่");
  delay(750);  // ให้เวลาอ่านข้อความก่อนเริ่มแสดงไฟ
  LED1_ON();
  delay(800);
  LED1_OFF();
  LED2_ON();
  delay(800);
  LED2_OFF();
  delay(250);
  LED_ON();
  delay(800);
  LED_OFF();
}

// 2. ปุ่มกด ใช้เวลารอจำกัดเพื่อให้ทดสอบขั้นอื่นต่อได้ แม้ปุ่มใดปุ่มหนึ่งเสีย
constexpr int CLICK_OK = 1;
constexpr int CLICK_MODE = 2;

// รอปล่อยทั้งคู่ก่อน แล้วตรวจการกดและปล่อยครั้งใหม่ ป้องกันการกดค้างและปุ่มเด้ง
// คืนค่า 1 เมื่อกด OK, 2 เมื่อกด MODE, 0 เมื่อหมดเวลาหรือปิด Serial Monitor
int waitButtonClick(unsigned long timeoutMs) {
  const unsigned long start = millis();
  unsigned long changed = start;
  int last = -1;
  int pressed = 0;
  bool ready = false;
  while (Serial && millis() - start < timeoutMs) {
    // 0 = ปล่อยทั้งคู่, 1 = OK, 2 = MODE, 3 = กดพร้อมกัน
    int keys = 0;
    if (OKPressed()) keys += CLICK_OK;
    if (ModePressed()) keys += CLICK_MODE;
    if (keys != last) {
      last = keys;
      changed = millis();
    }
    // ถ้ากดซ้อนกัน ให้ยกเลิกครั้งนี้และรอให้ปล่อยทั้งคู่ก่อน
    if (keys == 3 || (pressed != 0 && keys != 0 && keys != pressed)) {
      ready = false;
      pressed = 0;
    } else if (millis() - changed >= 25) {
      if (keys == 0) {
        if (pressed != 0) return pressed;  // นับเมื่อกดแล้วปล่อยนิ่งครบหนึ่งครั้งเท่านั้น
        ready = true;
      } else if (ready) {
        pressed = keys;
        ready = false;
      }
    }
    delay(5);
  }
  return 0;
}

bool testButton(const char *name, int expected) {
  Serial.print("กดแล้วปล่อย ");
  Serial.print(name);
  Serial.println(" ภายใน 15 วินาที");
  int button = waitButtonClick(15000);
  if (!Serial) return false;

  bool passed = (button == expected);
  if (passed) Serial.print("[PASS] ");
  else Serial.print("[FAIL] ");
  Serial.println(name);
  return passed;
}

// 3. มอเตอร์ เริ่มเมื่อผู้ทดสอบยืนยันด้วย OK รอบใหม่เท่านั้น
// รอทีละ 5 มิลลิวินาที เพื่อให้ตรวจ MODE และการเชื่อมต่อได้ตลอดช่วงหมุนล้อและช่วงพัก
bool waitForMotion(unsigned long durationMs) {
  const unsigned long start = millis();
  while (millis() - start < durationMs) {
    if (ModePressed() || !Serial) return false;
    delay(5);
  }
  return !ModePressed() && Serial;
}

bool testMotors(bool buttonsPassed) {
  if (!buttonsPassed) {
    Serial.println("ข้ามมอเตอร์เพราะปุ่มยังไม่ผ่านทั้งสองปุ่ม");
    return false;
  }
  Serial.println("ยกล้อให้พ้นพื้น กดแล้วปล่อย OK ภายใน 15 วินาทีเพื่อเริ่ม หรือ MODE เพื่อข้าม");
  Serial.println("แต่ละช่วงหมุน 0.4 วินาทีที่กำลัง 20% กด MODE เพื่อหยุดการทดสอบ");
  if (waitButtonClick(15000) != CLICK_OK) return false;  // เริ่มเฉพาะเมื่อกดแล้วปล่อย OK รอบใหม่

  const char *steps[] = {"ล้อซ้ายเดินหน้า", "ล้อขวาเดินหน้า", "ถอยหลังทั้งคู่", "เดินหน้าทั้งคู่"};
  for (int step = 0; step < 4; ++step) {
    Serial.println(steps[step]);
    if (ModePressed() || !Serial) return false;
    switch (step) {
      case 0: Motor1(20); break;
      case 1: Motor2(20); break;
      case 2: Motor(-20, -20); break;
      case 3: Move(20, 20, 0); break;  // เวลา 0 คือสั่งล้อแล้วไปตรวจปุ่มทันที
    }
    bool completed = waitForMotion(400);  // 400 มิลลิวินาที หรือหยุดก่อนถ้ากด MODE
    MotorStop();  // หยุดทั้งสองล้อก่อนพิมพ์ข้อความหรือรอคำตอบ
    if (!completed || !waitForMotion(500)) {
      Serial.println("หยุดการทดสอบมอเตอร์ก่อนครบทุกช่วง");
      return false;
    }
  }
  Serial.println("จบการทดสอบมอเตอร์ หยุดล้อทั้งสองแล้ว");
  return true;
}

// อ่านคำสั่งที่รออยู่ทั้งหมด ข้ามตัวขึ้นบรรทัดใหม่จากการกด Enter
bool stopRequested() {
  while (Serial.available() > 0) {
    int key = Serial.read();
    if (key == 's' || key == 'S') return true;
  }
  return false;
}

// 4. อ่านค่าแสงดิบทีละช่องผ่าน A3 เหมือนตัวอย่าง 5_ReadSensor16CH
void showSensors() {
  const uint8_t pins[] = {D24, D23, D22, D21};  // S0, S1, S2, S3
  analogReadResolution(10);  // ได้ค่าตั้งแต่ 0 ถึง 1023
  for (uint8_t pin : pins) pinMode(pin, OUTPUT);

  Serial.println("ส่ง s แล้วกด Enter เพื่อหยุดดูค่าแสงและกลับเมนู");
  while (Serial && !stopRequested()) {
    // เลือกช่อง 0 ถึง 15 แล้วเก็บค่าปัจจุบันของแต่ละช่อง
    uint16_t values[16];
    for (int ch = 0; ch < 16; ++ch) {
      for (int bit = 0; bit < 4; ++bit) {
        digitalWrite(pins[bit], (ch & (1 << bit)) ? HIGH : LOW);
      }
      delayMicroseconds(5);  // รอให้สัญญาณนิ่งหลังเปลี่ยนช่อง
      values[ch] = analogRead(A3);
    }

    // แสดงทั้ง 16 ช่องในบรรทัดเดียว เช่น F[0] = 102 | F[1] = 815
    for (int ch = 0; ch < 16; ++ch) {
      if (ch > 0) Serial.print(" | ");
      Serial.print("F[");
      Serial.print(ch);
      Serial.print("] = ");
      Serial.print(values[ch]);
    }
    Serial.println();
    delay(100);  // พัก 0.1 วินาทีแล้วอ่านชุดใหม่
  }

  // เมื่อหยุดอ่าน ให้ขาเลือกช่องกลับไปที่ช่อง 0
  for (uint8_t pin : pins) pinMode(pin, INPUT_PULLDOWN);
}
