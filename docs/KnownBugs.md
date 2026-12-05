# Known bugs in Carmageddon II

- Pressint 't'(=change target lock) segfaults the game:
  - in pratcam mode
  - during missions (e.g. boulder bash)
- `C2_RENDERER=software` can segfault in `OpHeapAddTriangleConvert` (softrend) while drawing the track
  during a race on the synthetic data, about 50 m down the start straight; the GL renderer does not.
