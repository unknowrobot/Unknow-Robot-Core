# Unknow Robot Core

## ติดตั้งผ่าน Boards Manager

รุ่น 1.0.0 รองรับบอร์ด **Space-RP** ชิป RP2350A ดู[รายละเอียดรุ่น](RELEASE_NOTES.md) [ผลการทดสอบ](TESTING.md) และ[ส่วนประกอบภายนอก](THIRD_PARTY.md)

1. เปิด Arduino IDE 2 แล้วไปที่ **Settings / Preferences → Additional Boards Manager URLs**
2. เพิ่ม URL ทั้งสองรายการด้านล่าง แยกบรรทัดละหนึ่งรายการ ถ้ามี URL ของ Arduino-Pico อยู่แล้ว ให้เพิ่มเฉพาะบรรทัดแรก

   ```text
   https://github.com/unknowrobot/Unknow-Robot-Core/releases/latest/download/package_unknowrobot_index.json
   https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   ```

3. ใน Boards Manager ค้นหา **Unknow Robot** แล้วติดตั้งรุ่น **1.0.0** เลือก **Tools → Board → Unknow Robot → Space-RP** ไลบรารี SpaceRP มาพร้อมบอร์ดแล้ว
4. เปิด **File → Examples → SpaceRP → 1_ButtonAndLED** แล้วกด Verify เพื่อตรวจการติดตั้ง

**ต้องติดตั้ง Arduino-Pico 6.5.0 ด้วยหรือไม่**

- **คอมไพล์และสร้าง UF2** ได้โดยติดตั้งเฉพาะ Unknow Robot เมื่อเพิ่ม URL ทั้งสองแล้ว แพ็กเกจนี้รวม Core สำหรับ Space-RP ไว้แล้ว Boards Manager ใช้ดัชนีของ Earle Philhower เพื่อหาและติดตั้งเครื่องมือ 6 รายการโดยอัตโนมัติ
- **ตรวจหา UF2 Board ในเมนูพอร์ต** หากต้องการใช้ **Tools → Port → UF2 Board** แนะนำให้ติดตั้ง **Raspberry Pi Pico/RP2040/RP2350** ของ Earle Philhower เพิ่ม รุ่นที่ทดสอบคือ **6.5.0** ตัวตรวจหาไดรฟ์ UF2 อยู่ในแพ็กเกจนี้ อีกทางหนึ่งคือคัดลอกไฟล์ UF2 ลงไดรฟ์ของบอร์ดในโหมด BOOTSEL โดยตรง
- **สร้างแพ็กเกจจากซอร์ส** สคริปต์ `package.py --install` สำหรับผู้พัฒนาตรวจว่ามี Arduino-Pico ติดตั้งอยู่ก่อน ขั้นตอนติดตั้งผ่าน Boards Manager ด้านบนไม่ต้องรันสคริปต์นี้

