# Deviations from the original binary

The reimplemented C game core aims for binary equality with `CARMA2_HW.EXE` (see the Binary
Equivalence Goal in [AGENTS.md](../AGENTS.md)). This file records every intentional difference.
Each entry gives:

- **Where:** original address or symbol, and the source file.
- **What differs:** the observable or structural difference.
- **Why:** the reason it is kept (modernisation, a bug fix in original game code, platform substitution).
- **Pinned by:** the test that guards the new behaviour.

Unintentional non-exact matches are not listed here. They belong in the generated
[reccmp-gaps.md](reccmp-gaps.md) until their cause is known.

## Entries

### Widescreen race view (Hor+)

- **Where:** `DoACompleteRenderPass` (0x004e54f0) forward render pass in `src/carma2/common/graphics.c` (port-only `#ifndef CARPOCALYPSE2_MATCHING` block) and `tintedpoly.c`'s wide polys, driven by `PDSetWidescreenWorld` in `src/carma2/platform/sdl3/sdl3_hwrend.c`.
- **What differs:** the original always renders a 4:3 view. With a hardware renderer and an output wider than 4:3, the port multiplies the camera aspect by the extra width, keeping the vertical field of view and showing more at the sides. The 2D layer (HUD, menus, mirror, cockpit window) stays in the centred 4:3 rect. It is on by default on every platform; `C2_WIDESCREEN=0` restores the original pillarboxed 4:3 view. Alt+Enter toggles borderless fullscreen.
- **Why:** a platform presentation choice: the game fills any window or fullscreen aspect without stretching.
- **Pinned by:** `touch_widescreen_hitbox_mapping` and the `C2AndroidWidescreenEnabled` checks in `controls_tests.c`, plus the widescreen tinted-poly classification in `hud_tests.c`.

Candidates to document when they are decided:

- Action Replay movie export: the SDL3 QuickTime `.MOV` writer (`sdlmovie.c`, see `movie_tests.c`) is a deviation if it is replaced by a more modern format.
- Original game bugs that are fixed rather than reproduced: record the original bug and the fixed behaviour.
