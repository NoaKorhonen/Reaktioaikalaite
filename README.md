# Reaction Time Device (Reaktioaikalaite)

*[Suomenkielinen versio](README.fi.md)*

A waist-mounted device that measures a sprinter's reaction time from the start signal to the first movement. It gives a buzzer start signal after a random delay, detects the start of movement with an accelerometer, and shows the reaction time on a small OLED display.

The device is built for personal training. It is not a certified competition timing system. The results track progress, not official reaction time: movement measured at the hip starts later than the force a sensor in the starting blocks would detect.

![Reaction time device: enclosure 3D model](images/06_kotelo/58_kotelo_kansi_edesta.png)

*Early concept model of the enclosure ([view in the browser](hardware/cad/reaktioaikalaite_kokoonpano.stl)). The final enclosure was modelled from scratch in SolidWorks, see [Enclosure](docs/en/05-enclosure.md).*

> **Status (7 December 2026): first working prototype assembled**
>
> The first complete prototype was assembled on **30 November 2026**: the self-designed and self-milled PCB with all modules soldered, the battery, and the 3D-printed enclosure.
>
> - **Electronics:** all parts work on the milled board (XIAO ESP32-C6, MPU6050, OLED, button, buzzer, battery voltage measurement). The IMU footprint error found in testing was fixed by mounting the module upside down ([PCB](docs/en/03-pcb.md#imu-footprint-error-and-fix)).
> - **Firmware:** power management (on/off, deep sleep, battery level, low-voltage shutdown) works on the device. The reaction measurement firmware is complete and being tested on the device; the movement threshold will be calibrated in real starts.
> - **Enclosure:** the PCB and lid assemble as designed, and all screws engage the heat-set inserts correctly.
>
> **Known issues in the prototype:**
> 1. **The OLED display is not yet aligned with its window.** The display is offset from its window in the enclosure. The window position has been corrected in the next enclosure revision (v7).
> 2. **The push-button plunger binds under pressure.** The cause is the plunger flange, which is thicker than the space between the switch and the guide tower. A thinner flange with a designed clearance has been modelled (plunger v5).
>
> Both fixes will be verified in the next print. See [Enclosure: known issues](docs/en/05-enclosure.md#known-issues-in-the-prototype).

## How it works

1. A long press (~2 s) turns the device on or off. When idle, the device turns itself off after 5 minutes.
2. A double press starts a measurement sequence.
3. **10 seconds** to get into the starting position, then the **"on your marks"** signal.
4. After 5 seconds, the **"set"** signal. During the following second the runner rises to the set position, and at the end of it the device records the rest position.
5. Random delay of **1.0–2.5 s**, so the start cannot be anticipated. Movement during the delay is a false start.
6. **Start signal** (300 ms beep). Timing starts at the same moment.
7. The MPU6050 detects the start of movement as the first deviation from the rest position that exceeds a threshold (initially 0.25 g, being calibrated in real starts). A reaction under 100 ms is reported as a false start.
8. The reaction time is shown in milliseconds on the OLED.

A buzzer was chosen instead of a vibration motor so the same device can also act as a starter for group starts in training.

## Hardware overview

| Part | Function |
|---|---|
| Seeed Studio XIAO ESP32-C6 | microcontroller, built-in LiPo charger, USB-C for charging and programming |
| GY-521 (MPU6050-compatible) | accelerometer/gyroscope, I2C |
| 0.96" OLED (SSD1306) | display, I2C |
| LiPo LP752030, 300 mAh, with protection | battery, wires soldered directly to the board |
| active piezo buzzer Bestar BPT-14X | start signal |
| 6 × 6 mm push button | on/off, start measurement, wake from sleep |
| 2 × 100 kΩ voltage divider | battery voltage measurement |
| 100 kΩ pull-up | button input |

Everything sits on a self-designed **single-sided PCB (47 × 60 mm)** milled on the university's PCB mill. Grounding is done with a copper pour, and the board has no jumper wires. The enclosure (52.5 × 85 × 17.8 mm) is self-designed in SolidWorks and 3D-printed, with heat-set threaded inserts and a metal spring clip for the waistband.

## Documentation

| Section | Contents |
|---|---|
| [1. Design background and history](docs/en/01-design-and-history.md) | timeline, requirements, rejected options, key decisions |
| [2. Schematic](docs/en/02-schematic.md) | parts, pins, power path, charging and battery measurement |
| [3. PCB](docs/en/03-pcb.md) | design rules, routing, copper pour, revisions, IMU footprint fix, bring-up tests |
| [4. Components](docs/en/04-components.md) | bill of materials, fasteners, checks of the physical parts |
| [5. Enclosure](docs/en/05-enclosure.md) | own SolidWorks design, fastening, button, belt clip, dimensions, known issues |
| [6. Lessons learned](docs/en/06-lessons-learned.md) | observations and mistakes during design and bring-up |
| [7. Future development](docs/en/07-future-development.md) | next revision, multi-device version, prototype vs. production |
| [Firmware](firmware/README.md) | measurement sequence, power management, pins, test sketches |

## Repository layout

```
docs/en, docs/fi   documentation in English and Finnish
hardware/kicad     KiCad project (schematic, PCB, custom footprint library)
hardware/bom       bills of materials
hardware/cad       enclosure and assembly 3D models
firmware/          ESP32 firmware (Arduino)
images/            development photos and screenshots
```

## Tools

KiCad (schematic and PCB), Wokwi (simulation before buying parts), Arduino IDE with the Espressif ESP32 core (firmware), university PCB mill, SolidWorks (enclosure and assembly), FDM 3D printing.

## Author

Noa Korhonen, mechatronics student, University of Oulu.

An AI assistant was used in this project for information search, learning electrical design concepts and reviewing plans, and to speed up tasks such as drafting firmware, auxiliary 3D models and this documentation. The project's ideas, design decisions, PCB design and fabrication, enclosure design, assembly and testing are the author's own.
