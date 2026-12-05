# BLOOD ISLAND

เกม **First-Person Shooter / Open World** สำหรับ **Sony PlayStation 2** แบบ PS2 Native
เขียนด้วย C ผ่าน **PS2SDK** (ไม่ใช่เกม PC ที่จำลองกราฟิก PS2)

โปรเจกต์นี้สร้างเนื้อเรื่อง ตัวละคร แผนที่ โมเดล เสียง และระบบทั้งหมดขึ้นใหม่
ไม่มีการคัดลอกทรัพย์สินทางปัญญาของเกมอื่น

---

## 1. สถานะปัจจุบัน — MILESTONE 2: FPS FOUNDATION

ทำเสร็จเฉพาะ Milestone 2 ตามแผนพัฒนา (ยังไม่เริ่ม Milestone 3)

| รายการ | สถานะ |
| --- | --- |
| ตรวจสอบ/ติดตั้ง PS2SDK (EE gcc 15.2.0) | ✅ ทำงานจริงในเครื่องที่ build |
| โครงสร้างโปรเจกต์แยกโมดูล | ✅ |
| Makefile มาตรฐาน PS2SDK | ✅ |
| สร้าง ELF พื้นฐาน | ✅ `blood-island.elf` |
| หน้าจอ Foundation (GS + DMA + VSync) | ✅ build ผ่าน |
| อ่าน DualShock 2 (libpad) | ✅ build ผ่าน |
| ฟอนต์ bitmap 5x7 + HUD ในเกม | ✅ build ผ่าน |
| GitHub Actions build ELF + ISO | ✅ workflow พร้อม |
| ทดสอบภาพบน PCSX2 | ❌ ยังไม่ได้ทดสอบ (เครื่อง build ไม่มี BIOS/จอ) |
| ทดสอบบนเครื่อง PS2 จริง | ❌ ยังไม่ได้ทดสอบ |

สิ่งที่ ELF รุ่นนี้ทำเมื่อรัน: บูตระบบ, โหลดไดรเวอร์แพด (`XSIO2MAN`/`XPIO2MAN` fallback),
ตั้งค่า GS 640x448 PSM32, เปิด DMA ช่อง GIF, วาดหน้าจอ Foundation
(หัวเรื่อง, SYSTEM CHECK, MILESTONE 2 TASKS, CONTROLLER, FRAME/FPS)
และวนลูปพร้อม VSync ทุกเฟรม

---

## 2. โครงสร้างโปรเจกต์

```
BLOOD-ISLAND/
├── Makefile                  # build หลัก (ELF / ISO / prototype)
├── README.md
├── include/
│   └── blood_island.h        # ชื่อเกม เวอร์ชัน ขนาดจอ region id
├── src/
│   ├── core/
│   │   ├── main.c            # entry point + game loop
│   │   ├── bi_boot.c/.h      # SifInitRpc, SifLoadModule (SIO2MAN/PADMAN)
│   │   ├── bi_gfx.c/.h       # GS, framebuffer, DMA packet, rect/text
│   │   ├── bi_font.c/.h      # ฟอนต์ 5x7 ในตัว (ไม่ต้องโหลดไฟล์)
│   │   ├── bi_input.c/.h     # DualShock 2 (libpad), deadzone, ปุ่ม
│   │   └── bi_time.c/.h      # cpu_ticks -> เวลา/FPS
│   ├── ui/
│   │   └── bi_ui.c/.h        # หน้าจอ Foundation / HUD
│   ├── player/ camera/ combat/ weapons/ survival/ stealth/
│   ├── ai/ outposts/ vehicles/ world/ missions/ cinematics/
│   └── tutorial/ radio/ save/        # โฟลเดอร์เปล่า เตรียมไว้ตาม Milestone
├── assets/                   # โฟลเดอร์เก็บ asset (ยังว่าง)
├── tools/
│   ├── check_sdk.sh          # ตรวจ PS2SDK/compiler
│   ├── make_iso.sh           # สร้าง ISO (xorriso/genisoimage/mkisofs/pycdlib)
│   └── mkisofs_pycdlib.py    # ตัวเขียน ISO สำรอง (ใช้ได้บน Termux)
├── prototype/
│   ├── main.c                # โปรโตไทป์ 3D เก่า (เก็บไว้ ไม่ได้ build ปกติ)
│   └── README.md
└── .github/workflows/build.yml
```

