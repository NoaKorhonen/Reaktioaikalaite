# 5. Enclosure

[← Back](../../README.md)

The enclosure is designed and 3D-printed by the author, together with a clip for wearing the device at the hip/lower back.

The 3D model is made in **SolidWorks** (student licence). SolidWorks was chosen instead of Siemens NX for practice, to gain experience with both.

## Dimensions and layout

- Internal dimensions about **85 × 50 × 16 mm**
- PCB 47 × 60 mm, battery above the board (in the same plane, not stacked)
- The TP4056's USB-C connector in the end wall, so the enclosure doesn't need to be opened for charging
- The ESP's USB connector points up; programming is done with the lid open

## Mechanical solutions

- The OLED is mounted with M2 screws (M2×10 and nuts) and about 2.5 mm spacers. The same holes fix the top of the PCB to the enclosure.
- The board also has three M2 mounting holes of its own.
- A support post under the button keeps presses from flexing the board.
- The TP4056's USB end is supported with tape and a tight opening so the connector doesn't move when a cable is plugged in.

## Water resistance

The target is splash and sweat resistance, like a phone, so the device can be used on a sports field in light rain. Full waterproofing is not a goal.

The charging opening (USB-C) is not sealed in this version. A separately bought plug can be added later.

*TODO: enclosure CAD models, sealing, photos.*
