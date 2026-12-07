# 2. Schematic

[← Back](../../README.md)

The schematic was drawn in KiCad (`hardware/kicad/`). ERC (electrical rules check) passes with no errors.

The current schematic is **design v2**, built around a Seeed Studio XIAO ESP32-C6. The first design (v1) used an ESP32-C3 Super Mini and a separate TP4056 charging module. Its pin order and power path are described at the end of this page, because the board revision A was milled from it and several lessons came from it.

![First complete schematic (v1)](../../images/02_kytkentakaavio/16_kaavio_valmis.png)

*First complete schematic (v1, ESP32-C3 Super Mini + TP4056).*

## Parts (v2)

| Ref | Part | Function |
|---|---|---|
| J1, J2 | Seeed Studio XIAO ESP32-C6 | microcontroller, LiPo charger, USB-C (two 7-pin rows) |
| J3 | GY-521 (MPU6050-compatible) | accelerometer/gyroscope, I2C |
| J4 | 0.96" OLED SSD1306 | display, I2C |
| SW1 + R3 100 kΩ | button and pull-up | on/off, start measurement, wake from sleep |
| BZ1 | active piezo buzzer | start signal |
| J6 | battery solder pads | LP752030 300 mAh battery |
| J7 | pads for the XIAO's battery terminals | battery to the XIAO's BAT+ / BAT− pads on its underside |
| R1, R2 100 kΩ | voltage divider | battery voltage measurement |

## XIAO ESP32-C6 pins

The pin order was chosen to suit the PCB routing (*pin swapping*). Pin 1 is at the USB end, and the XIAO's USB-C points to the end wall of the enclosure.

| Row | Pin | XIAO | GPIO | Signal | Connected to |
|---|---|---|---|---|---|
| J1 (right) | 2 | D1 | GPIO1 | BTN | button SW1, pull-up R3 |
| J1 | 3 | D2 | GPIO2 | BAT_ADC | R1/R2 midpoint |
| J1 | 5 | D4 | GPIO22 | SCL | MPU, OLED |
| J1 | 6 | D5 | GPIO23 | SDA | MPU, OLED |
| J2 (left) | 2 | GND | – | GND | ground |
| J2 | 3 | 3V3 | – | +3V3 | MPU, OLED, R3 |
| J2 | 4 | D10 | GPIO18 | BUZ | buzzer |

The other pins (D0, D3, D6–D9, 5V) are not connected.

**Constraints that were checked:**
- BTN must be able to wake the ESP from deep sleep. On the ESP32-C6, only the low-power GPIOs (GPIO0–7) can do this, so BTN is on D1 (GPIO1).
- BAT_ADC must be on an ADC pin. D2 (GPIO2) is.
- SDA and SCL are swapped relative to the XIAO's default pin assignment (default SDA = D4, SCL = D5), because the traces would otherwise cross. In firmware: `Wire.begin(23, 22)` (SDA, SCL).
- SDA and SCL run from the right row along the right edge of the board to the right side of the OLED. BTN and BAT_ADC run up from under the XIAO, along the inside of the left row. BUZ runs through the middle of the button to the buzzer.

## Other connector pinouts