> `prototype/main.c` คือโค้ดทดลอง 3 มิติเดิมของรีโป (ภูเขา/เส้นทาง/สตามินา)
> เก็บไว้เพื่อยกโค้ด terrain + camera เข้า `src/world/` และ `src/camera/` ใน Milestone 2
> build แยกได้ด้วย `make prototype`

---

## 3. การติดตั้ง SDK

### 3.1 ใช้ prebuilt toolchain (เร็วสุด, Linux/macOS)

```sh
export PS2DEV=$HOME/ps2dev
mkdir -p $PS2DEV

# Linux x86_64 (Ubuntu 24.04)
curl -L -o /tmp/ps2dev.tar.gz \
  https://github.com/ps2dev/ps2dev/releases/download/latest/ps2dev-ubuntu-latest.tar.gz
tar -xf /tmp/ps2dev.tar.gz --strip-components 1 -C $PS2DEV

export PS2SDK=$PS2DEV/ps2sdk
export GSKIT=$PS2DEV/gsKit
export PATH=$PS2DEV/ee/bin:$PS2DEV/bin:$PS2DEV/iop/bin:$PATH
```

### 3.2 ใช้ Docker (ไม่ต้องติดตั้งอะไรในเครื่อง)

```sh
docker run -it --rm -v "$PWD:/src" -w /src ps2dev/ps2dev:latest sh
# ใน container:
apk add make
make
```

### 3.3 ตรวจสอบว่าใช้ได้

```sh
make check-sdk
# ต้องเห็น: PS2SDK : ... / Compiler : ... 15.2.0 / OK
```

ถ้าไม่ผ่าน สคริปต์จะบอกว่าขาดอะไรและต้อง export ตัวแปรไหน

---

## 4. การ Build

```sh
make            # -> blood-island.elf
make clean      # ลบ .o และ ELF
make iso        # -> build/blood-island.iso (ต้องมี make ก่อน)
make prototype  # -> build/island-prototype.elf (โค้ดเก่า)
```

ELF ที่ได้เป็น ELF32 MIPS 5900 (EE) ตามมาตรฐาน PS2SDK
ตรวจสอบได้ด้วย:

```sh
mips64r5900el-ps2-elf-readelf -h blood-island.elf
```

### ไฟล์ที่ใช้ build (แก้ที่นี่)

| ต้องการแก้อะไร | ไฟล์ |
| --- | --- |
| เพิ่ม/ลดไฟล์ที่ compile | `Makefile` → ตัวแปร `EE_OBJS` |
| เพิ่ม include path | `Makefile` → `EE_INCS` |
| เพิ่ม library | `Makefile` → `EE_LIBS` |
| ข้อความ/ค่าคงที่ทั้งเกม | `include/blood_island.h` |
| หน้าจอ/HUD | `src/ui/bi_ui.c` |
| ลูปเกม | `src/core/main.c` |
| ฟอนต์ | `src/core/bi_font.c` |

---

## 5. การสร้าง ISO

```sh
make iso
```

สคริปต์ `tools/make_iso.sh` จะ:

1. คัดลอก `blood-island.elf` เป็น `BLOODISL.ELF` (ชื่อ 8.3 ตามข้อกำหนด ISO 9660 level 1)
2. สร้าง `SYSTEM.CNF` (CRLF):
   ```
   BOOT2 = cdrom0:\BLOODISL.ELF;1
   VER = 1.00
   VMODE = NTSC
   ```
3. เรียก `xorriso` → `genisoimage` → `mkisofs` → `pycdlib` (ตามลำดับที่มีในเครื่อง)

ถ้าเครื่องไม่มีเครื่องมือพวกนี้: `pip install pycdlib` แล้วรัน `make iso` อีกครั้ง
(ทางนี้ใช้ได้บน Android/Termux ด้วย)

---

## 6. การทดสอบบน PCSX2

### เตรียม

1. ติดตั้ง PCSX2 (แนะนำรุ่น stable ล่าสุด) และตั้งค่า **BIOS** ของเครื่องจริงที่คุณมีสิทธิ์ใช้
2. Build โปรเจกต์: `make` แล้ว `make iso` (หรือดาวน์โหลด artifact จาก GitHub Actions)
3. ได้ไฟล์ `build/blood-island.iso` (หรือ `blood-island.elf`)

### รัน

1. เปิด PCSX2 → `System > Boot ISO` → เลือก `build/blood-island.iso`
   (หรือ `Debug > Run ELF` → เลือก `blood-island.elf`)