รหัส `rp2040` ในชื่อแพ็กเกจใช้ร่วมกับ Arduino-Pico เพื่อความเข้ากันได้ของไลบรารี ดู [Arduino Platform Specification](https://docs.arduino.cc/arduino-cli/platform-specification/#notes-about-choosing-the-architecture-name) ค่าชิป `rp2350` และซีพียู `cortex-m33` อยู่ใน [boards.txt](platform/boards.txt)

## คู่มือ Space-RP

ไฟล์ UF2 ที่กล่าวถึงในคู่มืออยู่ในโฟลเดอร์ dist ของ[ชุดตัวอย่างและคู่มือ](https://github.com/unknowrobot/Unknow-Robot-Core/releases/download/v1.0.0/Unknow-Robot-Space-RP-1.0.0-kit.zip)

แพ็กเกจ **Space-RP 1.0.0** สำหรับ Arduino IDE 2 รองรับชิป RP2350A และใช้ [Arduino-Pico 6.5.0](https://github.com/earlephilhower/arduino-pico/releases/tag/6.5.0) ของ Earle Philhower เป็นฐาน

**ก่อนใช้สเก็ตช์รุ่นเดิม** ให้หารค่ากำลังขับที่ส่งให้ `Motor1()`, `Motor2()` และ `Motor()` ด้วย 10 เพื่อรักษากำลังเดิม เช่น เปลี่ยนจาก 200 เป็น 20 สำหรับกำลังขับ 20% ในรุ่นนี้ค่าเกิน 100 จะถูกจำกัดที่กำลังเต็ม 100% ส่วน `Move()` ใช้เปอร์เซ็นต์เหมือนเดิม

## เปิดตัวอย่างใน Arduino IDE

1. ถ้า IDE เปิดอยู่ตอนติดตั้ง ให้บันทึกงานแล้วปิดและเปิดแอปอีกครั้ง
2. เลือก **Tools → Board → Unknow Robot → Space-RP** ค่าเริ่มต้นคือ 150 MHz, 4 MB (no filesystem) และ Default (UF2)
3. เปิด **File → Examples → SpaceRP** ในหมวดของ Space-RP เลือกตัวอย่างแล้วกด Verify
4. หากต้องการลองบนบอร์ดจริง ให้เก็บซอร์สหรือไฟล์เฟิร์มแวร์เดิมไว้ก่อน การอัปโหลดจะแทนโปรแกรมเดิม

ทั้งหกตัวอย่างมีคำอธิบายภาษาไทยและวิธีทดลองในไฟล์ `.ino` ทุกตัวอย่างเริ่มด้วย `Blink(5, 50)` ไฟทั้งสองดวงกะพริบพร้อมกัน 5 ครั้ง ติดและดับอย่างละ 50 ms แล้วพักอีก 250 ms ก่อนเริ่มงาน สัญญาณนี้แสดงว่าโปรแกรมเริ่มทำงานหลังอัปโหลด เปิดเครื่อง หรือรีเซ็ต ตรวจผลการอัปโหลดครั้งล่าสุดได้จาก Arduino IDE

| ตัวอย่างของบอร์ด | สิ่งที่ทำ |
|---|---|
| [1_ButtonAndLED](platform/libraries/SpaceRP/examples/1_ButtonAndLED/1_ButtonAndLED.ino) | ตรวจไฟสองดวงและปุ่มกด พร้อมแสดงผลใน Serial Monitor |
| [2_WaitButton](platform/libraries/SpaceRP/examples/2_WaitButton/2_WaitButton.ino) | รอ OK แล้วรอ MODE ก่อนกะพริบไฟ 3 ครั้ง |
| [3_SelectProgram](platform/libraries/SpaceRP/examples/3_SelectProgram/3_SelectProgram.ino) | กด MODE เลือกเดินหน้า ถอยหลัง หรือหมุนอยู่กับที่ แล้วกด OK ให้ทำงาน 1 วินาทีแล้วหยุด |
| [4_MotorControl](platform/libraries/SpaceRP/examples/4_MotorControl/4_MotorControl.ino) | ยกล้อให้พ้นพื้น ปล่อยปุ่มไว้จนไฟติดค้างทั้งสองดวง กด OK ล้อทั้งคู่จะเดินหน้า 1 วินาที หยุดพักครึ่งวินาที ถอยหลัง 1 วินาทีแล้วหยุด |
| [5_ReadSensor16CH](platform/libraries/SpaceRP/examples/5_ReadSensor16CH/5_ReadSensor16CH.ino) | ต่อแผงเซนเซอร์ 16 ช่องผ่าน CD74HC4067 แล้วดูค่าดิบใน Serial Monitor |
| [6_BoardTestCode](platform/libraries/SpaceRP/examples/6_BoardTestCode/6_BoardTestCode.ino) | ตรวจไฟ ปุ่ม และมอเตอร์ จากนั้นแสดงค่าแสงทั้ง 16 ช่องต่อเนื่องใน Serial Monitor |

หมวด **Examples for Space-RP** มีเฉพาะ **SpaceRP** และหกตัวอย่างข้างต้น ส่วน **Built-in examples** และ **Examples from Custom Libraries** เป็นหมวดแยกของ IDE และยังแสดงตามปกติ

### ตรวจบอร์ดด้วย 6_BoardTestCode

เริ่มอ่านจากแท็บ `6_BoardTestCode.ino` ฟังก์ชัน `testBoard()` เรียงขั้นตอนตรวจไฟ ปุ่ม มอเตอร์ และเซนเซอร์ไว้ตามลำดับ ส่วน [BoardTest.h](platform/libraries/SpaceRP/examples/6_BoardTestCode/BoardTest.h) เก็บรายละเอียดของแต่ละขั้นไว้ ถ้าคัดลอกตัวอย่างนี้ไปใช้ ให้คัดลอกทั้งโฟลเดอร์เพื่อให้ได้ทั้งสองไฟล์

**ยกล้อให้พ้นพื้นก่อนเปิดเครื่อง** เปิด **File → Examples → SpaceRP → 6_BoardTestCode** แล้วอัปโหลดสเก็ตช์หรือใช้ `Space-RP-6_BoardTestCode.uf2` เปิด Serial Monitor ที่ **115200** แล้วส่ง `b` เพื่อตรวจตามลำดับ หรือ `f` เพื่อตรวจเฉพาะเซนเซอร์

ส่ง `b` แล้วกด Enter ครั้งเดียว จากนั้นทำตามข้อความใน Serial Monitor โดยสังเกตไฟและการหมุนของล้อได้เลย

1. ไฟซ้ายติด ตามด้วยไฟขวา จากนั้นไฟติดพร้อมกันแล้วดับทั้งคู่
2. กดแล้วปล่อย OK และ MODE ทีละปุ่มตามข้อความ มีเวลา 15 วินาทีต่อปุ่ม บอร์ดแสดง `PASS` หรือ `FAIL` ของแต่ละปุ่มทันที ถ้าปุ่มใดไม่ผ่าน โปรแกรมจะข้ามการหมุนล้อ
3. ยกล้อให้พ้นพื้น กดแล้วปล่อย OK อีกครั้งเพื่อเริ่ม หรือกด MODE เพื่อข้าม ล้อซ้ายเดินหน้า ล้อขวาเดินหน้า ทั้งคู่ถอยหลัง แล้วทั้งคู่เดินหน้า แต่ละช่วงใช้กำลังขับ 20% นาน 0.4 วินาที และเบรกก่อนช่วงถัดไป กด MODE ระหว่างทดสอบเพื่อหยุด
4. โปรแกรมแสดงค่าแสงดิบทั้ง 16 ช่องต่อเนื่องโดยอัตโนมัติ ช่วงค่า 0–1023 เช่น `F[0] = 102 | F[1] = 815 | ... | F[15] = 99` ลองเลื่อนแผงเหนือพื้นผิวต่าง ๆ เพื่อดูการเปลี่ยนแปลง

หากต้องการดูค่าแสงทันที ให้ส่ง `f` จากเมนูหลัก ล้อจะไม่หมุน ทั้งสองโหมดพัก 0.1 วินาทีระหว่างชุดข้อมูล ส่ง `s` แล้วกด Enter เพื่อหยุดแสดงค่าแสงและกลับเมนู ถ้าไม่ได้ต่อแผง ค่าที่แสดงอาจแกว่งได้

### เลือกโปรแกรมด้วย 3_SelectProgram

**ยกล้อให้พ้นพื้นก่อนทดลองครั้งแรก** เปิดสเก็ตช์ **3_SelectProgram** แล้วอัปโหลด หรือใช้ `Space-RP-3_SelectProgram.uf2` รอให้ไฟกะพริบตอนเริ่มต้นจบก่อน จากนั้นกดแล้วปล่อยปุ่ม MODE ทีละครั้ง ไฟจะติดค้างบอกโหมดทั้งตอนเลือกและตอนมอเตอร์ทำงาน

| กด MODE | ไฟแสดงโหมด | เมื่อกด OK |
|---|---|---|
| ยังไม่กด | ดับทั้งคู่ | รอให้เลือกโหมดก่อน |
| 1 ครั้ง | LED1 ซ้าย | `Program1()` เดินหน้า 1 วินาทีแล้วหยุด |
| 2 ครั้ง | LED2 ขวา | `Program2()` ถอยหลัง 1 วินาทีแล้วหยุด |
| 3 ครั้ง | ทั้งสองดวง | `Program3()` หมุนขวาอยู่กับที่ 1 วินาทีแล้วหยุด |
| 4 ครั้ง | LED1 ซ้าย | วนกลับมาใช้ `Program1()` |

ตัวอย่างเช่น กดแล้วปล่อย MODE สองครั้ง เมื่อไฟขวาติดค้าง ให้กด OK ล้อทั้งสองจะถอยหลังที่กำลังขับ 20% นาน 1 วินาที จากนั้น `MotorStop()` จะเบรกทั้งสองล้อ ไฟจะดับทั้งคู่และพร้อมให้เลือกใหม่

การกดค้างนับครั้งเดียว ถ้ากดสองปุ่มพร้อมกันให้ปล่อยทั้งคู่ก่อน ทั้งสามโหมดใช้กำลังขับ 20% ระหว่างที่ `Move()` ทำงาน โปรแกรมจะไม่อ่านปุ่มจนกว่าจะครบเวลา หากแก้ทิศทางหรือเวลาใน `Program1()`, `Program2()` หรือ `Program3()` ให้คงคำสั่ง `MotorStop()` หลัง `Move()` ไว้ด้วย

### ต่อแผงเซนเซอร์ด้วย 5_ReadSensor16CH

เปิด **File → Examples → SpaceRP → 5_ReadSensor16CH** ตัวอย่างนี้อ่านค่าดิบผ่าน [CD74HC4067 ของ TI](https://www.ti.com/lit/ds/symlink/cd74hc4067.pdf#page=5) ได้โดยไม่ต้องติดตั้งไลบรารี MUX เพิ่ม

ปิดไฟเลี้ยงก่อนต่อสาย ใช้แผงเซนเซอร์ที่รองรับ **3.3 V** และตรวจให้แน่ใจว่ากระแสที่แผงใช้ไม่เกินกำลังจ่ายของบอร์ด สัญญาณที่เข้า A3 ต้องอยู่ในช่วง 0–3.3 V ห้ามต่อสัญญาณ 5 V เข้าขานี้โดยตรง ดูข้อมูลขา ADC ใน [เอกสาร RP2350](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008373-DS-4-rp2350-datasheet.pdf#page=18)

| ขาแผงเซนเซอร์ | ต่อกับขาบน Space-RP |
|---|---|
| SIG หรือ COM | `A3` |
| S0 | `D24` |
| S1 | `D23` |
| S2 | `D22` |
| S3 | `D21` |
| VCC | `3.3V` |
| GND | `GND` |
| EN หรือ /E ถ้ามีและยังไม่ได้ต่อ | `GND` |

หากใช้โมดูล CD74HC4067 แยก ให้ต่อเอาต์พุตแอนะล็อกของเซนเซอร์เข้าที่ C0 ถึง C15 ตามลำดับ

1. อัปโหลด **5_ReadSensor16CH** หรือใช้ `Space-RP-5_ReadSensor16CH.uf2` แล้วเปิด Serial Monitor ที่ **115200**
2. แต่ละบรรทัดแสดงค่าดิบ 10 บิต ช่วง 0–1023 ครบ 16 ช่อง เช่น `F[0] = 102 | F[1] = 815 | ... | F[15] = 99` โดย `F[0]` ตรงกับ C0 และ `F[15]` ตรงกับ C15
3. เลื่อนแถบสีดำบนพื้นขาวผ่านเซนเซอร์ทีละตัวเพื่อเทียบตำแหน่งจริงกับหมายเลขช่อง ถ้าทุกช่องแสดงค่าเหมือนกัน ให้ตรวจสาย S0 ถึง S3 และ EN ถ้าค่าค้างที่ 0 หรือ 1023 ให้ตรวจ SIG, GND และไฟเลี้ยง

## เขียนสเก็ตช์ด้วย SPACE_RP.h

ไลบรารีมาพร้อมแพ็กเกจบอร์ดแล้ว ไม่ต้องติดตั้ง ZIP ซ้ำ เพียงเลือก Space-RP แล้วใส่ `#include <SPACE_RP.h>` ในสเก็ตช์ใหม่ โค้ดด้านล่างให้ปุ่มแต่ละปุ่มควบคุม LED โดยไม่ต้องรอ

```cpp
#include <SPACE_RP.h>

void setup() {
  Blink(5, 50);
  delay(250);
}

void loop() {
  if (OKPressed()) LED1_ON(); else LED1_OFF();
  if (ModePressed()) LED2_ON(); else LED2_OFF();
  delay(10);
}
```

เมื่อใช้ไลบรารี Arduino-Pico เรียก `initVariant()` ก่อน `setup()` โดยตั้งขา PWM และทิศทางมอเตอร์เป็น LOW ปิดไฟทั้งสองดวง และเปิด pull-up ของปุ่ม ไม่มีการรอปุ่มหรือ Serial Monitor ตอนเริ่ม และไม่ต้องเรียก `RobotInit()` หรือ `RobotSetup()` โค้ดเก่าที่ยังเรียก `RobotSetup()` ใช้ได้

ไลบรารีตั้ง `analogWriteResolution(8)` อัตโนมัติที่ความถี่เป้าหมาย 20 kHz หากเรียก `analogWrite()` โดยตรง ให้ใช้ค่า **0–255** ส่วนคำสั่งมอเตอร์ทุกตัวรับกำลังขับ **−100 ถึง 100** และจำกัดค่าแยกกันทีละล้อ เช่น `Motor1(20)` ใช้กำลังขับ 20% หรือ PWM 51 จาก 255 การอ่านเซนเซอร์ใช้ความละเอียด 10 บิต (0–1023)

| คำสั่ง | พฤติกรรม |
|---|---|
| `OKPressed()`, `ModePressed()` | อ่านปุ่มทันที คืน `true` เมื่อกด |
| `OK()`, `MODE()` | รอจนกดปุ่มและตรวจซ้ำหลัง 20 ms ถ้าต้องการให้หุ่นหยุดระหว่างรอ ให้สั่ง `MotorStop()` ก่อน |
| `LED1_ON()`, `LED1_OFF()`, `LED2_ON()`, `LED2_OFF()` | ควบคุมไฟซ้ายและขวาแยกกัน |
| `LED_ON()`, `LED_OFF()`, `Blink(3, 100)` | เปิดหรือปิดทั้งสองดวง หรือกะพริบ 3 ครั้ง ติดและดับอย่างละ 100 ms |
| `Motor1(20)`, `Motor2(-20)` | สั่งล้อซ้ายหรือขวาแยกกัน ค่าบวกเดินหน้า ค่าลบถอยหลัง ค่า 0 เบรก |
| `Motor(20, 20)` | สั่งสองล้อเดินหน้าพร้อมกันที่กำลังขับ 20% |
| `Move(20, 20, 250)` | รับกำลังขับซ้ายและขวา −100 ถึง 100% ตัวอย่างนี้เดินหน้า 20% แล้วรอ 250 ms ตั้งเวลาเป็น 0 เพื่อทำคำสั่งถัดไปทันที **มอเตอร์ยังหมุนต่อจนกว่าจะสั่งหยุดหรือเปลี่ยนกำลังขับ** |
| `MotorStop()` | เบรกสองล้อ แล้วหน่วง 5 ms |

ชื่อขาแบบสั้นคือ `OK_PIN`, `MODE_PIN`, `LED1`, `LED2`, `AIN1`, `AIN2`, `PWMA`, `BIN1`, `BIN2` และ `PWMB` ดู [รายการคำสั่ง](platform/libraries/SpaceRP/src/SPACE_RP.h) และ [โค้ดควบคุม](platform/libraries/SpaceRP/src/SPACE_RP.cpp)

ไลบรารีหลักจัดการปุ่ม ไฟ และมอเตอร์ โค้ดอ่านเซนเซอร์อยู่ในตัวอย่าง `5_ReadSensor16CH` และ `6_BoardTestCode` เท่านั้น ตัวอย่างอื่นจึงยังใช้ขา `A3` และ `D21` ถึง `D24` ได้ตามปกติ ชุดนี้ไม่มีคำสั่งคาลิเบรตหรือวิ่งตามเส้น อย่าใส่ทั้ง `"src/SPACE_RP.h"` เดิมกับ `<SPACE_RP.h>` ในไฟล์เดียวกัน

### อัปโหลด 1_ButtonAndLED ครั้งแรก

ถอดมอเตอร์หรือยกล้อให้พ้นพื้นก่อนเปิดไฟ เพราะโปรแกรมเดิมอาจเริ่มทำงานเมื่อเปิดเครื่อง ตัวอย่าง 1_ButtonAndLED ใช้เฉพาะปุ่มและไฟ LED

**ต้องใช้ไฟเลี้ยงบอร์ดแยก** ใช้แหล่งจ่ายเดิมที่ตรงกับบอร์ดและสาย USB-C ที่ส่งข้อมูลได้

1. ต่อสาย USB กับคอมพิวเตอร์ กด **BOOTSEL** ค้างไว้ เปิดไฟเลี้ยงบอร์ดแล้วปล่อยปุ่ม หากเปิดไฟอยู่แล้ว ให้กด **BOOTSEL** ค้าง กดแล้วปล่อย **RUN/Reset** จากนั้นปล่อย **BOOTSEL**
2. เมื่อเห็นไดรฟ์ UF2 เลือก **Tools → Port → UF2 Board** แล้วกด Upload หรือคัดลอก `Space-RP-1_ButtonAndLED.uf2` ลงไดรฟ์ของบอร์ด เลือกเพียงวิธีเดียว
3. หลังไฟทั้งสองดวงกะพริบพร้อมกัน 5 ครั้ง ไฟซ้าย (LED1) และไฟขวา (LED2) จะติดทีละดวง ดวงละ 0.5 วินาที จากนั้นกด OK เพื่อเปิดไฟซ้าย กด MODE เพื่อเปิดไฟขวา ปล่อยปุ่มแล้วไฟดับ
4. เลือกพอร์ต Serial ที่เพิ่งปรากฏ เปิด Serial Monitor ที่ 115200 จะเห็น `Unknow Robot | Space-RP | OK=0 MODE=0` ค่าของปุ่มที่กดจะเป็น 1

เวอร์ชันทดลองใช้ USB VID/PID จาก Generic RP2350 ของ Arduino-Pico และกำหนดชื่อผลิตภัณฑ์เป็น Space-RP รหัสนี้ใช้ร่วมกับบอร์ดอื่นได้ หาก IDE เลือกรุ่นให้อัตโนมัติ ให้เลือก Space-RP ด้วยตนเอง ก่อนผลิตเพื่อจำหน่ายควรใช้ VID/PID ที่ได้รับอนุญาตสำหรับผลิตภัณฑ์

## ขาและอุปกรณ์

เมื่อใช้ `#include <SPACE_RP.h>` เรียกขาและอุปกรณ์ตามตารางด้านล่างได้เลย ดูรายชื่อขาทั้ง 30 GPIO ใน [Space-RP-pinout.csv](Space-RP-pinout.csv)

| อุปกรณ์ | ชื่อที่ใช้ในโปรแกรม | GPIO |
|---|---|---|
| ไฟซ้าย | `LED1` หรือ `LED_BUILTIN` | 17 |
| ไฟขวา | `LED2` | 18 |
| ปุ่ม OK | `OK_PIN` | 7 |
| ปุ่ม MODE | `MODE_PIN` | 6 |
| มอเตอร์ซ้าย | `Motor1()` ใช้ `AIN1`, `AIN2`, `PWMA` | 8 / 9 / 10 |
| มอเตอร์ขวา | `Motor2()` ใช้ `BIN1`, `BIN2`, `PWMB` | 11 / 12 / 13 |
| ขาแอนะล็อก | `A0`, `A1`, `A2`, `A3` | 26 / 27 / 28 / 29 |
| ขาดิจิทัล | `D21`, `D22`, `D23`, `D24` | 21 / 22 / 23 / 24 |

### ขาเริ่มต้นสำหรับการสื่อสาร

| บัส | สัญญาณตามลำดับ | ขาบน Space-RP |
|---|---|---|
| Wire | SDA / SCL | `A2` / `A3` |
| Wire1 | SDA / SCL | `D22` / `D23` |
| Serial1 | TX / RX | `A2` / `A3` |
| Serial2 | TX / RX | `A0` / `A1` |
| SPI1 | MISO / SS / SCK / MOSI | `D24` / `A3` / `A0` / `A1` |

`Wire` และ `Serial1` ใช้ขา `A2` กับ `A3` ร่วมกัน จึงควรเลือกใช้ทีละอย่าง หากต่ออุปกรณ์ SPI ภายนอก ให้ใช้ `SPI1` ตามตาราง ดูค่าเริ่มต้นทั้งหมดใน [pins_arduino.h](platform/variants/space_rp/pins_arduino.h)

## สำหรับผู้พัฒนาที่ต้องการสร้างแพ็กเกจจากซอร์ส

ใช้ [URL ต้นแบบของ Arduino-Pico](https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json) ใน Additional Boards Manager URLs และติดตั้ง **Raspberry Pi Pico/RP2040/RP2350** ของ Earle Philhower เวอร์ชัน 6.5.0 ก่อน ทดสอบกับ Arduino CLI 1.5.1 ให้เก็บแพ็กเกจนี้ไว้เพื่อใช้เครื่องมือคอมไพล์และระบบตรวจจับ UF2 ร่วมกัน ดู [วิธีติดตั้ง Arduino-Pico](https://arduino-pico.readthedocs.io/en/latest/install.html)

สคริปต์สร้างแพ็กเกจใช้สำเนา Core และไลบรารีจาก ZIP ต้นฉบับโดยตัดตัวอย่างของ Pico ออกเฉพาะในสำเนา หากแคชต้นฉบับถูกล้าง ให้ระบุตำแหน่งของ [rp2040-6.5.0.zip](https://github.com/earlephilhower/arduino-pico/releases/download/6.5.0/rp2040-6.5.0.zip) ด้วย `--pico-archive /path/to/rp2040-6.5.0.zip` สคริปต์ตรวจ SHA-256 ก่อนใช้งาน

จากโฟลเดอร์ที่มีไฟล์นี้ รันคำสั่งต่อไปนี้ด้วย Python 3

```sh
python3 package.py --install
```

สคริปต์ใช้ Arduino CLI ที่มากับ Arduino IDE บน macOS หรือ `arduino-cli` ใน PATH โดยอ่านโปรไฟล์ `~/.arduinoIDE/arduino-cli.yaml` ระบุโปรไฟล์อื่นด้วย `--config` ได้ ระบบจะเพิ่มดัชนีท้องถิ่นในโฟลเดอร์ข้อมูล Arduino ที่ `UnknowRobot/package_unknowrobot_index.json` และวาง ZIP ในแคชก่อนติดตั้ง CLI 1.5.1 อ่านดัชนีแบบ `file://` ได้ แต่ดาวน์โหลด ZIP จาก URL แบบนี้เองไม่ได้ หากล้างแคชแล้วต้องการติดตั้งอีกครั้ง ให้ใช้สคริปต์นี้

ชื่อเป้าหมายสำหรับ CLI คือ `unknowrobot:rp2040:space_rp` คำว่า `rp2040` ในชื่อนี้เป็นรหัสสถาปัตยกรรมของ Arduino-Pico ส่วนชิปเป้าหมายคือ RP2350A โหมด Arm Cortex-M33 ไฟล์ UF2 ใช้ family `rp2350-arm-s`

แพ็กเกจนี้รวม Ethernet 2.0.2, Firmata 2.5.9, LiquidCrystal 1.0.7, Stepper 1.1.3 และ TFT 1.0.6 โดยเว้นตัวอย่างไว้เฉพาะในสำเนาของ Space-RP ตัวอย่างของบอร์ดอื่นยังอยู่ครบ สคริปต์อ่าน ZIP ต้นฉบับของทั้งห้ารุ่นใน `Arduino15/staging/libraries` และตรวจ SHA-256 ก่อนสร้างแพ็กเกจ หากเก็บไว้ที่อื่นให้ระบุโฟลเดอร์ด้วย `--library-cache`

### สร้างไฟล์สำหรับ Release

ดาวน์โหลด ZIP ทั้งห้าและ Arduino-Pico จาก [รายการส่วนประกอบ](THIRD_PARTY.md) ก่อนสร้างแพ็กเกจ ระบุโฟลเดอร์ ZIP ด้วย `--library-cache` และไฟล์ Core ด้วย `--pico-archive` เมื่อไม่ได้ใช้แคชของ Arduino IDE บน macOS

```sh
python3 package.py --pico-archive /path/to/rp2040-6.5.0.zip --library-cache /path/to/libraries --base-url "https://github.com/unknowrobot/Unknow-Robot-Core/releases/download/v1.0.0"
```

ตรวจรุ่นและ checksum ของ ZIP ใน JSON แล้วแนบไฟล์ทั้งสองจาก dist กับ Release ของแท็กเดียวกัน เก็บชื่อ `package_unknowrobot_index.json` สำหรับ URL ถาวร ดู [ข้อกำหนดของ Arduino](https://docs.arduino.cc/arduino-cli/package_index_json-specification/) และ [วิธีเชื่อมไปยัง Release ล่าสุด](https://docs.github.com/en/repositories/releasing-projects-on-github/linking-to-releases)

ก่อนออกรุ่นใหม่ให้แก้ platform/platform.txt และ platform/libraries/SpaceRP/library.properties ให้ตรงกัน อัปเดตรายการบอร์ดใน package.py เมื่อเพิ่มบอร์ด และใช้แท็กใหม่กับ ZIP ของรุ่นนั้น
