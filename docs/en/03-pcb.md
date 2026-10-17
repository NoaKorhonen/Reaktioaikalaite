# 3. PCB

[← Back](../../README.md)

The board is a 47 × 60 mm single-sided PCB (FR-4, assumed 1.6 mm thick) milled on the university's PCB mill. All components are through-hole, and all traces are on the bottom copper (B.Cu).

## Design rules

The rules are based on the mill's capabilities and the professor's limit (traces at least 0.5 mm).

| Setting | Value |
|---|---|
| Copper layers | 2 defined, only B.Cu used |
| Clearance | 0.4 mm |
| Minimum trace width | 0.5 mm |
| Default trace | 0.6 mm |
| Power traces (net class "Virta") | 1.0 mm: GND, +3V3, +5V, /VBAT, /BAT+ |
| Minimum drill | 0.8 mm |
| Annular ring | 0.35 mm |
| Header pads | 1.7 mm / 1.0 mm hole |
| TP4056 pads | 1.2 mm hole |

Note: KiCad prefixes label-named nets with "/" (e.g. `/BAT+`). This has to be taken into account when assigning net classes.

![Net classes](../../images/05_piirilevy/41_verkkoluokka_BAT_korjattu.png)

*The "Virta" net class rules only match the right nets once the prefix is included.*


## Footprints

| Part | Footprint |
|---|---|
| J1, J2 (ESP) | PinHeader_1x08, 15.24 mm row spacing, pin 1 at the USB end |
| J3 (MPU) | PinHeader_1x08 |
| J4 (OLED) | PinHeader_1x04 |
| J5 (TP4056) | **custom footprint `reaktioaika:TP4056_MNK401`** |
| J6 (battery) | PinHeader_1x02 |
| BZ1 | Buzzer_12x9.5RM7.6 |
| SW1 | SW_PUSH_6mm |
| D1 | DO-41, P7.62, horizontal |
| R1–R3 | R_Axial_DIN0207, P7.62 |
| Mounting | 3 × MountingHole_2.2mm_M2 (board), the OLED's 4 holes (M2), 2 × MountingHole_3.2mm_M3 (IMU, rev B) |

Module footprints only show the pin headers, so the real outlines of the modules were drawn as user lines to make overlaps and enclosure fit visible.

### Custom TP4056 footprint

The TP4056 module's pads are not on the 2.54 mm header pitch, and they sit in different places on modules from different manufacturers. The original placeholder (PinHeader_1x04, order B+, B−, OUT+, OUT−) therefore didn't fit. A custom footprint was made in the project library `reaktioaika`, based on a photo and ruler measurements of the physical MNK-401 module:

- Battery-end pads, in order from one end: **OUT−, B−, B+, OUT+**. Outer pad centre distance 14.1 mm.
- USB-end support pads IN+ and IN− about 23 mm from the battery-end pad row. They are unnumbered (no net) and have 1.0 mm clearance.
- Module outline about 17.4 × 28 mm, USB-C pointing to the board edge.

**Paper test, 16 Oct:** the board was printed at 1:1 and the real module was placed on the paper. The battery-end pads matched, but the USB-end pads were too far apart, so each was moved 0.4 mm towards the other. In the repeated test the pads matched.

## Placement

Coordinates are measured from the grid origin at the top-left corner of the board. The placement went through many iterations:

1. Parts imported to the board, overlaps removed, and parts arranged into two columns.
2. Buzzer moved onto the board, which required lengthening the board from 58 to 60 mm.
3. Exact placement with *Position Relative To* (Shift+P) relative to the grid origin.
4. ESP moved so J2's courtyard stays on the board; resistor column spacing set to 3.5 mm.
5. During routing, the battery connector J6, ESP, resistors, buzzer, button and diode were moved and rotated to minimise crossings. For example, the buzzer was rotated 180° and R3 turned horizontal.
6. The custom TP4056 footprint replaced the placeholder, and its surroundings were re-routed.
7. In rev B the IMU was moved up 0.3 mm and its mounting holes added at (4.0; 40.67) and (19.0; 40.67).

Current coordinates are in the KiCad file.

