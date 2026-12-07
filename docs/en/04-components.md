# 4. Components

[← Back](../../README.md)

## Bill of materials (prototype, design v2)

### Electronics

| Qty | Part | Ref | Note |
|---|---|---|---|
| 1 | Seeed Studio XIAO ESP32-C6 | J1, J2 | 21 × 17.8 mm, built-in LiPo charger (about 120 mA), USB-C |
| 1 | GY-521 MPU6050 module | J3 | MPU6050-compatible clone (WHO_AM_I 0x72), mounted upside down, mounting holes Ø 3 mm |
| 1 | 0.96" OLED SSD1306, I2C, 4-pin | J4 | address 0x3C |
| 1 | LiPo Cellevia LP752030, 300 mAh, with protection | J6 | 7.5 × 20 × 30 mm, wires soldered directly to the board |
| 1 | active piezo buzzer Bestar BPT-14X | BZ1 | Ø 13.8 mm, height 7.5 mm, lead spacing 7.5–7.6 mm |
| 1 | 6 × 6 mm push button, 4 legs | SW1 | |
| 3 | 100 kΩ resistor, 1/4 W, axial | R1, R2, R3 | lying flat on the board |
| 1 | male pin header 2.54 mm, 1 × 40 | | modules |

### Mechanics

| Qty | Part | Use |
|---|---|---|
| 1 | 3D-printed enclosure base (kotelo v7) | PCB, battery, OLED window, button tower, USB-C opening |
| 1 | 3D-printed lid (kansi v5) | closes the enclosure, belt clip mount |
| 1 | 3D-printed button plunger (painike v5) | transfers the press to SW1 |
| 6 | heat-set threaded insert M2 × 4 × 3 | 5 in the enclosure towers, 1 in the lid for the clip |
| 5 | M2 × 8 ISO 7380 button head screw | lid → enclosure |
| 4 | M2 × 8 nylon screw + nut, spacers | OLED → PCB |
| 2 | M3 × 8 screw + nut, spacers | IMU → PCB |
| 1 | M2 × 5 screw | belt clip → lid |
| 1 | metal spring clip (from a tape measure) | belt clip |

The fasteners that touch the board's copper side are non-conductive (nylon) or sit on spacers, because the underside of a milled board is bare copper without solder mask.

For comparison, the bill of materials of the rejected PCBWay option is kept in [`hardware/bom/archive/BOM_PCBWay_Community.csv`](../../hardware/bom/archive/BOM_PCBWay_Community.csv).

### Parts of design v1 no longer used

| | |
|---|---|
| ![TP4056 USB-C with protection](../../images/03_komponentit_ja_tilaus/24_tp4056_usbc_suojapiiri.png) | ![LP752030 battery](../../images/03_komponentit_ja_tilaus/25_akku_LP752030_300mAh.png) |
| *TP4056 module (v1, replaced by the XIAO's charger)* | *LP752030 battery, 300 mAh (still used)* |

- ESP32-C3 Super Mini: replaced by the XIAO ESP32-C6.
- TP4056 MNK-401 charging module and its R_PROG replacement resistor: replaced by the XIAO's built-in charger.
- 1N5817 Schottky diode: not needed with the XIAO.
- PH2.0 angled battery connectors: not used, because the battery's factory connector is a JST SY (2.5 mm pitch) and the wires are soldered directly instead.

Parts were selected mainly from PS Elektroniikka's range, and the battery was ordered elsewhere. A drone battery was rejected because it has no protection circuit.

## Measurements of the physical parts

Footprints were first made from product page dimensions. After the parts arrived, the dimensions were checked:

- [x] **IMU:** mounting hole centre distance about 15 mm, about 12.5 mm from the header-side edge, holes about Ø 3 mm (M3). The pin order turned out to be mirrored in the footprint ([PCB](03-pcb.md#imu-footprint-error-and-fix)).
- [x] **Buzzer:** height 7.5 mm. KiCad's 3D model (12 × 9.5 mm) doesn't match the real part.
- [x] **Battery:** thickness 7.5 mm (an earlier estimate of about 6 mm was wrong). The battery space in the enclosure is 7.9 mm, so at most a thin (≤ 0.5 mm) foam tape fits.
- [x] **Battery voltage measurement** on the board: 4.02–4.03 V, plausible.
- [x] **Fit test with rev A (v1):** all parts fit their holes.
- [x] **All I2C devices answer** on the assembled v2 board (0x3C, 0x68).
- [x] **Button** internal connection: same-numbered legs are connected internally.
