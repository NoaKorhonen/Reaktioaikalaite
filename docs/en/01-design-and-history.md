# 1. Design background and history

[← Back](../../README.md)

## Goal

The goal is a training device that measures sprint-start reaction time without a separate starter or timing system. It should be:

- light, thin and small enough to wear
- battery-powered and USB-C rechargeable
- splash- and sweat-resistant (not fully waterproof, but like a phone: usable on a sports field in light rain)
- easy to use with a single button

The aim was a working prototype for the portfolio by the end of 2026. The first complete prototype was assembled on 30 November 2026.

## Timeline

| Date (2026) | Stage |
|---|---|
| 8 Sep | Idea: a clip-style device worn at the hip (inspired by running split-time transponders) that gives the start signal and detects the start of movement with an IMU. A XIAO ESP32C3 board was first considered as the platform. |
| 15–25 Sep | Circuit and firmware tested in the Wokwi simulator (ESP32-C3, MPU6050, OLED, button, buzzer). Firmware V1 logic completed. |
| 22–28 Sep | Component choices (Super Mini, OLED, TP4056, buzzer). The first plan was to build the device on perfboards and design the enclosure around box models. |
| 29 Sep – 5 Oct | Ordering an existing open-source PCB (ESPokeWalker, 4-layer, round Ø 48 mm) assembled from PCBWay was considered. A quote was requested, but this route was dropped. |
| 5–9 Oct | Decision to design a custom single-sided PCB in KiCad and mill it at the university. Schematic, footprints and placement. |
| 11–12 Oct | Routing and copper pour, pin order optimisation, battery protection fix (BAT−), custom TP4056 footprint. |
| 12–14 Oct | **Revision A milled**, fit test passed. IMU mounting holes added for revision B. |
| 15–16 Oct | TP4056 support pads, paper test and pad correction. PCB 3D model exported to SolidWorks and enclosure assembly started. |
| 17–24 Oct | A concept enclosure model was used as an idea bank. The author started modelling the final enclosure in SolidWorks. Belt clip chosen: a metal spring clip taken from a tape measure. |
| 1 Nov | Complete SolidWorks assembly (PCB, modules, enclosure, lid, fasteners) checked for collisions and clearances. Through-bolting replaced by heat-set threaded inserts. |
| 3 Nov | **Design v2: XIAO ESP32-C6.** Replacing the TP4056's charge-current resistor by hand did not succeed, so the ESP32-C3 Super Mini and the TP4056 module were replaced by a XIAO ESP32-C6 with a built-in charger. Pin order re-optimised, resistors changed to through-hole. |
| 8 Nov | v2 routing complete. Decision to solder the battery wires directly to the board. |
| 16 Nov | Board milled and assembled. First hardware test: program upload, OLED, button, buzzer and battery voltage work. The IMU does not respond. |
| 16–23 Nov | Fault isolation: the IMU footprint's pin order was mirrored. Fixed by mounting the module upside down, then a solder bridge (GND–SCL) found and removed. **All parts work.** |
| 23 Nov | Power management firmware (on/off, deep sleep, battery level) works on the device. Reaction measurement firmware written. Lid pockets for screw heads and pin headers modelled. |
| **30 Nov** | **First complete prototype assembled** in the printed enclosure. Screws and inserts fit correctly. The OLED is offset from its window and the button plunger binds. Corrections modelled the same day (enclosure v7, lid v5, plunger v5). |

## Mounting position

Wrist, chest and hip/lower back were considered. The hip/lower back was chosen because it is close to the body's centre of mass: it gives the clearest signal relative to comfort, and the mount stays reliably in place. Wrist motion is a less reliable indicator of whole-body movement.

Reaction time measured at the hip is not the same as the reaction time of official timing systems based on the starting blocks, because the hip moves later than the feet push against the blocks. The device is therefore suited to tracking one's own progress, not to comparison with official results.

## Stages

### 1. Simulation (Wokwi)
The concept was first tested in the Wokwi simulator with an ESP32-C3 and the Arduino framework. The button, display, sensor and the whole measurement sequence were built in simulation. The timings changed during testing: the original 1.0–2.5 s delay was not enough to get into the starting position, so an 8 s preparation time was added and the random delay after the "set" signal was extended to 2.5–4 s. See [Firmware](../../firmware/README.md).

### 2. Display choice
A 0.96" SSD1306 OLED was chosen over a Nokia 5110 display because it is smaller and flatter, and because it shares the I2C bus with the MPU6050, so it needs no extra pins.

