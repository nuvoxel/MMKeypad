# ws43 — back-side mechanical reference

Dimensions of the back of the Waveshare ESP32-P4-WIFI6-Touch-LCD-4.3 (the
"ws43"), which is the side the PoE backbox board mates to. Measured with
calipers on real boards and checked against Waveshare's own dimension drawing.

Frame: units are mm. The origin is near the board centre. **+Z points out of the
back of the board**; the back face of the PCB is Z = 0 and the display is at −Z.

## Features

| Feature | Centre (X, Y) | Extent (X × Y) | Z | Notes |
|---|---|---|---|---|
| PCB outline | (−2.55, 0) | 102.5 × 60.0 | −1.6 → 0 | Square corners, 1.6 mm thick |
| 40-pin header (J3) | (4.87, −26.00) | 50.8 × 5.0 | 0 → +4.2 | 2 × 20 at 2.54 mm; stands 4.2 mm proud of the back |
| Standoff 0 | (43.45, 25.00) | 5 mm boss | 0 → +4.45 | Tapped M2.5 |
| Standoff 1 | (−48.55, −25.00) | 5 mm boss | 0 → +4.45 | Tapped M2.5 |
| Standoff 2 | (−48.55, 25.00) | 5 mm boss | 0 → +4.45 | Tapped M2.5 |
| Standoff 3 | (43.45, −25.00) | 5 mm boss | 0 → +4.45 | Tapped M2.5 |
| USB-C #1 (native) | (−51.30, 8.60) | on the left edge | −1.2 → +3.2 | Keep clear |
| USB-C #2 (UART) | (−51.30, −8.60) | on the left edge | −1.2 → +3.2 | Keep clear |
| ESP32-P4 shield can | (0.0, 6.2) in the STEP's frame | 17.8 × 21.8 | 0 → +2.92 | Height measured; size and position taken from Waveshare's drawing, good to about 1 mm. Easy to miss: it is not in most models of this board |
| Inductors and FPC connectors | see the STEP | | not measured | Five bodies named "approx" in the STEP: position from the drawing, heights are placeholders (2 to 3 mm) until measured |
| RTC coin cell | (36.20, −26.75) | | | Marks the pin-1 end of the header |
| Battery connector | (−25.80, −26.50) | | | Marks the pin-40 end of the header |

The standoff holes form a **92.0 × 50.0 mm** rectangle: 5.25 mm in from the left
and right edges and 5.00 mm in from the top and bottom. Use Ø2.7 mm clearance
holes for the M2.5 screws.

## The 40-pin header

- The body runs from X = −20.53 to X = +30.27 (50.8 mm). Pin 1 is centred near
  X = +29.0 and pin 40 near X = −19.26.
- The two rows are at Y = −27.23 (outer, toward the board edge) and Y = −24.77
  (inner). Row spacing is 2.54 mm.
- **Pin 1 is at the high-X end, by the RTC cell.** Pin 40 is at the low-X end,
  by the battery connector. The odd pins are on the outer row.

## Designing something that mates to the back

- A board that plugs onto the header sits face-down, so its socket is mirrored
  relative to this view. Check in 3D that pin 1 lands on pin 1.
- Sharing the four standoff positions lets the same screws hold both boards.
- Stay clear of the two USB-C ports on the left edge (X < −47, Y between ±4 and
  ±13).
- **Mind the shield can.** The mating board's face sits 4.45 mm above the back
  of the ws43, and the shield can takes 2.92 mm of that. Anything protruding
  from the mating face over the can must stay under about 1.5 mm.
