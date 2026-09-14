#!/usr/bin/env python3
"""Generate printable STLs for the LUNA body kit. Units: millimetres."""
from __future__ import annotations

import math
import os
import struct
import zipfile

OUT = "/workspace/public/prints"


def tri(faces, a, b, c):
    ax, ay, az = a
    bx, by, bz = b
    cx, cy, cz = c
    ux, uy, uz = bx - ax, by - ay, bz - az
    vx, vy, vz = cx - ax, cy - ay, cz - az
    nx = uy * vz - uz * vy
    ny = uz * vx - ux * vz
    nz = ux * vy - uy * vx
    n = math.sqrt(nx * nx + ny * ny + nz * nz) or 1.0
    faces.append(((nx / n, ny / n, nz / n), a, b, c))


def quad(faces, a, b, c, d):
    tri(faces, a, b, c)
    tri(faces, a, c, d)


def box(faces, x0, x1, y0, y1, z0, z1):
    p = {
        "a": (x0, y0, z0),
        "b": (x1, y0, z0),
        "c": (x1, y1, z0),
        "d": (x0, y1, z0),
        "e": (x0, y0, z1),
        "f": (x1, y0, z1),
        "g": (x1, y1, z1),
        "h": (x0, y1, z1),
    }
    quad(faces, p["a"], p["b"], p["c"], p["d"])
    quad(faces, p["e"], p["h"], p["g"], p["f"])
    quad(faces, p["a"], p["e"], p["f"], p["b"])
    quad(faces, p["d"], p["c"], p["g"], p["h"])
    quad(faces, p["a"], p["d"], p["h"], p["e"])
    quad(faces, p["b"], p["f"], p["g"], p["c"])


def cylinder(faces, r, z0, z1, segs=48, cx=0.0, cy=0.0, caps=True):
    top = []
    bot = []
    for i in range(segs):
        a = 2 * math.pi * i / segs
        x, y = cx + r * math.cos(a), cy + r * math.sin(a)
        bot.append((x, y, z0))
        top.append((x, y, z1))
    for i in range(segs):
        j = (i + 1) % segs
        quad(faces, bot[i], bot[j], top[j], top[i])
    if caps:
        c0 = (cx, cy, z0)
        c1 = (cx, cy, z1)
        for i in range(segs):
            j = (i + 1) % segs
            tri(faces, c0, bot[j], bot[i])
            tri(faces, c1, top[i], top[j])


def frame_plate(faces, w, h, t, hole_w, hole_h):
    """XY plate centered on origin, hole through Z."""
    x0, x1 = -w / 2, w / 2
    y0, y1 = -h / 2, h / 2
    hx0, hx1 = -hole_w / 2, hole_w / 2
    hy0, hy1 = -hole_h / 2, hole_h / 2
    # four bars around the hole
    box(faces, x0, hx0, y0, y1, 0, t)  # left
    box(faces, hx1, x1, y0, y1, 0, t)  # right
    box(faces, hx0, hx1, y0, hy0, 0, t)  # bottom
    box(faces, hx0, hx1, hy1, y1, 0, t)  # top


def write_binary_stl(path, faces, name=b"luna"):
    buf = bytearray()
    buf.extend(name.ljust(80, b"\0")[:80])
    buf.extend(struct.pack("<I", len(faces)))
    for n, a, b, c in faces:
        buf.extend(struct.pack("<3f", *n))
        buf.extend(struct.pack("<3f", *a))
        buf.extend(struct.pack("<3f", *b))
        buf.extend(struct.pack("<3f", *c))
        buf.extend(struct.pack("<H", 0))
    with open(path, "wb") as f:
        f.write(buf)
    print(path, len(faces), "tris", os.path.getsize(path), "bytes")


