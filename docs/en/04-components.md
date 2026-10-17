# 4. Components

[← Back](../../README.md)

## Bill of materials

| | |
|---|---|
| ![TP4056 USB-C with protection](../../images/03_komponentit_ja_tilaus/24_tp4056_usbc_suojapiiri.png) | ![LP752030 battery](../../images/03_komponentit_ja_tilaus/25_akku_LP752030_300mAh.png) |
| *TP4056 module (USB-C, protection)* | *LP752030 battery, 300 mAh* |


| Qty | Part | Ref | Note |
|---|---|---|---|
| 1 | ESP32-C3 Super Mini (base version, not Plus) | J1, J2 | 22.5 × 18 mm, row spacing 15.24 mm |
| 1 | GY-521 MPU6050 module | J3 | about 20.5 × 15.5 mm, mounting holes Ø 3 mm |
| 1 | 0.96" OLED SSD1306, I2C, 4-pin | J4 | check pin order |
| 1 | TP4056 MNK-401, USB-C, protection (DW01A + 8205A) | J5 | about 17.4 × 28 mm; R_PROG replaced |
| 1 | LiPo LP752030, 300 mAh, with protection | J6 | about 30 × 20 × 7.5 mm |
| 1 | active piezo buzzer Bestar BPT-14X | BZ1 | Ø 13.8 mm, height 7.5 mm, lead spacing 7.5–7.6 mm |
| 1 | 6 × 6 mm push button, 4 legs | SW1 | |
| 1 | 1N5817 Schottky diode | D1 | |
| 3 | 100 kΩ resistor, 1/4 W | R1, R2, R3 | |
| 1 | 5.1 kΩ resistor | TP4056 R_PROG | replaces the module's 1.2 kΩ resistor (marking "122") |
| 1 | male pin header 2.54 mm, 1 × 40 | | modules + 6 single pins for the TP4056 |
| 2 | M3 × 10 screw and nut, nylon | | IMU mounting |
| 7 | M2 × 10 screw and nut | | OLED and board mounting |
| – | spacers about 2.5 mm | | 3D-printed (OLED M2, IMU M3) |

Parts were selected from PS Elektroniikka's range, and the battery was ordered elsewhere. A drone battery was rejected because it has no protection circuit. The battery wires are cut one at a time so they can't short each other.

**R_PROG replacement:** the resistor that sets the charging current is connected to the TP4056 chip's PROG pin (pin 2). Check the 5.1 kΩ value with a multimeter before soldering. SMD size 0603 or 0805, but a through-hole resistor also works.

For comparison, the bill of materials of the rejected PCBWay option is kept in [`hardware/bom/archive/BOM_PCBWay_Community.csv`](../../hardware/bom/archive/BOM_PCBWay_Community.csv).

## Measurements of the physical parts

Footprints were first made from product page dimensions. After the parts arrived, the dimensions were checked:

- [x] **TP4056 MNK-401:** pad order (OUT−, B−, B+, OUT+), pad positions from a photo and a ruler, USB-end support pads, and a paper test. Pad positions were corrected.
- [x] **IMU:** mounting hole centre distance about 15 mm, about 12.5 mm from the header-side edge, holes about Ø 3 mm (M3).
- [x] **Buzzer:** height 7.5 mm. KiCad's 3D model (12 × 9.5 mm) doesn't match the real part.
- [x] **Fit test with rev A:** all parts fit their holes.
- [ ] **OLED:** pin order (GND-VCC or VCC-GND) from the module markings
- [ ] **PCB blank thickness** (assumed 1.6 mm)
- [ ] **Battery:** outline and wire colours
- [ ] **Button** internal connection with a multimeter: same-numbered legs 0 Ω
