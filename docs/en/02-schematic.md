# 2. Schematic

[← Back](../../README.md)

The schematic was drawn in KiCad (`hardware/kicad/`). ERC (electrical rules check) passes with no errors.

![First complete schematic](../../images/02_kytkentakaavio/16_kaavio_valmis.png)

*First complete schematic. In this version J5 pins 2 and 4 (B− and OUT−) are still on the same GND net and the pins are in their original order. Both were fixed later.*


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

![ESP32-C3 Super Mini pinout](../../images/02_kytkentakaavio/06_esp32c3_supermini_pinout.png)

*ESP32-C3 Super Mini pinout.*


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

### D1 – Schottky diode

**Problem:** the ESP's 5V pin is connected directly to its USB connector. When the ESP is plugged into a computer for programming, the 5V pin carries the USB 5 V. Without a diode, this voltage would flow along the VBAT line to the TP4056 output and into the battery, bypassing the charger and "charging" the battery in an uncontrolled way.

**Solution:** a diode only conducts in one direction, from anode to cathode, i.e. from the battery to the ESP. The USB voltage can't get back to the battery side.

**Why a Schottky:** a diode always drops some voltage. An ordinary silicon diode (e.g. 1N4007) drops about 0.7 V, a Schottky diode (1N5817) about 0.3 V at the device's currents (tens of milliamps). From a full battery (4.2 V), about 3.9 V reaches the ESP's 5V pin, and the ESP's regulator turns that into 3.3 V. When the battery drops below about 3.6 V, the +3V3 rail falls slightly below 3.3 V, but the ESP32-C3 still works at 3.0 V. With a silicon diode this limit would come much earlier, and part of the battery capacity would go unused.

### R1 and R2 – voltage divider

**Problem:** the battery voltage (up to 4.2 V) is higher than the ESP32-C3's ADC input can take and measure (about 0–2.5 V at maximum attenuation). A direct connection would give a wrong reading and could damage the input.

**Solution:** two equal resistors in series halve the voltage: U_ADC = U_VBAT × R2 / (R1 + R2) = U_VBAT / 2. The firmware multiplies the reading by two to get the battery voltage.

| Battery state | VBAT | BAT_ADC |
|---|---|---|
| full | 4.2 V | 2.1 V |
| nominal | 3.7 V | 1.85 V |
| practically empty | 3.3 V | 1.65 V |

**Why 100 kΩ:** the divider is connected to the battery all the time, including in sleep, and draws I = 4.2 V / 200 kΩ = 21 µA. With smaller resistors (e.g. 2 × 10 kΩ) the current would be ten times higher, 210 µA, and the divider alone would drain a 300 mAh battery in about a month and a half. With 100 kΩ the drain is so small that it has practically no effect on battery life. The downside is that the divider midpoint is high-impedance and picks up noise easily, which is why the BAT_ADC trace on the board was kept short.

### R3 – pull-up resistor

**Problem:** when the button is not pressed, the ESP's BTN input would not be connected to anything without the resistor. Such a "floating" input picks up electrical noise from its surroundings and can randomly read 1 or 0. The device could then turn on, wake from sleep or start a measurement by itself.

**Solution:** R3 ties the input to +3V3, so at rest the input is reliably 1 (high). When the button is pressed, it connects the input directly to ground and the input reads 0. The resistor limits the current during a press to 3.3 V / 100 kΩ = 33 µA. An external resistor keeps the input defined in deep sleep too, so the button can reliably wake the ESP.

### TP4056 and R_PROG

**Problem:** a LiPo battery must be charged in a controlled way: first at constant current, then at constant voltage (4.2 V) until the current tapers off. Too high a charging current heats the battery, shortens its life and at worst can make it swell.

**Solution:** the TP4056 chip handles charging, and the charging current is set by the resistor on the PROG pin, R_PROG. According to the datasheet, I ≈ 1200 / R_PROG (mA, kΩ):

| R_PROG | Charging current | Relative to 300 mAh battery |
|---|---|---|
| 1.2 kΩ (module default) | about 1000 mA | about 3.3 C – too high |
| 5.1 kΩ (replaced) | about 235 mA | about 0.8 C – suitable |

Charging current is often expressed relative to battery capacity (C). For small LiPo batteries, at most 1 C is usually recommended. The module's default current is sized for larger batteries, e.g. 1000–2000 mAh cells, so it had to be reduced. Charging at 235 mA takes about 1.5–2 hours from empty to full.

The module's protection circuit (DW01A and 8205A) protects the battery from over-discharge, overcharge and short circuits. It only works if the battery negative passes through the transistors, which is why BAT− is its own net.

### Battery life (estimate)

The estimate is based on typical datasheet values. The real consumption will be measured on the finished device.

**Active mode** (radio off):

| Part | Current (typical) |
|---|---|
| ESP32-C3, CPU running | about 20–25 mA |
| OLED, text on screen | about 5–10 mA |
| MPU6050, accelerometer and gyro | about 4 mA |
| buzzer (only momentarily) | about 10–30 mA |
| **total** | **about 30–40 mA** |

The usable capacity is about 80 % of nominal, i.e. about 240 mAh. In active use the device therefore runs for about 6–8 hours, enough for several training sessions per charge.

**Sleep mode:** the ESP32-C3 draws only a few microamps in deep sleep, but the other parts are still powered. Total consumption is estimated at about 0.1 mA: the voltage divider 21 µA, the ESP module's regulator quiescent current (tens of µA), the IMU and OLED in sleep, and the battery protection circuit. A full battery therefore lasts about 2–3 months in sleep. This requires the firmware to put the IMU and OLED to sleep and the modules' power LEDs to be removed. A single lit power LED would draw about 1–5 mA on its own and drain the battery in a few days.

## References

- 1N5817: Vishay datasheet
- TP4056: UMW datasheet
- SSD1306: Solomon Systech datasheet
- ESP32-C3: Espressif datasheet (GPIO, ADC, strapping pins)
