"""Race-load splash: LOADSCRN.PIX for StartLoadingScreen, at the size of the
back buffer, onto which SplashScreenWith copies it as it is. The picture is
``menuart.loading_screen``.
"""

import struct
import zlib

import menuart

LOADSCRN_W, LOADSCRN_H = menuart.SCREEN


def loadscrn_pixels():
    """Row-major RGB tuples of the splash."""
    return menuart.loading_screen()


def loadscrn_png():
    """PNG bytes of the splash, for previews."""
    px = loadscrn_pixels()
    rows = b"".join(b"\0" + bytes(c for p in px[y * LOADSCRN_W:(y + 1) * LOADSCRN_W] for c in p) for y in range(LOADSCRN_H))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    header = struct.pack(">IIBBBBB", LOADSCRN_W, LOADSCRN_H, 8, 2, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b"")


if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        sys.exit("usage: loadscrn.py <output.png>")
    with open(sys.argv[1], "wb") as f:
        f.write(loadscrn_png())