- **J3 (MPU6050):** 1 +3V3 · 2 GND · 3 SCL · 4 SDA · 5–8 –. In the built board the module is mounted upside down, see [PCB](03-pcb.md#imu-footprint-error-and-fix).
- **J4 (OLED):** 1 GND · 2 +3V3 · 3 SCL · 4 SDA
- **J6 (battery):** 1 VBAT (square pad) · 2 GND
- **J7 (XIAO battery):** VBAT · GND

> ⚠️ OLED module pin order varies by manufacturer (GND-VCC-SCL-SDA or VCC-GND-SCL-SDA). Check the markings on the actual module before soldering.

## Power path

**Battery (J6) → XIAO battery pads (J7) → XIAO's charger and regulator → +3V3**

- The battery is connected to the XIAO's BAT+ and BAT− pads. The XIAO's charger (SGM40567) charges it from the USB-C port, and the XIAO's regulator makes the 3.3 V rail.
- The XIAO's 3V3 pin powers the IMU, the OLED and the button pull-up.
- The voltage divider R1/R2 measures the battery voltage directly from VBAT.
- The same USB-C port is used for charging and for programming, so the enclosure only needs one opening.

The LP752030 battery has its own protection circuit, which protects it from over-discharge, overcharge and short circuits. The firmware also shuts the device down at 3.30 V, well before the protection circuit would cut off.

## Why each part is in the circuit

### Charging

**Problem:** a LiPo battery must be charged in a controlled way: first at constant current, then at constant voltage (4.2 V) until the current tapers off. Too high a charging current heats the battery, shortens its life and at worst can make it swell. For small LiPo batteries, at most 1 C is usually recommended, i.e. 300 mA for this battery.

**Solution:** the XIAO ESP32-C6's built-in charger is set to about 120 mA (0.4 C for 300 mAh). Charging from empty to full takes about 3 hours.

**Why not the TP4056 any more:** the TP4056 module's charging current is set by its R_PROG resistor. The module's default, 1.2 kΩ, gives about 1000 mA (about 3.3 C), so it had to be replaced with 5.1 kΩ (about 235 mA). The resistor is 0603-size, and the replacement did not succeed by hand. The XIAO solved the charging current and removed two parts from the board (the TP4056 module and the diode that kept the ESP's USB voltage out of the battery).

### R1 and R2 – voltage divider

**Problem:** the battery voltage (up to 4.2 V) is higher than the ESP32's ADC input can reliably measure. A direct connection would give a wrong reading and could damage the input.

**Solution:** two equal resistors in series halve the voltage: U_ADC = U_VBAT × R2 / (R1 + R2) = U_VBAT / 2. The firmware multiplies the reading by two to get the battery voltage and converts it to a battery percentage with a lookup table.

| Battery state | VBAT | BAT_ADC |
|---|---|---|
| full | 4.2 V | 2.1 V |
| nominal | 3.7 V | 1.85 V |
| firmware shutdown | 3.3 V | 1.65 V |

The measured value on the finished board was 4.02–4.03 V on a charged battery, which is plausible.

**Why 100 kΩ:** the divider is connected to the battery all the time, including in sleep, and draws I = 4.2 V / 200 kΩ = 21 µA. With smaller resistors (e.g. 2 × 10 kΩ) the current would be ten times higher, 210 µA, and the divider alone would drain a 300 mAh battery in about a month and a half. With 100 kΩ the drain is so small that it has practically no effect on battery life. The downside is that the divider midpoint is high-impedance and picks up noise easily, which is why the BAT_ADC trace on the board was kept short.

### R3 – pull-up resistor

**Problem:** when the button is not pressed, the ESP's BTN input would not be connected to anything without the resistor. Such a "floating" input picks up electrical noise from its surroundings and can randomly read 1 or 0. The device could then turn on, wake from sleep or start a measurement by itself.

**Solution:** R3 ties the input to +3V3, so at rest the input is reliably 1 (high). When the button is pressed, it connects the input directly to ground and the input reads 0. The resistor limits the current during a press to 3.3 V / 100 kΩ = 33 µA. An external resistor keeps the input defined in deep sleep too, so the button can reliably wake the ESP.

### Buzzer control pin

The buzzer is active: it sounds whenever its control pin is high. During charging and program upload the firmware does not control GPIO18, the pin floats, and the buzzer may sound. This is harmless, but the next board revision adds a ~100 kΩ pull-down from BUZ to GND so the buzzer stays silent whenever the firmware is not driving the pin.

### Battery life (estimate)

The estimate is based on typical datasheet values. The real consumption will be measured on the finished device.

**Active mode** (radio off):

| Part | Current (typical) |
|---|---|
| ESP32-C6, CPU running | about 20–30 mA |
| OLED, text on screen | about 5–10 mA |
| MPU6050, accelerometer and gyro | about 4 mA |
| buzzer (only momentarily) | about 10–30 mA |
| **total** | **about 30–45 mA** |

The usable capacity is about 80 % of nominal, i.e. about 240 mAh. In active use the device therefore runs for about 5–8 hours, enough for several training sessions per charge.

**Sleep mode:** the ESP32-C6 draws only microamps in deep sleep, but the other parts are still powered. Total consumption is estimated at about 0.1 mA: the voltage divider 21 µA, the XIAO's regulator quiescent current, the IMU and OLED in sleep, and the battery's protection circuit. A full battery therefore lasts a few months in sleep. This requires the firmware to put the IMU and OLED to sleep and the modules' power LEDs to be removed. A single lit power LED would draw about 1–5 mA on its own and drain the battery in a few days.

## Design v1 (history): ESP32-C3 Super Mini + TP4056

Board revision A was milled from this design and used for fit tests only.

| J1 pin | GPIO | Signal |
|---|---|---|
| 1 | 5V | +5V (from D1) |
| 2 | GND | GND |
| 3 | 3V3 | +3V3 |
| 4 | GPIO4 | SCL |
| 5 | GPIO3 | BAT_ADC |
| 6 | GPIO2 | SDA |
| 7 | GPIO1 | BUZ |
| 8 | GPIO0 | BTN |

Power path: battery → TP4056 module (charger and protection) → 1N5817 Schottky diode → ESP's 5V pin. The diode kept the ESP's USB 5 V from flowing back into the battery when the ESP was plugged in for programming.

### Battery protection and the BAT− net

A TP4056 module with protection has three parts: the charger (TP4056), the protection IC (DW01A) and two transistors (8205A). The transistors sit **between B− and OUT−**. In the original v1 schematic both B− and OUT− were on the common GND net, so the board's copper would have bypassed the transistors: the device would have worked normally, but without battery protection. The fix was a separate **BAT−** net from the battery to B−, with only OUT− connected to the circuit ground. The same applied to the module's USB-end pad IN−, which is internally the same as B−. This lesson is in [Lessons learned](06-lessons-learned.md#schematic).

## References

- XIAO ESP32-C6: Seeed Studio wiki and schematic
- ESP32-C6: Espressif datasheet (GPIO, LP GPIO, ADC)
- MPU6050: InvenSense register map
- SSD1306: Solomon Systech datasheet
- TP4056: UMW datasheet (v1)
- 1N5817: Vishay datasheet (v1)
