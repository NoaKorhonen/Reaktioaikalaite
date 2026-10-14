# 1. Design background and history

[← Back](../../README.md)

## Goal

The goal is a training device that measures sprint-start reaction time without a separate starter or timing system. It should be:

- light and small enough to wear
- battery-powered and USB-rechargeable
- splash- and sweat-resistant (not fully waterproof, but like a phone: usable on a sports field in light rain)
- easy to use with a single button

## Mounting position

Wrist, chest and hip/lower back were considered. The hip/lower back was chosen as the best trade-off between signal clarity and comfort. Wrist motion is a less reliable indicator of whole-body movement.

## Stages

### 1. Simulation (Wokwi)
The concept was first tested in the Wokwi simulator with an ESP32-C3 and the Arduino framework. The pinout was fixed in simulation: MPU6050 SDA → GPIO4, SCL → GPIO5, button → GPIO3, buzzer → GPIO6.

### 2. Display choice
A 0.96" SSD1306 OLED was chosen over a Nokia 5110 display because it is smaller and flatter, and because it shares the I2C bus with the MPU6050, so it needs no extra pins.

### 3. Ready-made PCB or custom?
Ordering an existing open-source PCB design (ESPokeWalker-based, PCBWay) was considered. It was based on surface-mount parts and a bare ESP32-C3 chip. Its [bill of materials](../../hardware/bom/archive/BOM_PCBWay_Community.csv) is kept for comparison.

A custom PCB was chosen in the end because:
- a professor who had made their own board on the university's equipment judged that this board could be made with it too
- the board does not need to be 4-layer (the university's equipment cannot make 4-layer boards)
- using ready-made modules (ESP32-C3 Super Mini, GY-521, OLED, TP4056) keeps the board simple enough to be **single-sided**
- a custom board can have any shape, so it can be sized to fit the enclosure

An earlier component order for a surface-mount version was also dropped when the design switched to modules.

### 4. Enclosure and board sizing
The original target was an enclosure with internal dimensions of about 73 × 50 mm. Stacking the battery under the board would have made the device about 22 mm thick, which is too much. The battery was moved next to the board and the enclosure was made longer. A length of about 8 cm was still acceptable.

### 5. PCB design and fabrication
The schematic and PCB were designed in KiCad, as a first KiCad project. The professor's guideline for the mill: no practical limits, but traces must not be narrower than 0.5 mm. Design started from the schematic. Board revision A was milled in October 2026. See [PCB](03-pcb.md).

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
| TP4056 R_PROG → 5.1 kΩ | about 235 mA charging current suits a 300 mAh battery (the module's default is too high) |