def make_base():
    f = []
    # floor
    cylinder(f, 72, 0, 5, segs=64)
    # rim wall
    segs = 64
    r0, r1 = 68, 72
    z0, z1 = 5, 20
    for i in range(segs):
        a0 = 2 * math.pi * i / segs
        a1 = 2 * math.pi * (i + 1) / segs
        p00 = (r0 * math.cos(a0), r0 * math.sin(a0), z0)
        p01 = (r0 * math.cos(a1), r0 * math.sin(a1), z0)
        p10 = (r1 * math.cos(a0), r1 * math.sin(a0), z0)
        p11 = (r1 * math.cos(a1), r1 * math.sin(a1), z0)
        q00 = (r0 * math.cos(a0), r0 * math.sin(a0), z1)
        q01 = (r0 * math.cos(a1), r0 * math.sin(a1), z1)
        q10 = (r1 * math.cos(a0), r1 * math.sin(a0), z1)
        q11 = (r1 * math.cos(a1), r1 * math.sin(a1), z1)
        quad(f, p10, p11, q11, q10)  # outer
        quad(f, p01, p00, q00, q01)  # inner
        quad(f, q10, q11, q01, q00)  # top
    # servo island
    box(f, -21, 21, -11, 11, 5, 8)
    # four servo posts
    for x, y in ((-18, -8), (18, -8), (-18, 8), (18, 8)):
        cylinder(f, 3.2, 8, 18, segs=16, cx=x, cy=y)
    # USB-C dimple at rear
    cylinder(f, 2.0, 8, 12, segs=16, cx=0, cy=-62)
    return f


def make_head_front():
    f = []
    frame_plate(f, 118, 42, 3.2, 102, 28)
    # camera bump ring
    cylinder(f, 6, 3.2, 8, segs=24, cx=0, cy=16)
    cylinder(f, 3.2, 8, 10, segs=16, cx=0, cy=16)
    # side walls
    box(f, -59, -56.5, -21, 21, 0, 22)
    box(f, 56.5, 59, -21, 21, 0, 22)
    box(f, -59, 59, 18.5, 21, 0, 22)
    box(f, -59, 59, -21, -18.5, 0, 22)
    return f


def make_head_back():
    f = []
    box(f, -59, 59, -21, 21, 0, 2.8)
    box(f, -59, -56.5, -21, 21, 0, 22)
    box(f, 56.5, 59, -21, 21, 0, 22)
    box(f, -59, 59, 18.5, 21, 0, 22)
    box(f, -59, 59, -21, -18.5, 0, 22)
    # USB slot lips
    box(f, -6, 6, -21, -18.5, 8, 16)
    # screw bosses
    for x, y in ((-50, -14), (50, -14), (-50, 14), (50, 14)):
        cylinder(f, 4, 2.8, 12, segs=16, cx=x, cy=y)
    return f


def make_arm_lower():
    f = []
    box(f, -6, 6, 0, 118, 0, 8)
    box(f, -10, 10, 0, 16, 0, 8)
    box(f, -10, 10, 102, 118, 0, 8)
    cylinder(f, 4.5, 0, 8, segs=20, cx=0, cy=8)
    cylinder(f, 4.5, 0, 8, segs=20, cx=0, cy=110)
    # rubber-band peg
    cylinder(f, 2.2, 8, 14, segs=12, cx=0, cy=24)
    return f


def make_arm_upper():
    f = []
    box(f, -6, 6, 0, 108, 0, 8)
    box(f, -10, 10, 0, 16, 0, 8)
    box(f, -10, 10, 92, 108, 0, 8)
    cylinder(f, 4.5, 0, 8, segs=20, cx=0, cy=8)
    cylinder(f, 4.5, 0, 8, segs=20, cx=0, cy=100)
    return f


def make_elbow():
    f = []
    cylinder(f, 11, 0, 28, segs=36)
    cylinder(f, 3.2, -1, 29, segs=16)  # axle hint (solid; drill 3.2 after print)
    return f


def make_bezel():
    f = []
    frame_plate(f, 110, 36, 2.2, 100, 26)
    box(f, -55, 55, -18, -16, 0, 6)
    box(f, -55, 55, 16, 18, 0, 6)
    return f


def main():
    os.makedirs(OUT, exist_ok=True)
    parts = {
        "luna_base.stl": make_base(),
        "luna_head_front.stl": make_head_front(),
        "luna_head_back.stl": make_head_back(),
        "luna_arm_lower.stl": make_arm_lower(),
        "luna_arm_upper.stl": make_arm_upper(),
        "luna_elbow_drum.stl": make_elbow(),
        "luna_bezel.stl": make_bezel(),
    }
    paths = []
    for name, faces in parts.items():
        path = os.path.join(OUT, name)
        write_binary_stl(path, faces)
        paths.append(path)
    zpath = os.path.join(OUT, "luna-body.zip")
    with zipfile.ZipFile(zpath, "w", zipfile.ZIP_DEFLATED) as z:
        for p in paths:
            z.write(p, os.path.basename(p))
    print("zip", zpath)


if __name__ == "__main__":
    main()
