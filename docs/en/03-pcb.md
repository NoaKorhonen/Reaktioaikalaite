# 3. PCB

[← Back](../../README.md)

The board is a 47 × 60 mm single-sided PCB (FR-4, about 1.5 mm thick) milled on the university's PCB mill. All components are through-hole, and all traces are on the bottom copper (B.Cu). The components sit on the top side, facing the display side of the enclosure, and the copper faces the lid.

![Assembled v2 board: XIAO ESP32-C6, upside-down MPU6050, OLED, buzzer, button, flat-lying resistors and directly soldered battery](../../images/07_syksy_2026/67_koottu_piirilevy_ja_akku.jpg)

*Assembled v2 board. The MPU6050 is mounted upside down and the battery wires are soldered directly to the board.*

## Design rules

The rules are based on the mill's capabilities and the professor's limit (traces at least 0.5 mm).

| Setting | Value |
|---|---|
| Copper layers | 2 defined, only B.Cu used |
| Clearance | 0.4 mm |
| Minimum trace width | 0.5 mm |
| Default trace (signals) | 0.6 mm |
| Power traces (net class "Virta") | 1.0 mm: GND, +3V3, /VBAT |
| Minimum drill | 0.8 mm |
| Annular ring | 0.35 mm |
| Board edge clearance | 0.5 mm |
| Mounting hole keep-outs | M2 holes 0.6 mm, M3 holes 0.5 mm |

Note: KiCad prefixes label-named nets with "/" (e.g. `/VBAT`). This has to be taken into account when assigning net classes.

![Net classes](../../images/05_piirilevy/41_verkkoluokka_BAT_korjattu.png)

*The "Virta" net class rules only match the right nets once the prefix is included.*

## Footprints (v2)

| Part | Footprint |
|---|---|
| J1, J2 (XIAO ESP32-C6) | 2 × PinHeader_1x07, pin 1 at the USB end |
| J3 (MPU) | PinHeader_1x08 |
| J4 (OLED) | PinHeader_1x04 |
| J6 (battery) | 2 pads, 2.0 mm pitch, 0.8 mm hole, 1.5 mm pad, pad 1 (square) = VBAT |
| J7 (XIAO battery) | 2 pads under the XIAO's BAT+ / BAT− pads |
| BZ1 | 7.6 mm lead spacing, Ø 13.8 mm outline |
| SW1 | SW_PUSH_6mm |
| R1–R3 | R_Axial_DIN0207, P7.62, lying flat, 2.0 mm pads / 1.0 mm hole |
| Mounting | 3 board mounting holes, the OLED's 4 holes (M2), 2 × M3 holes for the IMU |

Module footprints only show the pin headers, so the real outlines of the modules were drawn as user lines to make overlaps and enclosure fit visible.

## Placement

Coordinates are measured from the grid origin at the top-left corner of the board. The placement went through many iterations in v1, and v2 kept the same overall layout: the OLED and IMU on one side, the microcontroller on the other, and the buzzer and button at the USB end.

1. Parts imported to the board, overlaps removed, and parts arranged into two columns.
2. Buzzer moved onto the board, which required lengthening the board from 58 to 60 mm.
3. Exact placement with *Position Relative To* (Shift+P) relative to the grid origin.
4. During v1 routing, parts were moved and rotated to minimise crossings. For example, the buzzer was rotated 180°.
5. In v2 the XIAO replaced the ESP32-C3 and the TP4056 module, the 1206 SMD resistors were replaced by through-hole resistors lying flat on the board, and the pin order was re-optimised.

![Final routed v2 board in KiCad: XIAO ESP32-C6, MPU6050, OLED, buzzer, button, resistors and battery pads, grounding by copper pour](../../images/05_piirilevy/58_lopullinen_johdotus_v2.png)

*Final v2 board in KiCad: all traces on one copper layer, free copper as GND pour.*

| | |
|---|---|
| ![Buzzer moved onto the board](../../images/05_piirilevy/49_sijoittelu_v4_summeri_levylla.png) | ![Placement before routing](../../images/05_piirilevy/50_sijoittelu_v5_J6_ylhaalla.png) |
| *Buzzer moved onto the board (v1)* | *Placement before routing (v1)* |

## Routing

On a single-sided board traces cannot cross, so routing needed planning. In v2 the route plan was drawn first on a user layer with the real trace widths and checked before the copper was routed.

- A trace does not fit between header pads (0.84 mm gap), so traces go around the ends of the rows.
- The area under the modules can be used for traces, because the modules sit above the board on their headers.
- No traces in the mounting hole keep-out areas.
- The BAT_ADC trace was kept short. It sits between two 100 kΩ resistors, i.e. it is high-impedance, so a long trace would pick up noise.

Ways to avoid crossings:
- Pads on the same net can be connected in any order.
- **A component as a bridge:** a trace can run between the pads of a through-hole resistor. In v2 the SCL and SDA traces pass between the pads of R3.
- **Pin swapping:** signals were assigned to the XIAO's pins in the same order as the parts on the board ([pins](02-schematic.md#xiao-esp32-c6-pins)).
- **The button's internal connection:** the same-numbered legs of a 6 × 6 mm push button are internally the same metal strip. In KiCad this is declared with `duplicate_pad_numbers_are_jumpers`. The BUZ trace runs through the middle of the button.
- The XIAO's GND pin is connected with a short 1.0 mm trace to the button's GND pad. Without it the XIAO's GND would have been an island in the copper pour.

The final board has no jumper wires.

## Copper pour (ground pour)

