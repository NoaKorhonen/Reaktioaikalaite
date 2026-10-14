# 3. PCB

[← Back](../../README.md)

The board is a 47 × 60 mm single-sided PCB milled on the university's PCB mill. All components are through-hole, and all traces are on the bottom copper (B.Cu).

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

Note: KiCad prefixes label-named nets with "/" (e.g. `/BAT+`). This has to be taken into account when assigning net classes.

## Footprints

| Part | Footprint |
|---|---|
| J1, J2 (ESP) | PinHeader_1x08, 15.24 mm row spacing, pin 1 at the USB end |
| J3 (MPU) | PinHeader_1x08 |
| J4 (OLED) | PinHeader_1x04 |
| J5 (TP4056) | PinHeader_1x04 (placeholder) |
| J6 (battery) | PinHeader_1x02 |
| BZ1 | Buzzer_12x9.5RM7.6 (buzzer Ø13.8 mm, 7.5 mm lead spacing) |
| SW1 | SW_PUSH_6mm |
| D1 | DO-41 P7.62 |
| R1–R3 | DIN0207 P7.62 |
| Mounting | 3 × MountingHole_2.2mm_M2 + the OLED's 4 holes |

Module footprints only show the pin headers, so the real outlines of the modules were drawn as user lines to make overlaps and enclosure fit visible.

## Placement

Coordinates are measured from the grid origin at the top-left corner of the board. For pin headers the coordinate is the position of pin 1.

| Part | X (mm) | Y (mm) |
|---|---|---|
| J1 (ESP left row) | 29.88 | 9.36 |
| J2 (ESP right row) | 45.12 | 9.36 |
| J4 (OLED) | 26.00 | 10.19 |
| J3 (MPU, horizontal) | 2.11 | 29.77 |
| J5 (TP4056) | 28.19 | 33.50 |
| R1 / R2 | 42.00 / 45.50 | 33.00 |
| D1 / R3 | 42.00 / 45.50 | 44.00 |
| BZ1 (centre) | ~7.5 | ~52.5 |
| SW1 (centre) | ~19 | ~49.5 |
| OLED holes | 2.50 / 25.50 | 2.85 / 25.15 |
| Board mounting holes | (43.5; 3.5), (17.5; 57), (44; 56.5) | |

The placement went through several iterations:
1. Parts imported to the board and overlaps removed.
2. Parts arranged into two columns.
3. Buzzer moved onto the board, which required lengthening the board from 58 to 60 mm.
4. Battery connector moved to the battery side.
5. Exact placement with *Position Relative To* (Shift+P) relative to the grid origin.
6. Fine-tuning: J2's courtyard went over the board edge, so the ESP was moved 0.5 mm left. The resistors were also flipped the right way round and the column spacing set to 3.5 mm so the courtyards don't overlap.

DRC reports no errors. Silkscreen warnings don't matter for a milled board.

## Routing

On a single-sided board traces cannot cross, so routing needed planning:

- A trace does not fit between header pads (0.84 mm gap), so traces go around the ends of the rows.
- The area under the modules can be used for traces, because the modules sit above the board on their headers.
- No traces in the mounting hole keep-out areas or under the ESP's antenna.

Ways to avoid crossings:
- Pads on the same net can be connected in any order.
- A trace can run between the pads of a resistor or diode, using the component as a "bridge" (pad gap about 5–6 mm).
- A 0.6 mm trace can be used locally in tight spots.
- The ESP32-C3's I2C and digital pins can be assigned in firmware, so swapping a pin can remove a crossing, as long as the change is made in both the schematic and the code.
- As a last resort, 1–2 jumper wires.

The battery connector J6 was placed above J5 so that the BAT+ trace is only about 3 mm long. The first BAT+ trace went all the way around the OLED and formed a "wall" that blocked other traces.

## Revisions

| Rev | Status | Notes |
|---|---|---|
| A | milled October 2026 | all components fit |
| B | in design | e.g. mounting holes for the IMU module |

Before milling it is worth doing a paper test: print the B.Cu and Edge.Cuts layers at 1:1 and push the component leads through the paper.
