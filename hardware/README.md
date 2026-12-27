# Hardware — the in-wall keypad

The printed and cut parts for mounting the reference panel in a wall, and the
mechanical reference they were designed against.

The reference build is the **ws43 stack**: a Waveshare
ESP32-P4-WIFI6-Touch-LCD-4.3 with NuVoxel's
[PoE backbox board](https://github.com/nuvoxel/poe-backbox) plugged onto its
40-pin back header. The same stack is the basis of the
[NuVoxel Panel](https://github.com/nuvoxel/panel) (a desk and machine-mounted
enclosure, in that repository) and the NuVoxel Shelf. This folder holds only
what is specific to putting it in a wall.

## What is here

| Path | What it is |
|---|---|
| [`enclosure/`](enclosure/) | The in-wall enclosure, revision v21: four parts as STL, and the light guide as DXF for laser cutting. |
| [`reference/waveshare-esp32-p4-touch-lcd-4.3.step`](reference/waveshare-esp32-p4-touch-lcd-4.3.step) | A STEP model of the Waveshare panel. NuVoxel modelled it from the board because Waveshare does not publish one; it is not a Waveshare file. Check it against your own board before you rely on it. |
| [`reference/poe-backbox-revC-outline.dxf`](reference/poe-backbox-revC-outline.dxf) | The outline of the PoE backbox board, Rev C (102.5 × 64.0 mm). |
| [`reference/WS43-MECHANICAL.md`](reference/WS43-MECHANICAL.md) | Measured dimensions of the back of the panel: outline, standoffs, header, and what sticks up. |
| [`reference/WS43-J3-PINOUT.md`](reference/WS43-J3-PINOUT.md) | The panel's 40-pin back header, pin by pin, and which pins the backbox board uses. |
| [`parts.csv`](parts.csv) | The parts list. |

The backbox board itself — KiCad project, fab files, pinout and known issues —
is in its own repository, [nuvoxel/poe-backbox](https://github.com/nuvoxel/poe-backbox),
because the keypad, the Panel and the Shelf all use it.

## Enclosure parts (v21)

| File | Qty | Size (mm) | How it is made |
|---|---|---|---|
| `ws43stack-v21-case.stl` | 1 | 73.60 × 121.20 × 14.29 | Printed. The bezel and side wall around the stack. |
| `ws43stack-v21-lightguide.stl` / `.dxf` | 1 | 73.60 × 121.20 × 3.00 | Clear. Printed in clear PETG for fit samples; flat, so it can be laser cut from 3 mm clear sheet. |
| `ws43stack-v21-backplate.stl` | 1 | 70.00 × 117.60 × 2.00 | Printed. The backing plate that the panel's standoff screws pass through. |
| `ws43stack-v21-bracket.stl` | 1 | 73.10 × 120.70 × 4.00 | Printed. Screws to a US single-gang box and snaps over the backing plate. |

Sizes are the bounding boxes of the files. The panel runs portrait.

## How it goes together

- **One set of screws clamps everything.** The panel has four M2.5 tapped
  standoffs on its back, on a 92.0 × 50.0 mm rectangle. Screws go in from the
  back, through the backing plate and the window in the light guide, into those
  standoffs.
- **The light guide is located, not screwed.** Four tabs reach in from the edge
  of its window and stop short of the screws.
- **The halo** is 24 side-emitting LEDs around the edge of the backbox board.
  They shine into the inner edge of the light guide, which leaves 0.5 mm of
  clearance to every LED.
- **The bracket** carries the wall mounting: a hole and a slot on 83.34 mm
  centres, the US single-gang device spacing. It snaps over the backing plate
  with a rim bead, and there is a 10 mm pry gap on the bottom edge for getting
  it off again.
- **Board-to-board gap.** The design assumes a 1.0 mm washer on each standoff,
  between the panel and the backbox board, for a 5.45 mm gap.

The case is sized for the Rev C backbox board at its full 64.0 mm width. The
Rev D files in the board's repository are 1.7 mm narrower and were never
fabricated.

## Status

This is revision v21 of a design that is still being fitted. The models were
checked against measured boards, but treat the first print as a fit sample:
print the light guide in clear PETG before cutting one. If a dimension is off
on your parts, open an issue with what you measured.

## Backbox board, Rev C: read the known issues

On Rev C boards the Ethernet PHY can start in a loopback test mode, which makes
a managed switch block the port: the link comes up but no traffic passes. The
firmware clears this at every boot, and has since the 2026.09.03 release. Do
not run older firmware on a wired Rev C board.

That is one of several Rev C faults. Others need a hardware fix before the
stack closes safely: the RJ45's pins must be trimmed and insulated so they clear
the panel's shield can, and the halo needs a pull-down before the board is
powered over PoE without a panel. The full list, and what the planned Rev E
changes, is in the board's
[KNOWN-ISSUES.md](https://github.com/nuvoxel/poe-backbox/blob/main/docs/KNOWN-ISSUES.md).

## License

Apache-2.0, like the rest of this repository. See [LICENSE](../LICENSE).