2. ดู log ใน `View > Log` ควรเห็น:
   ```
   BLOOD ISLAND 0.1.0 - MILESTONE 8: OPTIMIZATION
   gfx: 640x448 GS_PSM_32, z-buffer enabled, packet 32768 qwords
   ```
3. ถ้าจอขึ้น terrain + crosshair + HUD = ผ่าน rendering พื้นฐาน

### สิ่งที่ต้องตรวจ (checklist)

- [ ] Terrain แสดงเป็น mesh 3D (ไม่ใช่หน้าจอว่าง/ดำ)
- [ ] หมุนกล้อง (Analog ขวา) ทำให้ภาพเปลี่ยนและ z-order ถูกต้อง (ไม่มี triangle ทะลุผิด)
- [ ] เดิน (Analog ซ้าย) ตามพื้น terrain และไม่ตกผ่านพื้น
- [ ] กระโดด (X) และ gravity ทำงาน
- [ ] ยิง (R2) สร้าง bullet และ muzzle flash ที่ crosshair
- [ ] ศัตรู (สี่เหลี่ยมแดง) เคลื่อนที่/ไล่ผู้เล่นเมื่อเข้าใกล้
- [ ] NPC (สี่เหลี่ยมน้ำเงิน) แสดงและเดินวน
- [ ] ต้นไม้/อาคาร/หิน แสดงบน terrain
- [ ] HUD: HP, AMMO, POS, STA, ENEMIES, BULLETS อัปเดต
- [ ] ไม่มี crash/hang หลังเล่น 1–2 นาที

### การควบคุม (PCSX2)

| ปุ่ม | การทำงาน |
| --- | --- |
| Analog ซ้าย | เคลื่อนที่ |
| Analog ขวา | หมุนกล้อง (yaw/pitch) |
| R2 | ยิง (edge-trigger) |
| Square | รีโหลด |
| L1 | หมอบ |
| R1 | วิ่ง (ถ้ามี stamina) |
| X | กระโดด |

### ปัญหาที่อาจพบและวิธีแก้

- **หน้าจอดำ/ไม่มีภาพ**: ตรวจ z-buffer clear ใน `src/core/bi_gfx.c` และ GS plugin settings (hardware renderer)
- **แพดไม่ตอบสนอง**: ตรวจ BIOS และการโหลด `XSIO2MAN`/`XPIO2MAN` ใน log
- **FPS ต่ำ**: ลดจำนวน triangle หรือปิด VSync ใน PCSX2 ชั่วคราวเพื่อวัด
- **ภาพกระตุก**: ตรวจ `graph_wait_vsync()` และ DMA packet size

### ทดสอบบนเครื่อง PS2 จริง

- ใช้ FMCB/OPL/HDD Loader หรือแฟลช ELF ผ่าน `ps2client`
- ถ้าใช้แผ่น: เขียน ISO ด้วยโปรแกรมเขียนแผ่นทั่วไป (ยังไม่ได้ยืนยันการบูตจากแผ่น)

---

## 7. ผลทดสอบจริง (รอบพัฒนา Milestone 1)

| การทดสอบ | ผล |
| --- | --- |
| `make check-sdk` | ผ่าน — PS2SDK + `mips64r5900el-ps2-elf-gcc (GCC) 15.2.0` |
| `make` | ผ่าน ไม่มี warning/error (ใช้ `-Wall -Wextra`) |
| ELF header | ELF32, little endian, EXEC, MIPS 5900, entry `0x101150` |
| ขนาด ELF | text 178,116 / data 6,128 / bss 27,680 ไบต์ (ไฟล์จริง ~1.5 MB รวม debug) |
| `make iso` | ผ่าน — `build/blood-island.iso` 1.6 MB |
| ตรวจเนื้อ ISO | มี `BLOODISL.ELF;1` และ `SYSTEM.CNF;1` (BOOT2 ถูกต้อง, CRLF) |
| `make prototype` | ผ่าน — โค้ด 3D เดิมยัง build ได้ |
| รันบน PCSX2 | **ยังไม่ได้ทดสอบ** — สภาพแวดล้อม build ไม่มี BIOS และไม่มีจอภาพ |
| รันบนเครื่อง PS2 จริง | **ยังไม่ได้ทดสอบ** |

> รายงานนี้ไม่ถือว่าผ่านการทดสอบภาพ/การเล่น จนกว่าจะรันบน PCSX2 หรือเครื่องจริง

---

## 8. ปัญหาที่ยังเหลือ (Known issues)

