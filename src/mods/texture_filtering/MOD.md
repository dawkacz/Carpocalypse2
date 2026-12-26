# Texture filtering

Distant textures do not shimmer, the road stays sharp at a low angle, and the edges of polygons are smooth. The original
has none of this: its hardware path, the 3Dfx and Direct3D drivers of `CARMA2_HW.EXE`, samples one size of each texture.

- **Switches:** all three are on by default, and `C2_CLASSIC=1` turns off each that has no variable of its own set
  (`src/mods/mods.h`).
  - `C2_MIPMAPS=0`: one size of each texture, as in the original.
  - `C2_ANISOTROPY`: 2 to 16, 8 by default. 0 is the original's bilinear filter.
  - `C2_MSAA`: 2, 4 or 8 samples, 4 by default, and fewer when the graphics card cannot. 0 is the original's jagged edges.
- **Renderer:** the SDL3 GPU renderer. The OpenGL renderer only has the anisotropy.
- **Why:** a presentation upgrade for modern displays and resolutions. It changes no game state or logic, only how
  textures and edges are sampled.

## What the renderers are told

- **Where:** the seams `GpuRendererOpens` and `GlRendererOpens` in `src/port/sdl3/sdl3_hwrend.c`, by way of
  `src/mods/attach.c`: `TextureFiltering_RendererOpens` and `TextureFiltering_GlRendererOpens`.
- **What differs:** the renderers do the work themselves and are asked for it in `tGpu_options`
  (`src/port/render/sdl3gpurend/gpu_options.h`). All zero, as in the classic build, is the original look.
  - Mipmaps are made on the CPU (`src/port/render/commonrend/mipgen.h`), so that texels of the transparent colour stay
    transparent and do not darken their neighbours. Only textures that do not change get them (`uploadLevels` in
    `sdl3gpurend/sbuffer.c`).
  - Anisotropy and multisampling are in `CreateSamplers`, `ChooseSampleCount` and `SetPassColourTarget` in
    `sdl3gpurend/video.c`.
- **Pinned by:** `parse_anisotropy`, `parse_multisampling` and `switches` in `tests/mods/texture_filtering_tests.c`, and
  `sdl3gpu_mipgen_colour_key` in `tests/brender_v1db_tests.c`.
