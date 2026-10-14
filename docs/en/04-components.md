# 4. Components

[← Back](../../README.md)

## Bill of materials

| Qty | Part | Ref | Note |
|---|---|---|---|
| 1 | ESP32-C3 Super Mini (base version, not Plus) | J1, J2 | |
| 1 | GY-521 MPU6050 module | J3 | |
| 1 | 0.96" OLED SSD1306, I2C, 4-pin | J4 | |
| 1 | TP4056 USB-C charger module with protection | J5 | R_PROG replaced with 5.1 kΩ |
| 1 | LiPo LP752030, 300 mAh | J6 | |
| 1 | active piezo buzzer Ø13.8 mm, 7.5 mm lead spacing | BZ1 | |
| 1 | 6 × 6 mm push button | SW1 | |
| 1 | 1N5817 Schottky diode | D1 | |
| 3 | 100 kΩ resistor | R1, R2, R3 | |
| 1 | 5.1 kΩ resistor | TP4056 R_PROG | |
| – | pin headers | | |
| 4 + | M2×10 screws, nuts, ~2.5 mm spacers | | OLED mounting |

Parts were selected from PS Elektroniikka's range. A drone battery was rejected because it has no protection circuit.

For comparison, the bill of materials of the rejected PCBWay option is kept in [`hardware/bom/archive/BOM_PCBWay_Community.csv`](../../hardware/bom/archive/BOM_PCBWay_Community.csv).

## Measurement checklist when parts arrive

Footprints and placement were based on dimensions from product pages. Before the final board the dimensions are checked with calipers:

- [ ] ESP: row spacing, position of pin 1 (USB end), USB connector overhang
- [ ] MPU: header position relative to module edge, mounting holes
- [ ] OLED: pin order (GND-VCC or VCC-GND), mounting hole spacing and diameter (M2 or M1.6), position of the glass and the active area (about 21.74 × 10.86 mm)
- [ ] TP4056: positions and spacing of the pads (B+, B−, OUT+, OUT−), outline, USB-C position
- [ ] Buzzer: height, lead spacing, polarity
- [ ] Button: lead spacing and height
- [ ] Battery: outline and wire colours
