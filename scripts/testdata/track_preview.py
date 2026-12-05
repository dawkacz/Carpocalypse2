#!/usr/bin/env python3
"""Draw the synthetic test track (track.py) as a top-down PNG.

Usage::

    python3 scripts/testdata/track_preview.py <out.png> [pixels-per-unit]

Shows the ground materials the game gets, the checkpoint gates (numbered by
colour: the last, the finish, is white), the start grid, the opponent path graph
and every placed prop and collectible. It needs only the standard library.
"""

import math
import os
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import track  # noqa: E402

GROUND = {
    "GRASS.MAT": (0x5D, 0xBB, 0x4B), "GRASS2.MAT": (0x6C, 0xCB, 0x58), "ROAD.MAT": (0x8A, 0x8F, 0x98),
    "KERBRED.MAT": (0xE5, 0x39, 0x35), "KERBWHT.MAT": (0xFF, 0xFF, 0xFF), "FINISH.MAT": (0x20, 0x20, 0x20),
}


def write_png(path, width, height, rows):
    """Write ``rows`` (a list of bytes of RGB, one per scanline) as an 8-bit RGB PNG."""
    raw = b"".join(b"\x00" + r for r in rows)

    def chunk(tag, data):
        c = struct.pack(">I", len(data)) + tag + data
        return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def render(scale=10):
    """Return (width, height, rows) of the track picture at ``scale`` pixels per unit."""
    h = track.TRACK_HALF
    size = int(2 * h * scale)
    img = [[(0, 0, 0)] * size for _ in range(size)]
    for py in range(size):
        z = -h + (py + 0.5) / scale
        for px in range(size):
            x = -h + (px + 0.5) / scale
            tile = int((x + h) * 2), int((z + h) * 2)
            img[py][px] = GROUND[track.ground_material(x, z, *tile)]

    def plot(x, z, colour, r=0.5):
        cx, cy = (x + h) * scale, (z + h) * scale
        rr = max(1, int(r * scale))
        for py in range(int(cy) - rr, int(cy) + rr + 1):
            for px in range(int(cx) - rr, int(cx) + rr + 1):
                if 0 <= px < size and 0 <= py < size and (px - cx) ** 2 + (py - cy) ** 2 <= rr * rr:
                    img[py][px] = colour

    def line(a, b, colour):
        n = max(2, int(math.hypot(b[0] - a[0], b[1] - a[1]) * scale))
        for k in range(n + 1):
            f = k / n
            plot(a[0] + (b[0] - a[0]) * f, a[1] + (b[1] - a[1]) * f, colour, 0.08)

    nodes, sections = track.path_graph()
    for a, b, _, _ in sections:
        line((nodes[a][0], nodes[a][2]), (nodes[b][0], nodes[b][2]), (0x20, 0x40, 0xC0))
    for x, _, z in nodes:
        plot(x, z, (0x10, 0x20, 0x90), 0.2)
    for k, quad in enumerate(track.checkpoint_quads()):
        colour = (255, 255, 255) if k == len(track.CHECKPOINT_POINTS) - 1 else (255, 220, 0)
        line((quad[0][0], quad[0][2]), (quad[3][0], quad[3][2]), colour)
        line((quad[0][0], quad[0][2]), (quad[3][0], quad[3][2]), colour)
    lay = track.LAYOUT
    for x, z, c in lay.houses:
        plot(x, z, ((c >> 16) & 255, (c >> 8) & 255, c & 255), 0.9)
    for x, z in lay.trees:
        plot(x, z, (0x1B, 0x6E, 0x2B), 0.5)
    for x, z in track.TRACK_SHOPS:
        plot(x, z, (0xF4, 0x8F, 0xB1), 0.7)
    for x, z in track.TRACK_BARNS:
        plot(x, z, (0xB5, 0x65, 0x1D), 0.7)
    for pts, colour, r in ((lay.lamps, (0xFF, 0xF5, 0x9D), 0.25), (lay.signs, (0x1E, 0x63, 0xD6), 0.3),
                           (lay.poles, (0xE5, 0x39, 0x35), 0.25), (lay.gate_poles, (0xFF, 0x80, 0x00), 0.3),
                           (lay.bins, (0x20, 0x20, 0x20), 0.25), (lay.coins, (0xFF, 0xC1, 0x07), 0.3),
                           (lay.toolboxes, (0xFF, 0x00, 0xFF), 0.4)):
        for x, z in pts:
            plot(x, z, colour, r)
    for x in track.FENCE_XS:
        line((x, track.FENCE_Z), (x + 1, track.FENCE_Z), (255, 255, 255))
    plot(track.TRACK_START[0], track.TRACK_START[2], (0, 0, 255), 0.5)
    return size, size, [b"".join(bytes(p) for p in row) for row in img]


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    scale = int(sys.argv[2]) if len(sys.argv) > 2 else 10
    w, hgt, rows = render(scale)
    write_png(sys.argv[1], w, hgt, rows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
