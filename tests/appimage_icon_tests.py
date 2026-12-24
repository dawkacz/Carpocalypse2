#!/usr/bin/env python3
"""The icon of the Linux AppImage (packaging/make-appimage.sh), checked without building one.

Registered with ctest as appimage_icon_tests. appimagetool puts the icon and the desktop entry into a slot of fixed size
in the image, and stops when they do not fit. The jobs that build AppImages run on tags and manual starts only, so without
this check an icon that is too big would first show up in a release.
"""
import os
import re
import struct
import unittest

PACKAGING = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "packaging")

# From appimagetool 0.7.2: "exceeding the fixed 131072-byte sidecar slot".
SLOT_BYTES = 131072
# The slot holds a small SquashFS image. This is room for its own tables: about 300 bytes with the icon that was too big.
SQUASHFS_BYTES = 4096


def read(*path):
    with open(os.path.join(PACKAGING, *path), "rb") as f:
        return f.read()


def staged_icon():
    """The file in packaging/ that make-appimage.sh copies to the AppDir as the icon."""
    script = read("make-appimage.sh").decode().replace("\r\n", "\n")  # Git on Windows checks it out with CRLF.
    names = re.findall(r"^cp -v \./packaging/(\S+) \./AppDir/carpocalypse2\.png$", script, re.M)
    assert len(names) == 1, names
    return names[0]


class AppImageIcon(unittest.TestCase):
    def test_fits_the_slot(self):
        """Invariant: icon and desktop entry fit. A PNG does not get smaller in SquashFS, so its own size counts."""
        used = len(read(staged_icon())) + len(read("carpocalypse2.desktop")) + SQUASHFS_BYTES
        self.assertLessEqual(used, SLOT_BYTES, staged_icon())

    def test_is_a_256_pixel_png(self):
        """Invariant: a square PNG of a size that desktops have an icon folder for."""
        data = read(staged_icon())
        self.assertEqual(data[:8], b"\x89PNG\r\n\x1a\n")
        self.assertEqual(struct.unpack(">II", data[16:24]), (256, 256))


if __name__ == "__main__":
    unittest.main()
