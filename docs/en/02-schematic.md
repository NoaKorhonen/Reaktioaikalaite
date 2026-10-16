# 2. Schematic

[← Back](../../README.md)

The schematic was drawn in KiCad (`hardware/kicad/`). ERC (electrical rules check) passes with no errors.

## Parts

| Ref | Part | Function |
|---|---|---|
| J1, J2 | ESP32-C3 Super Mini | microcontroller (two 8-pin headers, J2 unused) |
| J3 | GY-521 MPU6050 | accelerometer/gyroscope, I2C |
| J4 | 0.96" OLED SSD1306 | display, I2C |
| SW1 + R3 100 kΩ | button and pull-up | on/off, start measurement, wake from sleep |
| BZ1 | active piezo buzzer | start signal |
| J5 | TP4056 MNK-401 (with protection) | battery charging and protection |
| J6 | battery solder pads | LP752030 300 mAh battery |
| D1 | 1N5817 Schottky | keeps USB 5 V from feeding the battery |
| R1, R2 100 kΩ | voltage divider | battery voltage measurement |

## ESP32-C3 pins

The pins were chosen to suit the PCB routing (*pin swapping*). All signals are on the ESP's left row (J1), in the same order as the parts sit on the board, so the traces on the single-sided board don't cross.

| J1 pin | GPIO | Signal | Connected to |
|---|---|---|---|
| 1 | 5V | +5V | D1 cathode |
| 2 | GND | GND | ground |
| 3 | 3V3 | +3V3 | MPU, OLED, R3 |
| 4 | GPIO4 | SCL | MPU, OLED |
| 5 | GPIO3 | BAT_ADC | R1/R2 midpoint |
| 6 | GPIO2 | SDA | MPU, OLED |
| 7 | GPIO1 | BUZ | buzzer |
| 8 | GPIO0 | BTN | button SW1 (pull-up R3) |

Nothing is connected to J2.

**Constraints that were checked:**
- BAT_ADC must be on an ADC1 pin (GPIO0–4). GPIO3 is.
- BTN must be able to wake the ESP from deep sleep (GPIO0–5). GPIO0 can.
- GPIO2 is a *strapping* pin that must be high at boot. The I2C line is pulled up by the modules' resistors, so SDA works there.
- GPIO8 and GPIO9 (strapping) and GPIO18 and GPIO19 (USB) were left unused.

The simulation used the original order (SDA 4, SCL 5, BTN 3, BUZ 6, BAT_ADC 1). The firmware will be updated to match the PCB, e.g. `Wire.begin(2, 4)`.

## Other connector pinouts

- **J3 (MPU6050):** 1 +3V3 · 2 GND · 3 SCL · 4 SDA · 5–8 –
- **J4 (OLED):** 1 GND · 2 +3V3 · 3 SCL · 4 SDA
- **J5 (TP4056 MNK-401):** 1 VBAT (OUT+) · 2 BAT+ (B+) · 3 BAT− (B−) · 4 GND (OUT−) · plus two unnumbered support pads (IN+, IN−)
- **J6 (battery):** 1 BAT+ · 2 BAT−

> ⚠️ OLED module pin order varies by manufacturer (GND-VCC-SCL-SDA or VCC-GND-SCL-SDA). Check the markings on the actual module before soldering.

## Power path

**Battery (J6) → TP4056 (J5) → diode D1 → ESP (J1)**

| Segment | From | To | Net |
|---|---|---|---|
| Battery → TP4056 | J6.1 / J6.2 | B+ / B− | BAT+ / BAT− |
| TP4056 → diode | OUT+ | D1 anode | VBAT |
| Diode → ESP | D1 cathode | J1.1 (5V) | +5V |
| Voltage divider | VBAT → R1 → BAT_ADC → R2 → GND | | |
| Ground | OUT− | ground of the whole circuit | GND |

- The ESP's own regulator turns the 5V-pin voltage into 3.3 V (+3V3), which powers the sensor and the display.
- When the ESP's USB is connected for programming, its 5V pin carries the USB 5 V. The diode only lets current flow from the battery to the ESP, so the USB voltage can't reach the TP4056 output or the battery.

### Battery protection and the BAT− net

A TP4056 module with protection has three parts: the charger (TP4056), the protection IC (DW01A) and two transistors (8205A). The transistors sit **between B− and OUT−**. They cut the battery's negative line if the battery is over-discharged (about 2.4–2.5 V), overcharged (about 4.3 V), or if the current is too high (e.g. a short circuit).

In the original schematic both B− and OUT− were on the common GND net. The board's copper would then have bypassed the transistors: the device would have worked normally, but without battery protection. The fix:
- J6.2 ↔ B− is its own net, **BAT−**, with nothing else connected.
- OUT− is the ground of the rest of the circuit (**GND**).

The same applies to the module's USB-end pad **IN−**, which is internally the same as B−. That is why the USB-end support pads are unnumbered (unconnected) on the board and have a larger clearance (1.0 mm), so solder can't bridge them to ground.

### Net names

Nets were named by their function, not by the module's pad labels:

| Module label | Net | Function |
|---|---|---|
| B+ | BAT+ | battery positive |
| B− | BAT− | battery negative before the protection circuit |
| OUT+ | VBAT | protected battery voltage: to D1 and the voltage divider |
| OUT− | GND | common ground of the whole circuit |

## Why each part is in the circuit

> ✍️ **To be written in my own words.** For each part: what problem it solves and how. The same calculations double as revision.

### D1 – Schottky diode
*TODO: Why a Schottky? How large is the voltage drop at the device's current (1N5817 datasheet, Fig. 3)?*

### R1 and R2 – voltage divider
*TODO: Why can't the battery voltage be measured directly? Calculate the divider output with a full (4.2 V) and an empty battery, and the current through the divider. Why exactly 100 kΩ? Why keep the BAT_ADC trace short?*

### R3 – pull-up resistor
*TODO: What is the state of the button input when the button is not pressed, if there is no pull-up?*

### TP4056 and R_PROG
*TODO: Calculate the charging current with the datasheet formula (I ≈ 1200 / R_PROG, mA / kΩ) for the original 1.2 kΩ and the new 5.1 kΩ resistor. Why is the charging current chosen according to battery capacity?*

### Battery life
*TODO: Estimate current consumption in active and sleep modes, and the resulting battery life.*

## References

- 1N5817: Vishay datasheet
- TP4056: UMW datasheet
- SSD1306: Solomon Systech datasheet
- ESP32-C3: Espressif datasheet (GPIO, ADC, strapping pins)