1. **ยังไม่ยืนยันภาพบนจอ** — โค้ดวาดจอ build ผ่านและลำดับ GS ถูกต้องตาม API ของ PS2SDK
   แต่ยังไม่ได้เห็นผลจริง ต้องรันบน PCSX2/เครื่องจริงก่อนสรุป
2. **ค่า FPS อ้างอิง `cpu_ticks()`** — สมมติว่า COP0 counter เดินที่ EE core clock 294.912 MHz
   (`BI_EE_CLOCK_HZ` ใน `src/core/bi_time.h`) ต้องเทียบค่าจริงใน Milestone 2
3. **ISO ยังไม่ทดสอบการบูตจากแผ่น** — โครงสร้าง ISO 9660 ถูกต้อง แต่การบูตแผ่นจริงด้วย
   mechacon ต้องทดสอบกับเครื่องจริง
4. `include/blood_island.h` ยังไม่มีระบบ asset/streaming (จะเป็นของ Milestone 6)

---

## 9. ขั้นตอนถัดไป — MILESTONE 2: FPS FOUNDATION

1. `src/camera/` — first-person camera (yaw/pitch จาก Analog ขวา, clamp)
2. `src/player/` — เดิน/วิ่ง/หมอบ/กระโดด + sprint stamina
3. Collision กับ terrain (ยกโค้ด `terrain_height()` จาก `prototype/main.c` มาใช้)
4. เปิด z-buffer จริง (ตอนนี้ `bi_gfx` จอง VRAM ไว้แล้วแต่ยัง `DRAW_DISABLE`)
5. HUD จริง: Health / Ammo / Stamina / Minimap
6. ทดสอบบน PCSX2 ทุกครั้งก่อนขึ้น Milestone 3

---

## 10. ทำงานผ่านมือถือ Android + GitHub Actions

ไม่ต้องใช้ Windows หรือ Visual Studio

### ขั้นตอนแก้โค้ด

1. เปิด GitHub → repo → ไฟล์ที่ต้องการ (เช่น `src/ui/bi_ui.c`)
2. กดไอคอนดินสอ → แก้ → `Commit changes` เข้า branch `main`
3. ไปที่แท็บ **Actions** → workflow **PS2 Build** จะรันเอง
4. รอจนขึ้นเครื่องหมายถูก → เลือก run ล่าสุด → ดาวน์โหลด:
   - `blood-island-elf` (ไฟล์ ELF)
   - `blood-island-iso` (ไฟล์ ISO)

### ขั้นตอนรันบน PCSX2 บน Android

1. ติดตั้ง PCSX2/AetherSX2 ที่รองรับ ISO
2. ดาวน์โหลด artifact `blood-island-iso` จาก GitHub Actions แล้วแตกไฟล์ `.zip`
3. เปิด ISO ในโปรแกรม (ต้องตั้ง BIOS ก่อน)

### ถ้า build fail

ดู log ใน Actions → job `Build PS2 ELF` → step `Build`
บรรทัดแรกที่ขึ้น `error:` คือจุดที่ต้องแก้ (ปกติมาจากไฟล์ที่เพิ่งแก้)

---

## 11. การควบคุม (DualShock 2)

| ปุ่ม | การทำงาน |
| --- | --- |
| Analog ซ้าย | เคลื่อนที่ |
| Analog ขวา | หมุนกล้อง |
| R2 | ยิง (edge-trigger) |
| Square | รีโหลด |
| L1 | หมอบ |
| R1 | วิ่ง (ถ้ามี stamina) |
| X | กระโดด / ยืนยัน |
| Circle | (สำรอง) |
| Triangle | (สำรอง) |
| L2 | (สำรอง) |
| Start | Pause |
| Select | Tactical Equipment |

หน้าจอ Milestone 1 แสดงค่าปุ่มและค่า analog แบบเรียลไทม์เพื่อทดสอบแพด

---

## 12. ลิขสิทธิ์และที่มา

- โค้ดทั้งหมดใน `src/`, `include/`, `tools/` เขียนขึ้นใหม่สำหรับโปรเจกต์นี้
- ใช้ **PS2SDK** (Academic Free License 2.0) และเครื่องมือ GNU
- ไม่มี asset, เนื้อเรื่อง, ชื่อตัวละคร หรือแผนที่จากเกมเชิงพาณิชย์ใด ๆ
- `QUAKE2_PS2_ENGINE_RESEARCH.md` เป็นบันทึกการศึกษาสถาปัตยกรรมเท่านั้น
  ไม่มีโค้ด GPL ถูกนำเข้ามาในโปรเจกต์
