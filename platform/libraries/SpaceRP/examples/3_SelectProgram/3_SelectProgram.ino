/*
  3_SelectProgram — เลือกท่าทางด้วย MODE แล้วกด OK เพื่อให้หุ่นทำงานหนึ่งรอบ

  ก่อนเริ่ม
  ยกล้อทั้งสองให้พ้นพื้น แล้วเปิดเครื่องโดยปล่อยปุ่มทั้งคู่
  เมื่อไฟกะพริบ 5 ครั้งแล้วดับ แสดงว่ายังไม่ได้เลือกโปรแกรม กด OK ตอนนี้ล้อจะไม่หมุน
  ตัวอย่างนี้ใช้ไฟบอกสถานะ จึงไม่ต้องเปิด Serial Monitor

  กดแล้วปล่อย MODE ทีละครั้ง นับจากตอนที่ไฟดับทั้งคู่
    1 ครั้ง   ไฟซ้ายติด      Program1 เดินหน้า 1 วินาทีแล้วหยุด
    2 ครั้ง   ไฟขวาติด      Program2 ถอยหลัง 1 วินาทีแล้วหยุด
    3 ครั้ง   ไฟติดทั้งคู่     Program3 หมุนขวาอยู่กับที่ 1 วินาทีแล้วหยุด
    4 ครั้ง   ไฟซ้ายติด      วนกลับไปเลือก Program1

  ลองสั่งถอยหลัง
  1. กด MODE แล้วปล่อยสองครั้ง ไฟจะเปลี่ยนจากดวงซ้ายเป็นดวงขวา
  2. เมื่อไฟขวาติดค้าง กด OK หนึ่งครั้ง ล้อทั้งสองจะถอยหลังด้วยกำลังขับ 20%
  3. ไฟขวาติดตลอดช่วงที่ล้อหมุน เมื่อหยุดแล้วไฟจะดับ เลือกโปรแกรมใหม่ได้เลย

  ถ้ากดค้างแล้วโหมดไม่เปลี่ยนต่อ ให้ปล่อยแล้วกดใหม่ หนึ่งครั้งนับหนึ่งโหมด
  ถ้ากดสองปุ่มพร้อมกัน ให้ปล่อยทั้งคู่ก่อน ระหว่าง Move() โปรแกรมจะไม่อ่านปุ่ม
  กด MODE ระหว่างที่ล้อกำลังหมุนจึงไม่หยุดมอเตอร์ในตัวอย่างนี้

  ลองแก้ทีละจุด
  เปลี่ยนเวลาใน Program1 จาก 1000 เป็น 500 เพื่อเดินหน้าครึ่งวินาที
  คง MotorStop() ไว้เสมอ เพราะ Move() ครบเวลาแล้วล้อยังหมุนต่อ
*/

#include <SPACE_RP.h>  // เตรียมปุ่ม ไฟ และมอเตอร์ให้อัตโนมัติก่อนเข้า setup()

uint8_t selectedProgram = 0;  // 0 คือยังไม่ได้เลือกโปรแกรม

// Move(กำลังล้อซ้าย, กำลังล้อขวา, เวลาที่รอเป็นมิลลิวินาที)
// แต่ละล้อรับค่า -100 ถึง 100 ค่าบวกเดินหน้า ค่าลบถอยหลัง และ 0 เบรก
void Program1() {
  Move(20, 20, 1000);  // เดินหน้าทั้งสองล้อที่กำลังขับ 20% นาน 1 วินาที
  MotorStop();
}

void Program2() {
  Move(-20, -20, 1000);  // ค่าลบสั่งให้ทั้งสองล้อถอยหลัง
  MotorStop();
}

void Program3() {
  Move(20, -20, 1000);  // ล้อซ้ายเดินหน้า ล้อขวาถอยหลัง จึงหมุนขวาอยู่กับที่
  MotorStop();
}