| | |
|---|---|
| ![Parts imported to the board](../../images/05_piirilevy/45_sijoittelu_v1_paallekkaisyydet.png) | ![Real module outlines as user lines](../../images/05_piirilevy/44_moduulien_todelliset_koot.png) |
| *Parts imported to the board* | *Real module outlines as user lines* |
| ![Buzzer moved onto the board](../../images/05_piirilevy/49_sijoittelu_v4_summeri_levylla.png) | ![Placement before routing](../../images/05_piirilevy/50_sijoittelu_v5_J6_ylhaalla.png) |
| *Buzzer moved onto the board* | *Placement before routing* |


## Routing

On a single-sided board traces cannot cross, so routing needed planning:

- A trace does not fit between header pads (0.84 mm gap), so traces go around the ends of the rows.
- The area under the modules can be used for traces, because the modules sit above the board on their headers.
- No traces in the mounting hole keep-out areas.
- The BAT_ADC trace was kept short. It sits between two 100 kΩ resistors, i.e. it is high-impedance, so a long trace would pick up noise.

Ways to avoid crossings:
- Pads on the same net can be connected in any order.
- A trace can run between the pads of a resistor or diode, using the component as a "bridge".
- **Pin swapping:** signals were moved to the ESP's left row in the same order as the parts on the board. This removed a long SCL loop over the top edge of the board and the need for a jumper ([pins](02-schematic.md#esp32-c3-pins)).
- **The button's internal connection:** the same-numbered legs of a 6 × 6 mm push button are internally the same metal strip. R3 and the ESP's BTN, and the button's two GND legs, are connected through the button. This produces two commented DRC exclusions.

The final board has no jumper wires.

## Copper pour (ground pour)

Grounding is done with a copper pour on B.Cu: all free copper is the GND net, connected to the GND pads with thermal reliefs. The pour lowers ground resistance and noise loops, replaces a GND net that would have been very hard to route, and suits milling: the mill only removes the outlines around traces, so the rest of the copper stays on the board anyway.

The main problem with the pour was **islands**: pieces of pour cut off from the rest of the ground by traces. For example the TP4056's OUT− (J5.4) ended up in an island several times. The islands were removed by moving traces and J6 so that the pour had a channel of at least about 1.3 mm (2 × 0.4 mm clearance + 0.5 mm of pour).

DRC has three commented exclusions:
- the button's BTN legs (internal connection)
- the button's GND legs (internal connection)
- J5.4's thermal relief touches a small isolated piece, but J5.4 is grounded by another path

When J5's footprint is updated from the library, the J5.4 exclusion has to be redone.

## Antenna keepout

No copper keepout was added under the ESP's antenna. The current version doesn't use the radio, and a keepout would have cut J5.4's ground path. The ESP sits about 2.5 mm above the board on its headers, so the effect would in any case be smaller than with an antenna soldered directly to the board. In the multi-device version the range will be tested and a keepout added if needed.

## Revisions

| Rev | Status | Changes |
|---|---|---|
| A | milled October 2026 | fit test: all components fit |
| B | designed, DRC clean | M3 mounting holes for the IMU, TP4056 USB-end support pads (1.0 mm clearance), support pad positions corrected after the paper test |

Revision A is used for fit checks and continuity measurements. No modules are soldered to it, so the same modules can be used on revision B. The firmware is tested on a breadboard using the same pins as on the PCB.

### Fabrication
- Gerber files: B.Cu and Edge.Cuts. Drill file: Excellon, millimetres.
- Before milling, a paper test: print B.Cu and Edge.Cuts at 1:1 ("actual size"), check with a ruler (47 × 60 mm), and push the component leads through the paper.
- Before soldering, check the milled board with a multimeter: GND everywhere, J5.4 ↔ J1.2, VBAT, +3V3, and no shorts between neighbouring traces.

### Soldering
- Solder first, then trim the leads about 1 mm above the joint with sharp side cutters. Pads on a milled board lift more easily than on a factory board.
- The pin header goes into the ESP with the short end up.
- The diode's band (cathode) goes to the +5V side. Bend the leads at least 1.5–2 mm from the body.
- Assemble in stages: power first, then the ESP, then the peripherals.
