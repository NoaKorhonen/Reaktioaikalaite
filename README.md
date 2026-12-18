# Reaction Time Device (Reaktioaikalaite)

*[Suomenkielinen versio](README.fi.md)*

A waist-mounted device that measures a sprinter's reaction time from the start signal to the first movement. It gives the start commands and a buzzer start signal after a random delay, detects the start of movement with an accelerometer, and shows the reaction time on an OLED display.

The project was designed and built entirely by the author during autumn 2026: schematic and PCB in KiCad, milling and soldering the board, the enclosure in SolidWorks and 3D printing, and the embedded firmware in the Arduino framework. The project is now in its **final stage**: the first complete prototype was assembled on 30 November 2026, and the last mechanical corrections have been modelled.

The device is built for personal training. It is not a certified competition timing system. Movement measured at the hip starts later than the force a sensor in the starting blocks would detect, so the results track progress, not official reaction time.

| | |
|---|---|
| ![Finished device from the front: OLED shows the ready screen (Valmis)](images/07_syksy_2026/73_valmis_laite_edesta_kauempaa.jpg) | ![Finished device from behind: lid screws, metal belt clip and the USB-C charging port on the end](images/07_syksy_2026/72_valmis_laite_takaa_vyoklipsi.jpg) |
| *Finished device, ready for a measurement: OLED window, button and buzzer sound holes on the face.* | *Back: lid fastened with screws into heat-set inserts, metal belt clip, USB-C for charging and programming.* |
| ![Assembled PCB: XIAO ESP32-C6, MPU6050, OLED, buzzer, button and battery](images/07_syksy_2026/67_koottu_piirilevy_ja_akku.jpg) | ![Milled PCB and 3D-printed enclosure](images/07_syksy_2026/68_jyrsitty_levy_ja_tulostettu_kotelo.jpg) |
| *Assembled PCB and battery* | *Milled board (copper side), printed enclosure and lid* |

## Project highlights

| Area | What was done |
|---|---|
| **Electronics** | Custom single-sided 47 × 60 mm PCB, milled and soldered in-house. No jumper wires: crossings avoided by pin swapping and by using components as bridges. |
| **Mechanics** | Own enclosure in SolidWorks (52.5 × 85 × 17.8 mm), heat-set inserts, metal spring clip, full-assembly collision and clearance check before printing. |
| **Embedded software** | Power management with deep sleep, battery monitoring, measurement sequence with false-start detection, IMU registers read directly without a library. |
| **Testing and fault finding** | Step-by-step bring-up with test sketches (T01–T04). A mirrored sensor footprint was found by elimination and fixed without a new board. |

## How it works

1. A long press (~2 s) turns the device on or off. When idle, it turns off after 5 minutes.
2. A double press starts the sequence: 10 s to settle → **"On your marks"** → 5 s → **"Set"**.
3. At the end of a 1 s rise time the device records the rest position.
4. Random delay of **1.0–2.5 s**; movement during it is a false start.
5. **Start signal** (300 ms), timing starts.
6. Reaction = first deviation from the rest position above the threshold (initially 0.25 g). Under 100 ms is a false start.
7. The reaction time is shown in milliseconds on the OLED.

A buzzer was chosen instead of a vibration motor so the same device can also act as a starter for group starts.

## System architecture

```
LiPo 300 mAh ──► XIAO ESP32-C6 (charger + regulator) ──► 3.3 V
                      │  I2C (400 kHz)
                      ├──► MPU6050  ±8 g, 1 kHz   (movement detection)
                      ├──► OLED SSD1306           (commands, result)
                      ├──◄ push button + 100 kΩ pull-up (wake from sleep)
                      ├──► active buzzer          (start commands)
                      └──◄ voltage divider 2 × 100 kΩ (battery voltage)
```