void showSelection() {
  // LED1 คือไฟซ้าย และ LED2 คือไฟขวา
  switch (selectedProgram) {
    case 1: LED1_ON();  LED2_OFF(); break;
    case 2: LED1_OFF(); LED2_ON();  break;
    case 3: LED_ON();               break;
    default: LED_OFF();             break;
  }
}

void runSelectedProgram() {
  // switch เรียกเพียงโปรแกรมที่เลือกไว้ แล้ว break ออกจากชุดคำสั่ง
  switch (selectedProgram) {
    case 1: Program1(); break;
    case 2: Program2(); break;
    case 3: Program3(); break;
  }
  selectedProgram = 0;  // ล้างตัวเลือกเดิม ป้องกันการกด OK ซ้ำแล้วล้อหมุนอีก
  showSelection();
}

// ตั้งชื่อให้สถานะปุ่มทั้ง 4 แบบ เพื่อแยกการเลือกโหมดออกจากการยืนยัน
constexpr uint8_t NO_BUTTON = 0;
constexpr uint8_t MODE_BUTTON = 1;
constexpr uint8_t OK_BUTTON = 2;
constexpr uint8_t BOTH_BUTTONS = 3;
constexpr uint32_t DEBOUNCE_MS = 25;
uint8_t lastReading;   // สถานะปุ่มที่อ่านในรอบก่อน
uint32_t changedAt;    // เวลาล่าสุดที่สถานะเปลี่ยน
bool readyForPress;    // รับการกดครั้งใหม่ได้เมื่อปล่อยปุ่มทั้งคู่แล้ว

uint8_t readButtons() {
  const bool mode = ModePressed();
  const bool ok = OKPressed();
  if (mode && ok) return BOTH_BUTTONS;
  if (mode) return MODE_BUTTON;
  if (ok) return OK_BUTTON;
  return NO_BUTTON;
}

void setup() {
  Blink(5, 50);  // ไฟทั้งสองดวงกะพริบ 5 ครั้งเมื่อโปรแกรมเริ่มทำงาน
  delay(250);    // พัก 0.25 วินาที แยกไฟเริ่มต้นออกจากไฟบอกโหมด
  showSelection();
  lastReading = readButtons();
  changedAt = millis();
  readyForPress = (lastReading == NO_BUTTON);  // ถ้ากดค้างตอนเปิดเครื่อง ต้องปล่อยก่อน
}

void loop() {
  // หน้าสัมผัสปุ่มอาจเด้ง จึงเริ่มจับเวลาใหม่ทุกครั้งที่อ่านค่าได้ต่างจากรอบก่อน
  // millis() ให้เวลาตั้งแต่เปิดเครื่อง เราใช้ผลต่างเพื่อดูว่าปุ่มนิ่งนานพอหรือยัง
  const uint8_t reading = readButtons();
  const uint32_t now = millis();
  if (reading != lastReading) {
    lastReading = reading;
    changedAt = now;
  }

  // ถ้ากดพร้อมกัน ให้ปล่อยทั้งสองปุ่มก่อนเลือกหรือยืนยันอีกครั้ง
  if (reading == BOTH_BUTTONS) readyForPress = false;
  if (now - changedAt < DEBOUNCE_MS) return;  // ยังไม่ครบ 25 มิลลิวินาที ให้ loop() อ่านอีกครั้ง
  if (reading == NO_BUTTON) {
    readyForPress = true;
    return;
  }
  if (!readyForPress) return;
  readyForPress = false;  // กดค้างนับเพียงครั้งเดียว

  if (reading == MODE_BUTTON) {
    // % คือการหาเศษจากการหาร เช่น 3 หาร 3 เหลือเศษ 0 เมื่อบวก 1 จึงวนกลับไปโปรแกรม 1
    selectedProgram = selectedProgram % 3 + 1;
    showSelection();
  } else if (reading == OK_BUTTON && selectedProgram != 0) {
    runSelectedProgram();
  }
}
