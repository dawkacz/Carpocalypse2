# Known bugs in Carmageddon II

- Pressint 't'(=change target lock) segfaults the game:
  - in pratcam mode
  - during missions (e.g. boulder bash)
- A hard car-to-car hit on the synthetic test track (an opponent rear-ending a braking player) can segfault:
  `TrySplitCarOnVerticalForce` -> `FUN_0042e2e0` -> `FUN_0042f5d0` -> `BrModelAdd` hits a `BrFailure` in
  `BrModelUpdate`, and the error path then crashes in `_BrObjectFree` while `DRBrEnd` tears Brender down.
  Seen with `C2_TESTDRIVE=launch` on the eight-opponent race (`tools/autotune_handling.py` races without
  opponents to avoid it).
- `C2_RENDERER=software` can segfault in `OpHeapAddTriangleConvert` (softrend) while drawing the track
  during a race on the synthetic data, about 50 m down the start straight; the GL renderer does not.