| Part | Function | Change from the original design |
|---|---|---|
| Seeed Studio XIAO ESP32-C6 | microcontroller, LiPo charger, USB-C for charging and programming | **Replaced** the ESP32-C3 Super Mini + TP4056 module: the TP4056's charging current could not be reduced by hand to suit a 300 mAh battery. The XIAO's own charger is about 120 mA (0.4 C). |
| GY-521 (MPU6050-compatible) | accelerometer/gyroscope | unchanged; mounted upside down because of a footprint error |
| 0.96" OLED SSD1306 | display | unchanged |
| LiPo LP752030, 300 mAh, with protection | battery | unchanged; connector **replaced** by direct soldering (impact resistance, height) |
| active piezo buzzer Bestar BPT-14X | start signal | unchanged |
| 6 × 6 mm push button | on/off, measurement, wake | unchanged |
| 3 × 100 kΩ | voltage divider and pull-up | **changed** from 1206 SMD to through-hole (easier to solder on a milled board) |
| 1N5817 diode | – | **removed**: not needed with the XIAO |

More: [Schematic](docs/en/02-schematic.md) · [Components](docs/en/04-components.md)

## PCB

- Single-sided FR-4, 47 × 60 mm, milled on the university's PCB mill. All traces on the bottom copper, grounding by copper pour.
- Rules set by the mill: traces at least 0.5 mm, clearance 0.4 mm, power traces 1.0 mm.
- Antenna keepout for the future multi-device version.

| Design | Rev | Status |
|---|---|---|
| v1 (ESP32-C3 + TP4056) | A | milled 10/2026, fit test |
| v1 | B | designed, superseded by v2 |
| **v2 (XIAO ESP32-C6)** | **A** | **milled and assembled 11/2026, in the prototype, all parts work** |
| v2 | B | planned: sensor footprint for upside-down mounting, pull-down on the buzzer pin |

<p align="center">
  <img src="images/07_syksy_2026/61_piirilevy_v2_xiao_esp32c6.png" width="420" alt="KiCad layout of PCB v2: XIAO ESP32-C6 headers at the bottom right, MPU6050 and OLED headers, push button and buzzer on the left, mounting holes around the edge; the first I2C traces are routed">
  <br><em>PCB v2 in KiCad, November 2026. After the TP4056 charger proved unsuitable for a 300 mAh battery, the board was redesigned around the XIAO ESP32-C6 and re-routed on a single copper layer within the mill's rules.</em>
</p>

More: [PCB](docs/en/03-pcb.md)

## Enclosure and assembly

| | |
|---|---|
| Outer dimensions | 52.5 × 85 × 17.8 mm |
| Manufacturing | FDM 3D printing (PLA/PETG) |
| Fastening | lid 5 × M2 × 8 ISO 7380 → M2 × 4 × 3 heat-set inserts; OLED with M2 nylon screws, sensor with M3 screws |
| Belt clip | metal spring clip, M2 × 5 into an insert in the lid |
| Layout | PCB at the USB-C end, battery compartment at the other end behind a partition wall; display and button facing out, lid against the body |

How the enclosure evolved over the autumn:

| | |
|---|---|
| ![Closed enclosure, October iteration: OLED window, button hole and buzzer sound holes on the face, hex nuts of the through-bolts at the corners](images/07_syksy_2026/62_kotelo_lokakuu_lapipultit.png) | ![Top view of the enclosure with the v1 board fitted; dimensioned sketch features at the edges](images/07_syksy_2026/63_kotelo_mitoitus_piirilevy_v1.png) |
| *October: first full enclosure, lid fastened with through-bolts and nuts.* | *Fit check of the board inside the body, with the battery compartment on the left.* |
| ![Side view of the stack: PCB, modules, buzzer and display between the enclosure halves, with a screw and standoff shown beside it](images/07_syksy_2026/64_kotelo_pinon_korkeus_sivulta.png) | ![Inside of the enclosure body with brass heat-set inserts in the screw bosses and the OLED window opening](images/07_syksy_2026/65_kotelo_lampoinsertit.png) |
| *Stack-height check from the side: module heights and screw lengths checked against the 17.8 mm enclosure thickness.* | *November: through-bolts replaced by heat-set inserts so the lid can be opened repeatedly and the display side stays clean.* |

<p align="center">
  <img src="images/07_syksy_2026/66_kotelo_tulostuksen_valmistelu.png" width="560" alt="Slicer view of the print plate: enclosure body, lid, button plunger and small spacer parts laid out for FDM printing">
  <br><em>Enclosure body, lid, button plunger and the spacers for the display and sensor laid out for FDM printing.</em>
