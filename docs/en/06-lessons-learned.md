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

Pins were chosen freely while drawing the schematic, but on the PCB they caused crossings and long detours. Thanks to the ESP32's GPIO matrix, I2C and digital signals can be routed to almost any pin, so the pin order was changed to match the order of the parts on the board. The change was made in the schematic, the PCB and the firmware. Constraints still have to be checked: ADC channels, wake-up pins, strapping pins and USB pins. The same method was used again when the board was redesigned for the XIAO ESP32-C6.

## Bring-up and fault finding

- **Check a module footprint's pin order against the real module, and against the side it is mounted from.** The IMU footprint was the mirror image of the GY-521's real pin order. Mounting a module from the other side mirrors it again.
- **A continuity test against the schematic does not find a footprint error.** The traces followed the schematic perfectly; the error was in the physical order of the pads. Measure all the way to the module's printed pin names.
- **A power LED only tells that there is voltage.** The IMU's LED lit through a protection diode even though the sensor's supply was on the wrong pin.
- **Fault isolation by elimination:** the OLED answered on the same bus, so software and the bus could be ruled out before touching the hardware.
- **Reading the bus lines at rest is a fast short-circuit test.** SDA and SCL must both read 1 at rest. SDA = 1, SCL = 0 pointed straight to SCL being shorted to ground, without a multimeter.
- **Check for solder bridges after re-soldering.** On the GY-521, GND and SCL are neighbouring pins.
- **Clones can differ from the original.** The IMU answers WHO_AM_I = 0x72 instead of 0x68, and ready-made libraries can reject it. Reading the registers directly avoids the dependency.
- **Pins that the firmware does not control need a defined state.** The active buzzer sounds during charging and program upload because its control pin floats. A pull-down resistor fixes it in the next revision.
- **Do not force a difficult rework.** Replacing a 0603 resistor on the TP4056 module did not succeed by hand. Changing to a microcontroller board with a suitable built-in charger was cleaner than continuing to rework the module.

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
- **Measure the real part before finalising the space for it.** The battery was first estimated at about 6 mm thick; the real thickness is 7.5 mm. The planned 2 mm foam pad did not fit.
- **A short-travel switch leaves a small tolerance window.** The tact switch moves only 0.25 mm, which is about the same as FDM dimensional variation. The plunger flange, the tower height and the switch height form a tolerance stack, and the first plunger jammed. Such parts are best iterated with quick test prints.
- **Check the direction of a correction.** One OLED window correction moved the window the wrong way. A correction should be written relative to a named face of the part, and checked in the assembly before printing.
- **Heat-set inserts instead of nuts.** Inserts gave a cleaner design and a thread that tolerates repeated opening. A stepped hole works as a repeatable depth stop when pressing them in.

## Way of working

- **Test before soldering.** The first board was used for fit checks and measurements without soldering the modules. The firmware was tested step by step on the assembled board with separate test sketches (T01–T04) before the full measurement firmware.
- **Iterate by revision.** A new board was not made for a single fix. The IMU error was fixed on the existing board, and the findings are collected for the next revision.
- **Know when to stop.** Correcting a downloaded TP4056 model in SolidWorks took hours without results. The accuracy needed for the enclosure had already been reached, so the work moved to another approach.
