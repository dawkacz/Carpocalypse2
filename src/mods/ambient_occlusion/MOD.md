# Ambient occlusion

Creases, corners, kerbs and the ground under cars are darker in the race view, where less light gets to. The original has
nothing like it.

- **Switches:** on by default. `C2_SSAO=0` turns it off, and so does `C2_CLASSIC=1`, unless `C2_SSAO` is set
  (`src/mods/mods.h`).
- **Renderer:** only with the SDL3 GPU renderer. The mod reads the switch when that renderer opens.
- **Why:** a presentation upgrade requested for the port, alongside the sun shadows. It changes no game state or logic,
  only how the frame is shaded.

## Drawing it

- **Where:** the renderer. `ambient_occlusion.c` asks for it through `tGpu_options`
  (`src/port/render/sdl3gpurend/gpu_options.h`), at the seam `GpuRendererOpens`. The part in the renderer is
  `gpu_ambient_occlusion.c`, called by `src/mods/gpu_effects.c`, with `ambient_occlusion.frag.glsl` and the numbers in
  `ao_math.h`.
- **What differs:** the solid draws of the view ahead wait for the end of the scene. They are first drawn into a texture
  of half the size, which holds how far each is from the camera, and then into the picture. It has one sample per texel,
  so it works with multisampling too. Each fragment tests 16 points around it, within 0.25 view units and on the side that
  its triangle faces, and loses up to half its light where they are buried. The unlit track is included.
  - The facing is the triangle's own, from screen derivatives. Smoothed vertex normals, turned toward the camera, made
    road triangles bury themselves in wedges that followed the camera.
  - A point only counts as buried when the surface in front of it is less than four radii in front, and it counts less the
    farther that surface is from the fragment, from one radius to four. Otherwise things that only line up on the screen
    darkened open road: the far edge of a bridge, or the player's car beside the ground next to it.
  - It also has to lie deeper than its own surface can reach within one texel (`C2AoMargin`), which grows with the
    distance and at low angles. Without that, distant hillsides and lawns were striped.
  - The points turn from pixel to pixel by a fixed pattern, instead of a blur.
  - Blended draws, the sky and everything without a depth test (HUD) get none.
- The depth buffer of that first drawing is stored although nothing reads it: discarding it reset the driver of a GTX 1070
  at the start (`GpuEffects_ClearedDepth`, pinned by `passes_of_the_view_ahead`).
- **Pinned by:** `viewport_in_the_texture` and `own_slope_is_not_buried` in `tests/mods/ambient_occlusion_tests.c`, and
  `passes_of_the_view_ahead` and `marks_of_the_view_ahead` in `tests/mods/gpu_effects_tests.c`.

## Switches

- **Pinned by:** `switches` in `tests/mods/ambient_occlusion_tests.c`.
