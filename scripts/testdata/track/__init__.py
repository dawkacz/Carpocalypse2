"""Synthetic test track layout (geometry) and DATA/RACES writers.

``track.layout`` is the pure centreline / placement module (formerly ``track.py``).
Importing ``track`` as a top-level module still works for tests: public names
from ``layout`` are re-exported here.
"""
from .layout import *  # noqa: F403
from .elevation import install as _install_elevation

# Grass, ribbons, props, gates and path nodes all read geom.height_at.
# Install the terrain on import so those stay on one surface.
_install_elevation()