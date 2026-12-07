# 5. Enclosure

[← Back](../../README.md)

The enclosure is designed by the author in **SolidWorks** (student licence) and 3D-printed (FDM). SolidWorks was chosen instead of Siemens NX for practice, to gain experience with both. A metal spring clip on the lid holds the device on the waistband.

> **Status 7 Dec 2026:** the first prototype was printed and assembled on 30 November 2026. The PCB and lid fit, and all lid screws engage the heat-set inserts correctly. Two issues remain open: the OLED is not aligned with its window, and the button plunger binds under pressure. Corrections have been modelled (enclosure v7, lid v5, plunger v5) and will be verified in the next print. See [Known issues](#known-issues-in-the-prototype).

| | |
|---|---|
| ![Finished device from the front, OLED on](../../images/07_syksy_2026/69_valmis_kotelo_edesta.jpg) | ![Finished enclosure from the side, metal belt clip](../../images/07_syksy_2026/70_valmis_kotelo_sivulta_klipsi.jpg) |
| *Assembled prototype from the front. The display text continues behind the left edge of the window, which shows the window alignment issue (see [known issues](#known-issues-in-the-prototype)).* | *Side profile: lid with its screws and the metal spring clip fastened to the lid.* |

![Milled PCB from the copper side, printed enclosure and lid](../../images/07_syksy_2026/68_jyrsitty_levy_ja_tulostettu_kotelo.jpg)

*Printed enclosure and lid with the milled board from the copper side. The enclosure shows the OLED window, PCB and corner towers, partition wall, buzzer sound holes and USB-C opening; the lid shows the clip mount.*

| | |
|---|---|
| Outer dimensions | **52.5 × 85 × 17.8 mm** (enclosure 14.0 mm + lid) |
| Wall | 2.0 mm |
| Parts | enclosure base, lid, button plunger, metal belt clip |
| Material | PLA or PETG (PETG preferred for screw towers because it creeps less) |
| Wearing position | lid against the body, long side horizontal, display and button facing out |

## From concept model to own design

An early concept model (base, lid, hinged plastic clip, plunger) was made in October to explore the requirements: fastening, button mechanism, clip and wearing position. It is kept in [`hardware/cad/`](../../hardware/cad/README.md) and shown in the images on this page. It was used as an idea bank only. The final enclosure was modelled from scratch by the author in SolidWorks, using the PCB's KiCad STEP export as the reference.

![Concept model: OLED window, button crater, buzzer sound holes](../../images/06_kotelo/58_kotelo_kansi_edesta.png)

*Concept model from October 2026.*

## Assembly model

1. **PCB 3D model from KiCad:** *File → Export → STEP*, with the grid origin as origin (top-left corner of the board), so coordinates match KiCad.
2. **Modules** (microcontroller, IMU, OLED) were added as 3D models on top of the pin headers so the heights are realistic.
3. **The whole assembly** (PCB, modules, enclosure, lid, screws, inserts, nuts and spacers) was checked for collisions and clearances. The stack-up below comes from that check.

![PCB with modules in SolidWorks](../../images/06_kotelo/60_piirilevy_moduulit_3d.png)

### Checking the models
Downloaded 3D models did not always match the real parts, so every model was checked by measuring (Measure). For example, a downloaded ESP32-C3 model had a row spacing of 18 mm instead of the real 15.24 mm, and KiCad's buzzer model was Ø 12 × 9.5 mm instead of the real Ø 13.8 × 7.5 mm. Models that did not match were redrawn from the manufacturer's dimensions or the PCB footprint.

In SolidWorks, open STEP files with *3D Interconnect* turned off (*Tools → Options → System Options → Import*). Otherwise the imported parts can't be edited.

## Layout

- **Display side (enclosure base):** OLED window with a 1 mm outward chamfer and a frame around the display, the button recess, and the buzzer's sound holes.
- **Inside:** the PCB at the USB-C end, the battery compartment at the other end, separated by a partition wall and ribs. The battery compartment is 7.9 mm deep for the 7.5 mm battery.
- **Lid side (against the body):** belt clip, screw heads countersunk in the lid, and pockets on the inside of the lid for the IMU and OLED screw heads and nuts and for the pin header ends.
- **End wall:** USB-C opening for the XIAO (9.44 × 3.6 mm) for charging and programming without opening the enclosure.

The PCB's centre is not the enclosure's centre (the board is at one end and the battery at the other), which was taken into account when placing the clip.

## Fastening

### Lid → enclosure: heat-set inserts
The lid is fastened with **5 × M2 × 8 ISO 7380** screws into **M2 × 4 × 3 heat-set threaded inserts** in five towers: three PCB towers and two corner towers at the battery end. The PCB is clamped between the PCB towers and spacers on the inside of the lid.

The first plan (October) was through-bolting with M2.5 screws and nuts in hexagonal pockets on the outside of the base. It was replaced with heat-set inserts because:
- the thread is in brass, so the enclosure can be opened repeatedly without wearing the plastic
- there are no loose nuts or pockets on the display side
- the joint is cleaner and more professional

Each insert sits at the bottom of a stepped hole, which acts as a repeatable depth stop. With a soldering iron the insert is pressed slowly to the bottom; molten plastic rises up and any rim is cleaned off the tower top. The screw length is chosen so that the screw tip stays inside the insert with about 2.8 mm of thread engagement.

**Result in the prototype:** all five screws engage correctly and the lid closes as designed.

### Modules → PCB
- OLED: 4 × M2 × 8 nylon screws, spacers and nuts. Nylon because the copper side of the board is bare.
- IMU: 2 × M3 × 8 screws, spacers and nuts. A sensor hanging from one pin header would vibrate like a cantilever and disturb the measurement.
- The screw heads and nuts on the copper side sit in shallow pockets in the lid.

## Button

The button is a separate printed plunger that runs in a guide tower in the enclosure and rests on the PCB's 6 × 6 mm push button. The button's own spring returns it. A recess around the plunger on the outside prevents accidental presses while the device is worn. There are no flexing plastic parts that would fatigue, and no PCB change is needed.

| Version | Flange | Shaft | Notes |
|---|---|---|---|
| v4 | Ø 6.5 × 1.0 mm | Ø 4.0 mm | jammed between the switch and the guide tower: the flange was thicker than the real space |
| v5 | Ø 6.5 × 0.6 mm | Ø 3.9 × 4.12 mm, total length 4.72 mm | flange thinned from the shaft side, nominal clearance 0.59 mm between flange and tower; guide hole Ø 4.2 mm |

The tact switch travel is only 0.25 mm, so the plunger length has a small tolerance window. FDM tolerances are of the same order, which is why the plunger is iterated by test prints.

## Belt clip

The clip is a metal spring clip taken from a tape measure (about €2.50). A metal clip was chosen over a printed one or a GoPro-type mount because the material is durable and the clamping force stays constant. It is fastened to the lid with an M2 × 5 screw into a heat-set insert, with a round support boss under it.

## Known issues in the prototype

### 1. OLED not aligned with its window
In the assembled prototype the display is offset from its window. The OLED is held by its own screws on the PCB, so its position relative to the enclosure depends on the PCB position, the module's own tolerances and the window position.

The window has been iterated:
- An earlier correction moved the window 2 mm towards the button, which turned out to be the wrong direction.
- **Enclosure v7:** the window's near edge is moved 2 mm towards the battery from the original position, and the far edge stays at the partition wall, because the battery compartment is behind it. The window is now 14.0 × 23.4 mm. The OLED's active area is fully visible, at most about one pixel row behind the edge of the partition wall. The frame no longer sits over the IMU.

Next step: print v7 and check the alignment against the real display. If an offset remains, measure it on the assembled device and correct the window position with that measured value.

### 2. Button binds under pressure
The plunger binds when pressed. The cause found in the plunger v4: the flange (1.0 mm) was thicker than the real space between the switch and the guide tower, so the plunger was squeezed between them. Plunger v5 has a 0.6 mm flange and a designed clearance of 0.59 mm, and the guide tower in enclosure v7 was lowered (2.22 → 1.62 mm).

Next step: print plunger v5 and enclosure v7 and test the button. If it still binds, the guide hole will be enlarged (Ø 4.2 → 4.3 mm) and the plunger length adjusted.

## Other changes in enclosure v7 and lid v5

- PCB towers 7.8 → 7.2 mm with a chamfer, PCB moved 0.6 mm towards the display side to make room under the lid.
- Common underside of the frame, partition wall and battery rib lowered to 1.5 mm (was 2.0).
- Buzzer recess Ø 14.6 × 0.55 mm, sound holes open.
- Lid: spacers Ø 5.2 mm at the PCB towers, five screw holes Ø 2.8 mm with the ISO 7380 heads about 0.1 mm below the lid surface.

## Water resistance

The target is splash and sweat resistance, like a phone, so the device can be used on a sports field in light rain. Full waterproofing is not a goal, and the device has not been tested against any IP rating.

The charging opening (USB-C) and the plunger gap are not sealed in this version. A separately bought plug can be added to the opening later, and a TPU membrane over the button.
