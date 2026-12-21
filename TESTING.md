# การตรวจสอบ Space-RP รุ่น 1.0.0

ทดสอบซอฟต์แวร์บน macOS ด้วย Arduino CLI 1.5.1 และบอร์ดเป้าหมาย `unknowrobot:rp2040:space_rp` ในโหมด Arm Cortex-M33

| การตรวจ | ผล |
|---|---|
| ตรวจ SHA-256 ขนาดและ CRC ของ ZIP | ผ่าน ค่าตรงกับดัชนีและสำเนาที่ติดตั้ง |
| ติดตั้งจาก GitHub โดยมี Arduino-Pico 6.5.0 | ผ่าน โปรไฟล์แยกไม่มี Space-RP หรือ ZIP บอร์ดในแคช ดาวน์โหลด JSON และ ZIP ผ่าน URL สาธารณะ ได้ไฟล์ตรงกับต้นฉบับ |
| ติดตั้งเฉพาะ Unknow Robot จากดัชนีทั้งสอง | ผ่าน โปรไฟล์ที่เริ่มต้นโดยไม่มีแพลตฟอร์ม ใช้ไฟล์ดาวน์โหลดที่ตรวจ checksum แล้วจากแคช ระบบติดตั้งเครื่องมือทั้ง 6 รายการโดยอัตโนมัติ |
| เทียบผลการคอมไพล์ทั้งสองโปรไฟล์ | ไฟล์ UF2 ของตัวอย่างทั้ง 6 คู่ตรงกันทุกไบต์ |
| ตรวจการเริ่มระบบค้นหาพอร์ตของ Arduino-Pico | บันทึกจาก CLI แสดงว่า discovery=rp2040 เริ่มทำงานเฉพาะโปรไฟล์ที่ติดตั้ง Arduino-Pico 6.5.0 |
| คอมไพล์ทั้ง 6 ตัวอย่างที่ 150 MHz, 4 MB, Default (UF2) | ผ่านทั้ง 6 โดยไม่มีคำเตือน |
| คอมไพล์ 6_BoardTestCode ซ้ำในโปรไฟล์แยก | ผ่าน |
| คอมไพล์ 4_MotorControl ที่ 125 MHz, LittleFS 1 MB และ Picotool | ผ่าน มีคำเตือนจาก Arduino-Pico ที่ USB.cpp เรื่องฟิลด์ name และ deinit ใน usbd_class_driver_t |
| ทดสอบจำลองใน tests/ ด้วย C++17 และ UndefinedBehaviorSanitizer | ผ่านทั้ง 5 ชุด ตรวจปุ่ม ไฟ การเลือกโหมด การเบรก PWM และการอ่านค่าแสง 16 ช่อง |
| รายการเมนูและไฟกะพริบเริ่มต้น | ผ่าน มีตัวอย่างเฉพาะบอร์ด 6 รายการ ทุกตัวเริ่มด้วย Blink(5, 50) |

## ตรวจซ้ำจากซอร์ส

เลือกโปรไฟล์ที่ติดตั้ง Arduino-Pico 6.5.0 และ Unknow Robot 1.0.0 แล้ว รันจากโฟลเดอร์หลักของคลัง คำสั่งต่อไปนี้ใช้ Bash หรือ Zsh สคริปต์ examples.py ใช้โปรไฟล์ Arduino IDE 2

```sh
set -e
python3 tests/startup.py
python3 tests/examples.py
for sketch in platform/libraries/SpaceRP/examples/*/; do
  arduino-cli --config-file "$HOME/.arduinoIDE/arduino-cli.yaml" compile --warnings all --fqbn unknowrobot:rp2040:space_rp "$sketch"
done
```

เมื่อต้องการรันชุดทดสอบจำลอง ให้ใช้คอมไพเลอร์ C++17 และกำหนดที่อยู่ของโฟลเดอร์ variants ของ Arduino-Pico ตามเครื่อง ตัวอย่างบน macOS

```sh
set -e
variants="$HOME/Library/Arduino15/packages/rp2040/hardware/rp2040/6.5.0/variants"
lib=platform/libraries/SpaceRP/src
out=$(mktemp -d)
for test in basic_examples board_test_code controls mode_select sensor16ch; do
  c++ -std=c++17 -Wall -Wextra -Werror -fsanitize=undefined -Itests -I"$lib" -Iplatform/variants/space_rp -I"$variants" "tests/$test.cpp" "$lib/SPACE_RP.cpp" -o "$out/$test"
  "$out/$test"
done
```

## ส่วนที่ยังไม่ได้ทดสอบ

- การอัปเดตข้ามรุ่นผ่าน URL สาธารณะ รวมถึงการติดตั้งบน Windows และ Linux
- การอัปโหลด UF2 และ Picotool ผ่าน USB บนบอร์ดจริง
- ก่อนทดลองบนบอร์ด ให้เก็บเฟิร์มแวร์เดิม ยกล้อทั้งสองให้พ้นพื้น ปล่อยปุ่มทั้งคู่ แล้วตรวจ LED และปุ่มด้วยตัวอย่าง 1 และ 2
- ตรวจทิศล้อ การเบรกเมื่อจบโปรแกรม และการเปลี่ยนโหมดด้วยตัวอย่าง 3 และ 4 จากนั้นตรวจการหยุดด้วย MODE ในตัวอย่าง 6
- ตรวจค่าแสง F[0] ถึง F[15] กับเซนเซอร์จริงในตัวอย่าง 5 และ 6