</p>

More: [Enclosure](docs/en/05-enclosure.md)

## Development arc: challenges and solutions

| When | Challenge | Solution |
|---|---|---|
| 9/2026 | Does the concept work before buying parts? | The whole measurement sequence was simulated in Wokwi; timings were tuned in simulation. |
| 10/2026 | Ready-made 4-layer open-source board vs. own board | Own single-sided board with ready-made modules: manufacturable on the university mill and sized to the enclosure. |
| 10/2026 | Battery under the board made the device about 22 mm thick | Battery next to the board, longer enclosure. |
| 10/2026 | In the schematic, the battery negative would have bypassed the protection circuit | Separate BAT− net before milling. |
| 10–11/2026 | Enclosure fastening: through-bolts with nuts | Changed to heat-set inserts: repeated opening, cleaner display side. |
| 11/2026 | TP4056 charging current too high, resistor replacement failed | Switched to the XIAO ESP32-C6; board redesigned and re-routed. |
| 11/2026 | Sensor did not answer on the I2C bus | Fault isolation by elimination → mirrored footprint pin order → module mounted upside down, solder bridge removed. All parts work. |
| 11/2026 | Sensor is a clone (WHO_AM_I 0x72) that libraries reject | Registers read directly without a library. |
| 11/2026 | Battery is 7.5 mm, not the estimated 6 mm | The 7.9 mm compartment is enough; the planned 2 mm foam pad was dropped, at most a thin foam tape fits. |
| 30 Nov 2026 | In the prototype the OLED is misaligned and the plunger binds | Window position corrected (enclosure v7), plunger flange thinned with a designed clearance (plunger v5). |

More: [Design and history](docs/en/01-design-and-history.md) · [Lessons learned](docs/en/06-lessons-learned.md)

## Current status and next steps

**Working:** the PCB and all parts, power management and battery monitoring, enclosure assembly and screw fastening.

**Open:**
1. The OLED is not yet aligned with its window → corrected enclosure v7 to be printed and checked.
2. The button plunger binds under pressure → plunger v5 to be printed and tested.
3. Calibrating the movement threshold in real sprint starts. [FILL IN: calibrated threshold and measured reaction times]
4. Next board revision (v2 B) and a multi-device version over Bluetooth.

More: [Future development](docs/en/07-future-development.md) · [Firmware](firmware/README.md)

## Documentation

| Section | Contents |
|---|---|
| [1. Design and history](docs/en/01-design-and-history.md) | timeline, requirements, rejected options, key decisions |
| [2. Schematic](docs/en/02-schematic.md) | parts, pins, power path, charging and battery measurement |
| [3. PCB](docs/en/03-pcb.md) | design rules, routing, revisions, sensor footprint fix, bring-up tests |
| [4. Components](docs/en/04-components.md) | bill of materials, fasteners, checks of the physical parts |
| [5. Enclosure](docs/en/05-enclosure.md) | design, fastening, button, belt clip, known issues |
| [6. Lessons learned](docs/en/06-lessons-learned.md) | observations and mistakes during design and bring-up |
| [7. Future development](docs/en/07-future-development.md) | next revision, multi-device version, prototype vs. production |
| [Firmware](firmware/README.md) | measurement sequence, power management, pins, test sketches |

## Repository layout

```
docs/en, docs/fi   documentation in English and Finnish
hardware/kicad     KiCad project
hardware/bom       bills of materials
hardware/cad       enclosure 3D models
firmware/          ESP32 firmware (Arduino)
images/            development images
```

## Tools

KiCad, Wokwi, Arduino IDE (Espressif ESP32 core), university PCB mill, SolidWorks, FDM 3D printing.

## Author

Noa Korhonen, mechatronics student, University of Oulu.

An AI assistant was used in this project for information search, learning electrical design concepts and reviewing plans, and to speed up tasks such as drafting firmware, auxiliary 3D models and this documentation. The project's ideas, design decisions, PCB design and fabrication, enclosure design, assembly and testing are the author's own.
