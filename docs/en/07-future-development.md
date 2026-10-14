# 7. Future development

[← Back](../../README.md)

## Multi-device version

Several devices could be linked wirelessly (the ESP32-C3 has Bluetooth). They would then give the start signal simultaneously and measure every runner's reaction time from the same start. At best the device could even be used in competition settings.

A multi-device version would need more user interface, for example:
- setting up the Bluetooth connection between devices
- browsing and analysing reaction time and placement data

## Spare buttons during prototyping

The base board used for prototyping has three buttons, although the application uses only one. The extra buttons are kept in reserve for possible new features, such as the multi-device version above, so adding functions does not require a new board revision.

## Prototype vs. production version

The current device is a prototype with deliberate room to grow. In a commercial version:
- extra components and unnecessary costs would be removed

*TODO: What else would change? For example modules vs. own circuitry, layer count and component type, enclosure manufacturing method, size and cost.*
