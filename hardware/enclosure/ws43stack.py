#!/usr/bin/env python3
"""Case and light guide of the in-wall keypad, for the Rev C and Rev E backbox boards.

    pip install cadquery ezdxf
    python3 ws43stack.py            # writes the STEP, STL and DXF files beside this script

The Rev C parts reproduce the v21 Fusion design. For Rev C only the STEP files are
written: its STL and DXF files are the originals. The backing plate and the bracket
are the same for both boards and are not generated here.

Frame, in mm: X is the short side, Y the long side, Z points at the person in front of
the wall. Z = 0 is the back face of the display's PCB. A point (x, y) of the KiCad board
is at X = 82 - y, Y = 121.70 - x.
"""
from pathlib import Path
import cadquery as cq

W, H, R_OUT = 73.60, 121.20, 5.2      # outer size, both boards
Z_FRONT, LIP = 7.31, 1.00             # front face; depth of the pocket for the 1 mm glass
GLASS_W, GLASS_H, R_GLASS = 67.00, 114.60, 1.9
POCKET = (-32.70, 32.00, -55.80, 55.80)   # cavity behind the glass: x0, x1, y0, y1
R_POCKET = 1.5
GUIDE_T = 3.00
PCB_T = 1.60
STANDOFF = 4.45

REVS = {
    # washer: spacer on each of the panel's standoffs
    # window_x0: the window edge beside the 40-pin connector, 0.5 mm outside the LEDs there
    # relief: room in the case wall for Rev C's wider board (x0, y0, y1, height)
    # bumps: room for parts at the board edge (x1, y0, y1)
    "revC": dict(washer=1.0, window_x0=-32.845, relief=(-34.40, -54.20, 49.10, 1.98),
                 bumps=[(29.81, 32.99, 37.41), (29.71, 18.39, 25.31)]),
    "revE": dict(washer=1.5, window_x0=-30.545, relief=None, bumps=[]),
}
WINDOW_X1, WINDOW_Y0, WINDOW_Y1 = 29.50, -52.45, 47.35
# Locating tabs, pointing at the screws at (+-25, -48.55) and (+-25, 43.45): x0, x1, y0, y1
TABS = [(-26.60, -23.40, -52.45, -50.00), (23.40, 26.60, -52.45, -50.00),
        (-27.25, -22.75, 44.90, 47.35), (22.65, 27.35, 44.90, 47.35)]


def z_back(rev):
    """Back edge of the case, where the light guide starts: 0.07 mm short of the board's
    back face, so the screws pinch the board."""
    return -(STANDOFF + REVS[rev]["washer"] + PCB_T - 0.07)


def box(x0, x1, y0, y1, z0, z1):
    return cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))


def outer(z0, z1):
    return box(-W / 2, W / 2, -H / 2, H / 2, z0, z1).edges("|Z").fillet(R_OUT)


def case(rev):
    zb = z_back(rev)
    s = outer(zb, Z_FRONT)
    s = s.cut(box(*POCKET, zb - 1, Z_FRONT + 1).edges("|Z").fillet(R_POCKET))
    s = s.cut(box(-GLASS_W / 2, GLASS_W / 2, -GLASS_H / 2, GLASS_H / 2,
                  Z_FRONT - LIP, Z_FRONT + 1).edges("|Z").fillet(R_GLASS))
    if REVS[rev]["relief"]:
        x0, y0, y1, h = REVS[rev]["relief"]
        s = s.cut(box(x0, 0, y0, y1, zb - 1, zb + h))
    return s


def lightguide(rev):
    r, z1 = REVS[rev], z_back(rev)
    z0 = z1 - GUIDE_T
    win = box(r["window_x0"], WINDOW_X1, WINDOW_Y0, WINDOW_Y1, z0 - 1, z1 + 1)
    for x1, y0, y1 in r["bumps"]:
        win = win.union(box(0, x1, y0, y1, z0 - 1, z1 + 1))
    for t in TABS:
        win = win.cut(box(*t, z0 - 1, z1 + 1))
    return outer(z0, z1).cut(win)


def main():
    here = Path(__file__).resolve().parent
    for rev in REVS:
        for name, part in (("case", case(rev)), ("lightguide", lightguide(rev))):
            base = here / f"ws43stack-v21-{rev}-{name}"
            cq.exporters.export(part, f"{base}.step")
            if rev != "revC":
                cq.exporters.export(part, f"{base}.stl", tolerance=0.01, angularTolerance=0.1)
                if name == "lightguide":
                    cq.exporters.exportDXF(part.translate((0, 0, -z_back(rev))).faces(">Z").wires(), f"{base}.dxf", doc_units=4)
            b = part.val().BoundingBox()
            print(f"{base.name}: {b.xlen:.2f} x {b.ylen:.2f} x {b.zlen:.2f}, Z {b.zmin:.2f} to {b.zmax:.2f}")


if __name__ == "__main__":
    main()
