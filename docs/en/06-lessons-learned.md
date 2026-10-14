# 6. Lessons learned

[← Back](../../README.md)

Observations and mistakes from the design process. Photos of each stage are in [`images/`](../../images/).

## Schematic

- **Wrong symbol:** an 8-pin symbol was first picked for the OLED, which only has 4 pins. Fixed by changing the symbol.
- **ERC errors on power pins:** KiCad doesn't know that a module's power pin is driven by an external source. Adding PWR_FLAG markers to the power nets cleared the errors.
- **OLED pin order** varies by manufacturer. It must be checked on the physical module rather than trusting the symbol.

## Footprints

- Some components first got the wrong footprints by mistake. They were corrected, and the footprints were checked as a list before moving to the PCB.
- Module footprints only show the pin headers. The real module size has to be drawn as user lines, otherwise overlaps aren't visible.

## PCB

- **Label net prefix:** KiCad adds a "/" prefix to label-named nets. Without it a net class rule doesn't match the right net.
- **Grid origin:** exact placement with *Position Relative To* (Shift+P) only works if the grid origin is in the right place. A wrong origin put parts in the wrong positions.
- **Courtyards:** DRC catches overlapping courtyards and courtyards going over the board edge. Because of this the ESP was moved 0.5 mm and the resistor column spacing increased to 3.5 mm.
- **Routing order:** a long power trace routed first can block every other route. Look at the ratsnest first and consider moving or rotating parts to reduce crossings.
- **Mounting holes doing double duty:** the OLED's mounting holes also fix the top of the board to the enclosure.

## General

- Tie the board size to the enclosure. The board was lengthened by 2 mm so the buzzer fits directly on it, so no separately wired buzzer was needed, which is more convenient in use and looks tidier.
- Using ready-made modules simplified the board enough to make it single-sided and mill it in-house.
