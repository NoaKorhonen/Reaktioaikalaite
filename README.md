# Reaction Time Device (Reaktioaikalaite)

*[Suomenkielinen versio](README.fi.md)*

A waist-mounted device that measures a sprinter's reaction time from the start signal to the first movement. It gives a buzzer start signal after a random delay, detects the start of movement with an accelerometer, and shows the reaction time on a small OLED display.

The device is built for personal training. It is not a certified competition timing system.

> **Status (October 2026):** PCB revision A has been milled and all components fit. Revision B is being designed (e.g. mounting holes for the IMU module). Firmware and enclosure are in progress.

## How it works

1. A long press (~2 s) turns the device on or off.
2. A short press starts a measurement. After a random delay (1.0–2.5 s) the buzzer gives the start signal.
3. The MPU6050 detects the start of movement from the change in acceleration.
4. The reaction time (start signal → movement) is shown on the OLED. The display also shows the power state and battery level.

A buzzer was chosen instead of a vibration motor so the same device can also act as a starter for group starts in training.

## Hardware overview

| Part | Function |
|---|---|
| ESP32-C3 Super Mini | microcontroller |
| GY-521 (MPU6050) | accelerometer/gyroscope, I2C |
| 0.96" OLED (SSD1306) | display, I2C |
| TP4056 (with protection) | USB-C battery charging and battery protection |
| LiPo LP752030, 300 mAh | battery |
| active piezo buzzer | start signal |
| push button | on/off, start measurement, wake from sleep |
| 1N5817 Schottky diode | keeps USB 5 V out of the battery |
| 2 × 100 kΩ voltage divider | battery voltage measurement |

Everything sits on a self-designed **single-sided PCB (47 × 60 mm)** milled on the university's PCB mill.

## Documentation

| Section | Contents |
|---|---|
| [1. Design background and history](docs/en/01-design-and-history.md) | requirements, rejected options, key decisions |
| [2. Schematic](docs/en/02-schematic.md) | parts, pins, power path |
| [3. PCB](docs/en/03-pcb.md) | design rules, footprints, placement, routing, revisions |
| [4. Components](docs/en/04-components.md) | bill of materials and measurement checklist |
| [5. Enclosure](docs/en/05-enclosure.md) | dimensions and mechanical solutions |
| [6. Lessons learned](docs/en/06-lessons-learned.md) | observations and mistakes during design |
| [7. Future development](docs/en/07-future-development.md) | multi-device version, prototype vs. production |

## Repository layout

```
docs/en, docs/fi   documentation in English and Finnish
hardware/kicad     KiCad project (schematic and PCB)
hardware/bom       bills of materials
firmware/          ESP32-C3 firmware (Arduino)
images/            development photos and screenshots
```

## Tools

KiCad (schematic and PCB), Wokwi (simulation before ordering parts), Arduino framework (firmware), university PCB mill, 3D printing (enclosure).

## Author

Noa Korhonen, mechatronics student, University of Oulu.

An AI assistant (Claude) was used to explain electrical design concepts and to help structure this documentation. The design decisions, PCB design and fabrication are the author's own.
