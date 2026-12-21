# Unknow Robot Core v1.0.0 · Space-RP

แพ็กเกจบอร์ดสำหรับ Arduino IDE 2 รองรับ Space-RP ชิป RP2350A พร้อมไลบรารี SpaceRP และตัวอย่างภาษาไทย 6 โปรแกรม

- ใช้ `#include <SPACE_RP.h>` เพื่อเตรียมปุ่ม OK, MODE, ไฟ LED และมอเตอร์ให้พร้อมก่อนเข้า setup()
- คำสั่งมอเตอร์รับกำลังขับ −100 ถึง 100 ใช้ PWM 8 บิต มีตัวอย่างเดินหน้า ถอยหลัง และเลือกโปรแกรมด้วยปุ่ม
- ดูค่าแสงดิบ 16 ช่องต่อเนื่องผ่าน Serial Monitor ที่ 115200 baud ด้วยตัวอย่าง 5 หรือ 6
- ตัวอย่าง 6 ใช้ `b` เพื่อตรวจไฟ ปุ่ม มอเตอร์ และเซนเซอร์ หรือ `f` เพื่อดูค่าแสงอย่างเดียว ใช้ `s` เพื่อกลับจากหน้าค่าแสงไปยังเมนู

## การติดตั้ง

เปิด Arduino IDE 2 แล้วเพิ่มสองบรรทัดนี้ใน Additional Boards Manager URLs

```text
https://github.com/unknowrobot/Unknow-Robot-Core/releases/latest/download/package_unknowrobot_index.json
https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
```

จากนั้นติดตั้ง **Unknow Robot 1.0.0** แล้วเลือก **Tools → Board → Unknow Robot → Space-RP** เมื่อตั้ง URL ทั้งสองแล้ว Boards Manager จะติดตั้งเครื่องมือที่ใช้คอมไพล์ให้เอง หากต้องการให้เมนูพอร์ตตรวจหา UF2 Board ให้ติดตั้ง Arduino-Pico เพิ่ม รุ่นที่ทดสอบคือ 6.5.0 ดู[คู่มือการติดตั้ง](https://github.com/unknowrobot/Unknow-Robot-Core#readme)

## ไฟล์แนบ

- `package_unknowrobot_index.json` เป็นดัชนีที่ใช้ใน Boards Manager
- `unknowrobot-rp2040-1.0.0.zip` เป็นแพ็กเกจบอร์ดพร้อมไลบรารี
- `SpaceRP-1.0.0.zip` เป็นไลบรารีแยก ผู้ที่ติดตั้งบอร์ดแล้วไม่ต้องติดตั้งซ้ำ
- `Unknow-Robot-Space-RP-1.0.0-kit.zip` มีซอร์ส คู่มือ และ UF2 ทั้ง 6 ตัวอย่าง
- `THIRD_PARTY.md` และ `SHA256SUMS.txt` ระบุส่วนประกอบภายนอกและค่าตรวจสอบไฟล์

คอมไพล์ผ่านทั้ง 6 ตัวอย่างด้วยการตั้งค่าเริ่มต้นและผ่านชุดทดสอบจำลองบน macOS ยังไม่ได้ทดสอบบอร์ดจริง ควรยกล้อให้พ้นพื้นก่อนทดลองมอเตอร์ ดูข้อจำกัดเพิ่มเติมใน TESTING.md