Grounding is done with a copper pour on B.Cu: all free copper is the GND net, connected to the GND pads with thermal reliefs. The pour lowers ground resistance and noise loops, replaces a GND net that would have been very hard to route, and suits milling: the mill only removes the outlines around traces, so the rest of the copper stays on the board anyway.

The main problem with the pour is **islands**: pieces of pour cut off from the rest of the ground by traces. Every GND pad needs a path through the pour to the rest of the ground. Islands were removed by moving traces and parts so that the pour has a channel of at least about 1.3 mm (2 × 0.4 mm clearance + 0.5 mm of pour).

## Antenna keepout

v2 has a rule area under the XIAO's antenna (no traces and no copper pour), so the radio can be used in the multi-device version. In v1 no keepout was added because the radio was not used and a keepout would have cut a ground path.

## IMU footprint error and fix

**Finding (16 Nov 2026):** in the first hardware test every part worked except the IMU. An I2C scan found only the OLED (0x3C), not the IMU (0x68 or 0x69).

**Fault isolation, by elimination:**
1. I2C scan at normal (100 kHz) and slow (10 kHz) speed, with SDA and SCL swapped in software, and reading the WHO_AM_I register from both possible addresses: no response.
2. Conclusion: software and the bus are fine, because the OLED answers on the same bus, so the fault is in the IMU's physical connection.
3. Visual check: the board's SDA and SCL traces ended at the module's XDA and XCL pins, and VCC and GND were also on the wrong side. **The footprint's pin order was the mirror image** of the GY-521's real order (VCC–GND–SCL–SDA–XDA–XCL–AD0–INT).
4. In the mirrored order the board's 3V3 hit the INT pin and GND hit AD0. The module got power only indirectly (through INT's protection diode and AD0's pull-down), which is why its LED lit even though the sensor did not work. A continuity test against the schematic did not reveal the error, because the traces followed the schematic: the error was in the physical order of the pads.

**Fix:** the IMU module was mounted **upside down** (components facing the board). Flipping mirrors the pin order, so all 8 pins land correctly and the module body stays in the same place. The pin header stayed soldered to the board; only the module's 8 joints were desoldered and the module was re-soldered from its other side. The milled board's pads were not touched. The IMU's axis signs are corrected in firmware.

After the flip the bus went silent entirely. Reading SDA and SCL as digital inputs at rest showed **SDA = 1, SCL = 0**: SCL was shorted to ground. The cause was a solder bridge between the neighbouring GND and SCL pins from the re-soldering. After removing it: SDA = 1, SCL = 1, and both devices answer (0x3C OLED, 0x68 IMU). **All parts of the board work.**

The IMU turned out to be an MPU6050-compatible clone (WHO_AM_I = 0x72 instead of 0x68). Its registers are compatible and the measurement works, but ready-made libraries can reject the chip because of the ID check, so the firmware reads the registers directly.

Rejected alternatives: patch wires (they would not fix the power pins and would be a weak point under impacts and vibration), and a new board right away (a tested board would have been discarded for one footprint).

**Decision for the next revision:** the upside-down mounting is kept intentionally. On a single-sided board the current routing has been checked and is crossing-free for exactly this pin order, and the solution is already tested. The footprint will be redrawn for upside-down mounting so that the pin numbers match reality, and the 3D model will be updated to match the built device.

## Revisions

| Design | Rev | Status | Notes |
|---|---|---|---|
| v1 (ESP32-C3 Super Mini + TP4056) | A | milled October 2026 | fit test: all components fit. No modules soldered. |
| v1 | B | designed, DRC clean, not milled | M3 holes for the IMU, TP4056 support pads. Superseded by v2. |
| **v2 (XIAO ESP32-C6)** | A | **milled and assembled November 2026, in the working prototype** | IMU mounted upside down (mirrored footprint) |
| v2 | B | planned | IMU footprint for upside-down mounting, ~100 kΩ pull-down on the buzzer pin |

## Bring-up tests

Tested with Arduino IDE (ESP32 core by Espressif 3.3.12, board XIAO_ESP32C6).

| Test | Result |
|---|---|
| Program upload | ✅ |
| OLED (0x3C), I2C SDA GPIO23 / SCL GPIO22 | ✅ |
| Battery voltage (R1/R2, GPIO2) | ✅ 4.02–4.03 V |
| Buzzer (GPIO18) | ✅ |
| Button and R3 pull-up (GPIO1) | ✅ |
| MPU6050 (0x68) | ✅ after the upside-down fix |
| Power on/off and deep sleep | ✅ |

## Fabrication

- Gerber files: B.Cu and Edge.Cuts. Drill file: Excellon, millimetres.
- Before milling: copper pour refilled, DRC with 0 errors and 0 unconnected items.
- Paper test: print B.Cu and Edge.Cuts at 1:1 ("actual size"), check with a ruler (47 × 60 mm), and push the component leads through the paper.
- Before soldering, check the milled board with a multimeter: GND continuity, VBAT, +3V3, and no shorts between neighbouring traces.

## Soldering

- Solder first, then trim the leads about 1 mm above the joint with sharp side cutters. Pads on a milled board lift more easily than on a factory board.
- Assemble in stages: power first, then the microcontroller, then the peripherals.
- **Battery wires:** cut and tape the wires one at a time (short-circuit risk), strip 2–3 mm, tin, insert from the component side and solder from the copper side: red → VBAT, black → GND. Strain relief with hot glue or epoxy on the board about 5 mm from the holes, because the holes are not plated and the pads lift easily. Check that J7 reads positive VBAT before soldering the XIAO.
- After any re-soldering, check neighbouring pins for solder bridges. On the GY-521, GND and SCL are next to each other.
