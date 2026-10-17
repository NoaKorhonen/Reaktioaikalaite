# Reaction Time Device (Reaktioaikalaite)

*[Suomenkielinen versio](README.fi.md)*

A waist-mounted device that measures a sprinter's reaction time from the start signal to the first movement. It gives a buzzer start signal after a random delay, detects the start of movement with an accelerometer, and shows the reaction time on a small OLED display.

The device is built for personal training. It is not a certified competition timing system. The results track progress, not official reaction time: movement measured at the hip starts later than the force a sensor in the starting blocks would detect.

![Reaction time device: enclosure 3D model](images/06_kotelo/58_kotelo_kansi_edesta.png)

*Enclosure 3D model ([view in the browser](hardware/cad/reaktioaikalaite_kokoonpano.stl)).*

> **Status (16 October 2026):**
> - PCB **revision A** has been milled and used for a fit test: all components fit. No modules will be soldered to rev A.
> - **Revision B** is designed and passes DRC (M3 mounting holes for the IMU, support pads for the TP4056, pad positions corrected after a paper test). Milling is planned for the next lab visit.
> - The firmware **V1 logic** works in the Wokwi simulator. Pins will be updated to match the PCB.
> - The **enclosure** 3D model (base, lid, belt clip, nylon fasteners) is complete and assembled with the PCB in SolidWorks (17 Oct 2026). Not printed yet.

## How it works

1. A long press (~2 s) turns the device on or off.
2. A short press starts a measurement, and the device acknowledges it with a short beep.
3. **8-second** preparation time, during which the runner gets into the starting position.
4. **"Set" sound.**
5. Random delay of **2.5–4 s**, so the start cannot be anticipated.
6. **Start signal.** Timing starts at the same moment.
7. The MPU6050 detects the start of movement when the total acceleration deviates from its rest level by more than a threshold (initially 3.0 m/s², to be calibrated on the real device).
8. The reaction time is shown in milliseconds on the OLED.

A buzzer was chosen instead of a vibration motor so the same device can also act as a starter for group starts in training.

## Hardware overview

| Part | Function |
|---|---|
| ESP32-C3 Super Mini | microcontroller |
| GY-521 (MPU6050) | accelerometer/gyroscope, I2C |
| 0.96" OLED (SSD1306) | display, I2C |
| TP4056 MNK-401 (USB-C, protection) | battery charging and protection |
| LiPo LP752030, 300 mAh | battery |
| active piezo buzzer Bestar BPT-14X | start signal |
| 6 × 6 mm push button | on/off, start measurement, wake from sleep |
| 1N5817 Schottky diode | keeps USB 5 V out of the battery |
| 2 × 100 kΩ voltage divider | battery voltage measurement |

Everything sits on a self-designed **single-sided PCB (47 × 60 mm)** milled on the university's PCB mill. Grounding is done with a copper pour, and the board has no jumper wires.

## Documentation

| Section | Contents |
|---|---|
| [1. Design background and history](docs/en/01-design-and-history.md) | timeline, requirements, rejected options, key decisions |
| [2. Schematic](docs/en/02-schematic.md) | parts, pins, power path and battery protection |
| [3. PCB](docs/en/03-pcb.md) | design rules, custom TP4056 footprint, routing, copper pour, revisions A and B |
| [4. Components](docs/en/04-components.md) | bill of materials, purchases and checks |
| [5. Enclosure](docs/en/05-enclosure.md) | CAD assembly, fastening, button, belt clip, dimensions |
| [6. Lessons learned](docs/en/06-lessons-learned.md) | observations and mistakes during design |
| [7. Future development](docs/en/07-future-development.md) | multi-device version, prototype vs. production |
| [Firmware](firmware/README.md) | operation, state machine, pins |

## Repository layout

```
docs/en, docs/fi   documentation in English and Finnish
hardware/kicad     KiCad project (schematic, PCB, custom footprint library)
hardware/bom       bills of materials
hardware/cad       enclosure and assembly 3D models
firmware/          ESP32-C3 firmware (Arduino)
images/            development photos and screenshots
```

## Tools

KiCad (schematic and PCB), Wokwi (simulation before buying parts), Arduino framework (firmware), university PCB mill, SolidWorks (enclosure and assembly), 3D printing.

## Author

Noa Korhonen, mechatronics student, University of Oulu.

An AI assistant was used in this project for information search, learning electrical design concepts and reviewing plans, and to speed up tasks such as drafting firmware, auxiliary 3D models and this documentation. The project's ideas, design decisions, PCB design and fabrication, and CAD work are the author's own.
