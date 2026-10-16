# 7. Future development

[← Back](../../README.md)

## Multi-device version

Several devices could be linked wirelessly (the ESP32-C3 has Bluetooth and WiFi). They would then give the start signal simultaneously and measure every runner's reaction time from the same start. At best the device could even be used in competition settings.

A multi-device version would need:
- a user interface for linking devices and viewing reaction time and placement data, which would need more buttons or a phone app.
- a radio range test. The current board has copper pour under the ESP's antenna. The range can be measured with e.g. the nRF Connect phone app (RSSI at different distances), and a copper keepout added under the antenna if needed.
- accurate timing between devices, so the start signal comes from all devices at the same moment.

### Buttons
The PCBWay board considered earlier had three buttons. The idea was to use one and keep two in reserve for multi-device features, so no new board revision would have been needed. The custom PCB was designed for one button. The ESP still has free pins (the J2 row), so buttons can be added in the next board revision.

## Fix list for the next version

- firmware pins to match the PCB, and battery voltage display (BAT_ADC)
- calibrate the movement threshold with the real device at the hip
- USB-C opening plug
- belt clip for the enclosure
- a 100 nF capacitor between BAT_ADC and GND to smooth the reading (optional)

## Prototype vs. production version

The current device is a prototype, and its solutions were chosen for a single-sided board milled with student resources. In a production version, extra components and unnecessary costs would be removed.

Prototype compromises that would change in production:
- the button's internal connection is used as a bridge because traces can't cross on a single-sided board. On a two-layer board the legs would be connected with copper.
- ready-made modules on pin headers add height.
- a milled board without solder mask or plated through-holes.
- a 3D-printed enclosure without certified sealing.

*TODO: What else would change and why? For example modules vs. own circuitry, layer count and component type, enclosure manufacturing method, size and cost.*
