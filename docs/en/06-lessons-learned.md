# 6. Lessons learned

[← Back](../../README.md)

Observations and mistakes from the design process. Photos of each stage are in [`images/`](../../images/).

## Schematic

- **The battery protection was almost bypassed.** In the original schematic both B− and OUT− of the TP4056 were on the GND net. The device would have worked, but the board's copper would have bypassed the protection transistors. Lesson: module pads that look alike (two negatives) are not necessarily the same net. The fix was a separate BAT− net. The same issue came up later with the USB-end IN− pad.
- **Wrong symbol:** an 8-pin symbol was first picked for the OLED, which only has 4 pins.

  | | |
  |---|---|
  | ![Before: OLED with an 8-pin symbol](../../images/02_kytkentakaavio/11_mpu_oled_virhe_oled_8_pinnia.png) | ![After: corrected to 4 pins](../../images/02_kytkentakaavio/12_mpu_oled_korjattu.png) |
  | *Before: OLED with an 8-pin symbol* | *After: corrected to 4 pins* |

- **ERC errors on power pins:** KiCad doesn't know that a module's power pin is driven by an external source. PWR_FLAG markers cleared the errors.

  ![ERC errors before PWR_FLAG markers](../../images/02_kytkentakaavio/17_erc_virheet_pwr_flag.png)

- **Net names** should describe function (VBAT, BAT−), not module pad labels (OUT+, B−). The same net passes through several parts, and its name should tell what it means.

## Pin swapping

Pins were chosen freely while drawing the schematic, but on the PCB they caused crossings and long detours. Thanks to the ESP32-C3's GPIO matrix, I2C and digital signals can be routed to almost any pin, so the pin order was changed to match the order of the parts on the board. The change was made in the schematic, the PCB and the firmware. Constraints still have to be checked: ADC channels, wake-up pins, strapping pins and USB pins.

## Footprints and dimensions

- **The TP4056 module doesn't follow the 2.54 mm pitch.** The other modules (ESP, IMU and OLED) fit directly because they use standard pin headers, but the TP4056's pads sit in different places on different manufacturers' modules. This module needed a custom footprint, made from a photo and a ruler.
- **Check information from any source.** The first estimated TP4056 pad order was mirrored. It was caught by comparing the footprint to a photo of the module before anything was milled. With the wrong order the battery would have been connected backwards.
- **The paper test found an error CAD didn't.** The USB-end pads were 0.4 mm too far apart. The CAD assembly compared the board to a downloaded model, but only the paper test compared it to the real module.
- **Downloaded 3D models can be inaccurate.** The ESP model's row spacing was 18 mm instead of the real 15.24 mm, and KiCad's buzzer model was a different size from the purchased buzzer. Measure models before trusting them.
- Module footprints only show the pin headers, so the real module size has to be drawn as user lines.

## PCB and copper pour

- **Label net prefix:** KiCad adds a "/" prefix to label-named nets. Without it a net class rule doesn't match the right net.
- **Grid origin:** exact placement with *Position Relative To* (Shift+P) only works if the origin is in the right place.

  | | |
  |---|---|
  | ![Wrong origin at the corner of J1](../../images/05_piirilevy/53_vaara_origo_J1_sivun_kulmassa.png) | ![Correct origin at the top-left corner of the board](../../images/05_piirilevy/52_ruudukon_origo.png) |
  | *Wrong origin at the corner of J1* | *Correct origin at the top-left corner of the board* |

- **Routing order:** the first long BAT+ trace went around the OLED and formed a "wall" that blocked other routes. Look at the ratsnest first and consider moving or rotating parts.
- **Islands in the copper pour:** when a trace closes a channel, some GND pads are cut off from the rest of the ground. Islands often came from loops where a net returned to the same ESP connector. They were fixed by moving traces and parts. Some of the fixes, such as moving J6 right and rotating the buzzer, were my own ideas.
- **A component's internal connection as a bridge:** the button's same-numbered legs are internally connected, so the button works as a bridge without a jumper. The solution has to be justified and checked with a multimeter.
- **Updating a footprint from the library** recreates its pads, so DRC exclusions have to be redone.

## Mechanics

- **A cantilevered module vibrates.** An IMU held by one pin header acts like a cantilever beam, and the accelerometer measures its own vibration too. Fixing it at both ends matters for the measurement, not just mechanically.
- **A bolted joint holds by clamping force, not by a tight hole.** A clearance hole is normal practice in mechanical engineering (e.g. 3.2 mm for M3). The module's exact position is set by the soldered pin header.
- **The underside of a milled board is bare copper.** Anything that touches it (nuts, washers, towers) has to be designed with that in mind.

## Way of working

- **Test before soldering.** Rev A was used for fit checks and measurements without soldering the modules, so the same modules can move to rev B. The firmware is tested on a breadboard.
- **Iterate by revision.** A new board was not made for a single fix. Findings were collected and all fixes went into rev B at once.
- **Know when to stop.** Correcting the TP4056 model in SolidWorks took hours without results. The accuracy needed for the enclosure had already been reached, so the work moved to another approach (a script-generated model).
