/*
  6_BoardTestCode — ตรวจบอร์ด Space-RP แล้วดูค่าแสง 16 ช่อง

  ถ้าใช้เซนเซอร์ ให้ปิดไฟและถอด USB ก่อนต่อสายตามตัวอย่าง 5_ReadSensor16CH
  ยกล้อให้พ้นพื้นก่อนเปิดเครื่อง รอไฟกะพริบ 5 ครั้ง แล้วเปิด Serial Monitor ที่ 115200 baud
  พิมพ์ b แล้วกด Enter เพื่อตรวจทั้งบอร์ด หรือพิมพ์ f แล้วกด Enter เพื่อดูค่าแสงทันที

  เมื่อเลือก b
  1. ดูไฟซ้าย ไฟขวา แล้วไฟทั้งสองดวงจะติดพร้อมกันและดับเอง
  2. กดแล้วปล่อย OK จากนั้นรอข้อความให้กดแล้วปล่อย MODE มีเวลา 15 วินาทีต่อปุ่ม
  3. กดแล้วปล่อย OK อีกครั้งเพื่อทดสอบล้อ หรือกด MODE เพื่อข้าม
     ล้อซ้ายเดินหน้า → ล้อขวาเดินหน้า → ถอยหลังทั้งคู่ → เดินหน้าทั้งคู่
     กด MODE ระหว่างทดสอบเพื่อหยุดล้อ
  4. ค่าแสงจะแสดงต่อเนื่อง เช่น F[0] = 102 | F[1] = 815 ไปจนถึง F[15]
     ลองขยับแผงเพื่อดูค่าที่เปลี่ยนไป ส่ง s แล้วกด Enter เมื่อต้องการกลับเมนู
*/

#include <SPACE_RP.h>
#include "BoardTest.h"  // รายละเอียดของแต่ละขั้นอยู่ในอีกแท็บของตัวอย่างนี้

void setup() {
  Blink(5, 50);  // ไฟกะพริบ 5 ครั้งเมื่อเริ่มโปรแกรม
  delay(250);
  Serial.begin(115200);
}

void testBoard() {
  testLights();  // ดูไฟได้เลย โปรแกรมจะไปขั้นถัดไปเอง
  if (!Serial) return;

  // ตรวจปุ่มทีละปุ่ม บอร์ดจะแสดง PASS เมื่อกดถูก หรือ FAIL เมื่อกดผิดหรือหมดเวลา
  bool ok = testButton("OK", CLICK_OK);
  if (!Serial) return;
  bool mode = testButton("MODE", CLICK_MODE);
  if (!Serial) return;

  testMotors(ok && mode);  // ให้เริ่มทดสอบล้อได้เมื่อผ่านทั้งสองปุ่ม
  if (!Serial) return;

  showSensors();  // แสดงค่าแสงทั้ง 16 ช่องต่อเนื่องจนกว่าจะส่ง s
}

void loop() {
  if (!Serial) {  // รอเปิด Serial Monitor ก่อนแสดงเมนู
    delay(50);
    return;
  }

  Serial.println("=== Unknow Robot | Space-RP ===");
  Serial.println("b = ตรวจทั้งบอร์ด    f = ดูค่าแสง 16 ช่อง");
  char choice = readMenu();

  if (choice == 'b') testBoard();
  if (choice == 'f') showSensors();  // ดูค่าแสงอย่างเดียว ล้อจะไม่หมุน
}
