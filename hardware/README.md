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

![The enclosure for each board revision, exploded and seen from the back](../docs/img/enclosure-revC-revE.png)

## Which files do I need?

To tell the boards apart: Rev C is 64 mm wide and has a USB-C connector in the
middle; Rev E is 60 mm wide and has none. Print one of each part:

| Part | Rev C board | Rev E board |
|---|---|---|
| Case | `ws43stack-v21-revC-case` | `ws43stack-v21-revE-case` |
| Light guide | `ws43stack-v21-revC-lightguide` | `ws43stack-v21-revE-lightguide` |
| Backing plate | `ws43stack-v21-backplate` | the same file |
| Wall bracket | `ws43stack-v21-bracket` | the same file |
| Washer on each standoff, between the boards | 1.0 mm | 1.5 mm |

The [Rev E board](https://github.com/nuvoxel/poe-backbox/blob/main/docs/REV-E.md)
has not been ordered yet, so its parts have been checked only on the computer.
Treat a first print as a fit sample.

## What is here

| Path | What it is |
|---|---|
| [`enclosure/`](enclosure/) | The in-wall enclosure, revision v21, for Rev C and Rev E boards: every part as STL, the case and light guide also as STEP, and the light guide as DXF for laser cutting. |
| [`enclosure/ws43stack.py`](enclosure/ws43stack.py) | The case and light guide as a parametric [CadQuery](https://cadquery.readthedocs.io/) script. Change a dimension and run it to get new files. |
| [`reference/waveshare-esp32-p4-touch-lcd-4.3.step`](reference/waveshare-esp32-p4-touch-lcd-4.3.step) | A STEP model of the Waveshare panel. NuVoxel modelled it from the board because Waveshare does not publish one; it is not a Waveshare file. Check it against your own board before you rely on it. |
| [`reference/poe-backbox-revC-outline.dxf`](reference/poe-backbox-revC-outline.dxf) | The outline of the PoE backbox board, Rev C (102.5 × 64.0 mm). |
| [`reference/poe-backbox-revE-outline.dxf`](reference/poe-backbox-revE-outline.dxf) | The outline of the Rev E board (102.5 × 60.0 mm). |
| [`reference/WS43-MECHANICAL.md`](reference/WS43-MECHANICAL.md) | Measured dimensions of the back of the panel: outline, standoffs, header, and what sticks up. |
| [`reference/WS43-J3-PINOUT.md`](reference/WS43-J3-PINOUT.md) | The panel's 40-pin back header, pin by pin, and which pins the backbox board uses. |
| [`parts.csv`](parts.csv) | The parts list. |

The backbox board itself — KiCad project, fab files, pinout and known issues —
is in its own repository, [nuvoxel/poe-backbox](https://github.com/nuvoxel/poe-backbox),
because the keypad, the Panel and the Shelf all use it.

## Enclosure parts (v21)

| File | Qty | Size (mm) | How it is made |
|---|---|---|---|
| `ws43stack-v21-revC-case` | 1 | 73.60 × 121.20 × 14.29 | Printed. The bezel and side wall around the stack. |
| `ws43stack-v21-revE-case` | 1 | 73.60 × 121.20 × 14.79 | The same for Rev E: 0.5 mm deeper, for the larger gap between the boards. |
| `ws43stack-v21-revC-lightguide`, `ws43stack-v21-revE-lightguide` | 1 | 73.60 × 121.20 × 3.00 | Clear. Printed in clear PETG for fit samples; flat, so it can be laser cut from 3 mm clear sheet. |
| `ws43stack-v21-backplate.stl` | 1 | 70.00 × 117.60 × 2.00 | Printed. The backing plate that the panel's standoff screws pass through. |
| `ws43stack-v21-bracket.stl` | 1 | 73.10 × 120.70 × 4.00 | Printed. Screws to a US single-gang box and snaps over the backing plate. |

Sizes are the bounding boxes of the files. The panel runs portrait.

The outside is the same for both boards, so the same bracket and backing plate
fit. What differs on Rev E: the case is 0.5 mm deeper, it loses the pocket that
made room for Rev C's wider board, and the light guide's window is 2.3 mm
narrower on the 40-pin side, because that row of LEDs moved in with the board
edge. The backing plate has two openings that Rev E does not use.

In the original v21 exports (the Rev C light guide STL, the backing plate and,
for Rev E, the bracket) the parts do not line up when you load them together.
Move the Rev C light guide and the backing plate 1.0 mm back (−Z). For Rev E,
move the backing plate 1.5 mm and the bracket 0.5 mm back. Each part is right on
its own, so this does not matter for printing.

## How it goes together

The backbox board plugs onto the 40-pin header on the back of the panel. Unplug
the USB and network cables before you fit or remove it; the panel in this photo
still has its USB cable in.

![A Rev C backbox board being lined up with the panel's 40-pin header](../docs/img/backbox-plugging-in.jpg)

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
- **Board-to-board gap.** On Rev C, a 1.0 mm washer on each standoff, between the
  panel and the backbox board, gives a 5.45 mm gap. On Rev E the spacer is
  1.5 mm, for 5.6 to 5.95 mm depending on the standoffs.

The Rev C case takes the board at its full 64.0 mm width.

## Status

**Rev C:** revision v21 of a design that is still being fitted. The models were
checked against measured boards, but treat the first print as a fit sample:
print the light guide in clear PETG before cutting one. If a dimension is off
on your parts, open an issue with what you measured. In the model, one corner of
the J7 pin header comes within the rounded corner of the bracket's opening by
under 1 mm; file that corner back if it touches.

**Rev E:** made for a board that has not been ordered yet. Every part on the board's
back was checked against the four enclosure parts at gaps of 5.6 and 5.95 mm, and
none touched. Part heights came from datasheets and models, and were estimated for
some small parts. Nothing has been printed.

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
