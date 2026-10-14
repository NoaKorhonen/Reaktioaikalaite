# 2. Schematic

[← Back](../../README.md)

The schematic was drawn in KiCad (`hardware/kicad/`). ERC (electrical rules check) passes with no errors.

## Parts

| Ref | Part | Function |
|---|---|---|
| J1, J2 | ESP32-C3 Super Mini | microcontroller (two 8-pin headers) |
| J3 | GY-521 MPU6050 | accelerometer/gyroscope, I2C |
| J4 | 0.96" OLED SSD1306 | display, I2C |
| SW1 + R3 100 kΩ | button and pull-up | on/off, start measurement, wake from sleep |
| BZ1 | active piezo buzzer | start signal |
| J5 | TP4056 (with protection) | battery charging and protection |
| J6 | battery solder pads | LP752030 300 mAh battery |
| D1 | 1N5817 Schottky | keeps USB 5 V from feeding the battery |
| R1, R2 100 kΩ | voltage divider | battery voltage measurement (GPIO1) |

## ESP32-C3 pins

| Signal | GPIO | Connected to |
|---|---|---|
| SDA | GPIO4 | MPU6050, OLED |
| SCL | GPIO5 | MPU6050, OLED |
| BTN | GPIO3 | button SW1 (pull-up R3) |
| BUZ | GPIO6 | buzzer BZ1 |
| BAT_ADC | GPIO1 | voltage divider midpoint |

The strapping pins GPIO2, GPIO8 and GPIO9 are not used, because their state affects how the ESP32-C3 boots.

## Connector pinouts

- **J1:** 1 +5V · 2 GND · 3 +3V3 · 4 SDA · 5 BTN · 6 – · 7 BAT_ADC · 8 –
- **J2:** 1 SCL · 2 BUZ · 3–8 –
- **J3 (MPU6050):** 1 +3V3 · 2 GND · 3 SCL · 4 SDA · 5–8 –
- **J4 (OLED):** 1 GND · 2 +3V3 · 3 SCL · 4 SDA
- **J5 (TP4056):** 1 BAT+ · 2 GND · 3 VBAT · 4 GND
- **J6 (battery):** 1 BAT+ · 2 GND

> ⚠️ OLED module pin order varies by manufacturer (GND-VCC-SCL-SDA or VCC-GND-SCL-SDA). Check the markings on the actual module before soldering.

## Power path

- The battery connects to the battery side of the TP4056 module (BAT+). The module's protection circuit sits between the battery and the rest of the circuit, and its output is VBAT.
- VBAT feeds the ESP32-C3's 5 V pin through diode D1. The ESP's own regulator turns that into 3.3 V (+3V3), which powers the sensor and the display.
- When the ESP's USB is connected for programming, D1 keeps the USB 5 V out of the battery line.
- R1 and R2 divide the VBAT voltage so that it can be measured with the ESP's ADC input.

## Why each part is in the circuit

> ✍️ **To be written in my own words.** For each part: what problem it solves and how. The same calculations double as revision.

### D1 – Schottky diode
*TODO: What would happen without the diode when USB is connected? Why a Schottky? How large is the voltage drop at the device's current (1N5817 datasheet, Fig. 3)?*

### R1 and R2 – voltage divider
*TODO: Why can't the battery voltage be measured directly? Calculate the divider output with a full (4.2 V) and an empty battery, and the current through the divider. Why exactly 100 kΩ?*

### R3 – pull-up resistor
*TODO: What is the state of the button input when the button is not pressed, if there is no pull-up?*

### TP4056 and R_PROG
*TODO: Calculate the charging current with the datasheet formula (R_PROG ≈ 1200 / I, kΩ / mA) for R_PROG = 5.1 kΩ. Why is the charging current chosen according to battery capacity?*

### Battery life
*TODO: Estimate current consumption in active and sleep modes, and the resulting battery life.*

## References

- 1N5817: Vishay datasheet
- TP4056: UMW datasheet
- SSD1306: Solomon Systech datasheet