### 3. Perfboard, ready-made PCB or custom?
The first plan was to assemble the modules on perfboards. That would have made the device thick and hard to mount.

Next, ordering an existing open-source PCB design assembled (ESPokeWalker, PCBWay) was considered. It was based on surface-mount parts and a bare ESP32-C3 chip, and the board was 4-layer. Its [bill of materials](../../hardware/bom/archive/BOM_PCBWay_Community.csv) is kept for comparison.

A custom PCB was chosen in the end because:
- a professor who had made their own board on the university's equipment judged that this board could be made with it too
- the board does not need to be 4-layer (the university's equipment cannot make 4-layer boards)
- using ready-made modules (ESP32-C3 Super Mini, GY-521, OLED, TP4056) keeps the board simple enough to be **single-sided**
- a custom board can have any shape, so it can be sized to fit the enclosure
- designing and making one's own board teaches more and is stronger portfolio work than ordering a ready-made one

### 4. Enclosure and board sizing
The thickness target was about 15 mm for comfort. Stacking the battery under the board would have made the device about 22 mm thick, so the battery was moved next to the board and the enclosure was made longer. A length of about 8–9 cm was still acceptable.

### 5. PCB design and fabrication
The schematic and PCB were designed in KiCad, as a first KiCad project. The professor's guideline for the mill: no other practical limits, but traces must not be narrower than 0.5 mm. See [PCB](03-pcb.md).

### 6. Switch to the XIAO ESP32-C6
The first design used an ESP32-C3 Super Mini and a separate TP4056 charging module. The TP4056 module's default charging current (about 1000 mA) is far too high for a 300 mAh battery, and lowering it requires replacing a 0603-size resistor on the module. That replacement did not succeed by hand. Instead of a workaround, the microcontroller board was changed to a Seeed Studio XIAO ESP32-C6, whose built-in charger (SGM40567) is set to about 120 mA (0.4 C for this battery). The change removed the TP4056 module and its diode from the board, and the board was re-routed with an optimised pin order. See [Schematic](02-schematic.md).

### 7. Bring-up and first prototype
The v2 board was milled and assembled in November. The first test found a mirrored IMU footprint, which was fixed by mounting the module upside down ([PCB](03-pcb.md#imu-footprint-error-and-fix)). After that, every part of the circuit worked. The device was assembled into the self-designed printed enclosure on 30 November 2026. Two mechanical issues remain open: OLED alignment and the button plunger ([Enclosure](05-enclosure.md#known-issues-in-the-prototype)).

## Key decisions

| Decision | Reason |
|---|---|
| Worn at hip/lower back | clearest signal relative to comfort |
| Buzzer instead of vibration motor | also works as a starter for group starts |
| SSD1306 OLED | small and flat, shares the I2C bus with the sensor |
| Custom single-sided milled board | modules keep the circuit simple, board can be sized to the enclosure |
| Rectangular 47 × 60 mm board | lengthened 58 → 60 mm so the buzzer fits directly on the board |
| Battery next to the board | stacked, the device would have been about 22 mm thick |
| On/off with the button and deep sleep | no separate power switch; module power LEDs removed to reduce consumption |
| LP752030 300 mAh battery | LiPo with protection; a drone battery without protection was rejected |
| XIAO ESP32-C6 instead of ESP32-C3 Super Mini + TP4056 (v2) | built-in charger at a suitable current (about 120 mA), fewer parts on the board, one USB-C port for charging and programming |
| Pin order chosen for routing | the ESP32's GPIO matrix allows I2C and digital pins to be assigned freely |
| Through-hole resistors lying flat | easier to solder on a milled board than 1206 SMD parts, and they can act as bridges for traces |
| Battery wires soldered directly to the board | a friction connector could loosen from impacts in sprint starts and would add height |
| Antenna keepout under the XIAO's antenna (v2) | keeps the radio usable for the multi-device version |
| M3 mounting holes for the IMU | a sensor hanging from one pin header vibrates and disturbs the measurement |
| IMU mounted upside down | fixes the mirrored footprint without a new board; kept intentionally in the next revision |
| Own enclosure design in SolidWorks | the concept model was only an idea bank; the final design is modelled by the author |
| Heat-set threaded inserts in the enclosure | repeatable openings without wearing the plastic thread, no loose nuts |
| Metal spring clip from a tape measure | more durable and reliable than a printed plastic clip |
| USB-C opening not sealed in this version | a plug can be added later |
