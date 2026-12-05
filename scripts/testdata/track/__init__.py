"""Synthetic test track layout (geometry) and DATA/RACES writers.

``track.layout`` is the pure centreline / placement module (formerly ``track.py``).
Importing ``track`` as a top-level module still works for tests: public names
from ``layout`` are re-exported here.
"""
from .layout import *  # noqa: F403