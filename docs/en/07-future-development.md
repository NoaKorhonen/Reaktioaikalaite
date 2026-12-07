# 7. Future development

[← Back](../../README.md)

## Multi-device version

Several devices could be linked wirelessly (the ESP32-C6 has Bluetooth LE, Wi-Fi 6 and an IEEE 802.15.4 radio). They would then give the start signal simultaneously and measure every runner's reaction time from the same start. At best the device could even be used in competition settings.

A multi-device version would need:
- a user interface for linking devices and viewing reaction time and placement data, which would need more buttons or a phone app.
- a radio range test. The v2 board already has a copper keepout under the XIAO's antenna. The range can be measured with e.g. the nRF Connect phone app (RSSI at different distances).
- accurate timing between devices, so the start signal comes from all devices at the same moment.

### Buttons
The PCBWay board considered earlier had three buttons. The idea was to use one and keep two in reserve for multi-device features, so no new board revision would have been needed. The custom PCB was designed for one button. The XIAO still has free pins (D0, D3, D6–D9), so buttons can be added in a later board revision.

## Next steps after the first prototype

### Enclosure
- Print enclosure v7 and plunger v5 and verify the two open issues: OLED alignment with the window and the button binding under pressure ([Enclosure](05-enclosure.md#known-issues-in-the-prototype)).
- USB-C opening plug.

### Firmware
- Calibrate the movement threshold (initially 0.25 g) in real sprint starts with the device at the hip, using the noise value shown on the result screen.
- Keep the device out of deep sleep while USB is connected, so it can be charged and programmed without the button sequence.
- Bluetooth link for the multi-device version.

### Next board revision (v2 rev B)
- IMU footprint redrawn for upside-down mounting, so that the pin numbers match the built device.
- ~100 kΩ pull-down from the buzzer control pin (GPIO18) to GND, so the buzzer stays silent during charging, boot and sleep.
- A lower buzzer to make the enclosure thinner (the current buzzer sets the enclosure height to about 17–18 mm).
- Optional 100 nF capacitor between BAT_ADC and GND to smooth the reading.

## Prototype vs. production version

The current device is a prototype, and its solutions were chosen for a single-sided board milled with student resources. In a production version, extra components and unnecessary costs would be removed.

Prototype compromises that would change in production:
- the button's internal connection is used as a bridge because traces can't cross on a single-sided board. On a two-layer board the legs would be connected with copper.
- ready-made modules on pin headers add height.
- a milled board without solder mask or plated through-holes.
- a 3D-printed enclosure without certified sealing.

### What would change in production

| Area | Prototype | Production version | Why |
|---|---|---|---|
| Electronics | ready-made modules (XIAO ESP32-C6 board, GY-521, OLED module) on pin headers | chips soldered directly to one board: ESP32-C6 chip or module, a small IMU chip, charger and protection ICs | modules carry a lot of overhead: their own PCBs, regulators, LEDs, USB connectors and headers. These add size, weight, power consumption and cost |
| PCB | single-sided, milled, through-hole parts | 2–4 layer factory board, surface-mount parts, solder mask and plated vias | traces can cross, ground gets its own plane, and the board can be machine-assembled |
| Size | board 47 × 60 mm, enclosure 52.5 × 85 × 17.8 mm | a fraction of the board area, clearly thinner device | height now comes from pin headers and stacked modules |
| Enclosure | 3D-printed, screwed, USB-C opening unsealed | injection-moulded, gasketed seams, sealed connector or wireless charging | consistent quality, real water resistance and a tested IP rating |
| Programming | XIAO's USB-C through the enclosure opening | test points on the board, programmed during production before assembly | the user never opens the device |
| Cost | modules and single parts at retail prices | components cheaper in volume, but one-off costs (PCB design, injection mould, certification) | unit cost only drops at large volumes |

The prototype's solutions are not mistakes but were chosen for this stage. Thanks to the modules, the board could be designed, milled and assembled in-house, and every part can be replaced and tested separately.
