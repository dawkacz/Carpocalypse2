# Sun shadows

Everything in the race view casts a shadow on everything: cars, buildings, bridges, signs, trees. The original only
draws flat shadows under cars.

- **Switches:** on by default. `C2_SHADOWS=0` turns it off, and so does `C2_CLASSIC=1`, unless `C2_SHADOWS` is set
  (`src/mods/mods.h`). A number from 512 to 8192 sets the size of the shadow map; the default is 2048.
  `C2_SHADOW_RANGE` sets half the width of the sharp part around the camera, in view units.
- **Renderer:** only with the SDL3 GPU renderer. The mod reads the switches when that renderer opens. Without it the
  original's flat shadows stay.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic, only how the frame is
  shaded.
- **Known gap:** if the renderer has no memory for the shadow map, cars have no shadow at all, because the flat ones are
  already left out.

## Flat car shadows

- **Where:** around `RenderShadows` (0x004e74d0, `src/original/game/graphics.c`), in `sun_shadows.c`.
- **What differs:** the flat shadows are left out while sun shadows are on, so that a car does not have two. Shift+F8
  still changes their level, which then shows nothing.
- **Pinned by:** `flat_car_shadows_give_way` in `tests/mods/sun_shadows_tests.c`.

## The track around the camera

- **Where:** the seam `RenderTrackColumns` in `RenderTrack` (0x0040d7c0, `src/original/game/brucetrk.c`), after the range
  of columns in view is known and before one more column is added on each side: `SunShadows_WidenColumns`.
- **What differs:** the original hands the renderer only the columns of the track that are in view. With sun shadows it
  gets every column within the view distance of the camera, to all sides. Otherwise a column behind the camera would be
  left out whole, and its signs and bridges could not cast a shadow into the view.
- **Pinned by:** `widen_column_range` and `track_around_the_camera` in `tests/mods/sun_shadows_tests.c`.

## Drawing the shadows

- **Where:** the renderer. `sun_shadows.c` asks for it through `tGpu_options`
  (`src/port/render/sdl3gpurend/gpu_options.h`), at the seam `GpuRendererOpens` in `src/port/sdl3/sdl3_hwrend.c`. The
  part in the renderer:
  - `gpu_sun_shadows.c`: the map, where it looks (`shadow_math.h`), and which models out of view cast into it.
  - `src/mods/gpu_effects.c`: keeps the draws of the scene until its end, and calls the effects in their order. The seams
    that lead there are in `src/overrides.h`.
  - `sun_shadows.frag.glsl`: looking into the map. What the shaders know about each draw is in
    `src/mods/gpu_model_data.glsl`.
- **What differs:** the solid draws of the main 3D view are kept, drawn into a depth map as seen from the sun, and then
  into the picture. Every depth-tested surface, the unlit track included, keeps about 60% of its colour where the
  sun is blocked. The mirror and 2D views are untouched.
- **The sun:** it has the compass heading of the track's directional light, raised to 50 degrees. The track's light only
  shades cars and often points from below the horizon. World up comes from BRender's view-to-environment matrix, because
  the game makes the world its environment. In a scene without that matrix, up is the model-view Y axis that most draws
  share (the track's).
- **Near and far:** the sharp part follows the camera. Half its width is a quarter of the far plane by default, read from
  the projection of the draws, because the game leaves the scene's yon at 0. A second, coarser map (0.6 of the far plane,
  the right half of the same texture) carries shadows on to the far plane. The near map hands over to it toward its edge.
- **Contact:** near the camera, a shadow cast from within about 0.7 world units of the surface (a car over the road, the
  foot of a wall) is darker, about a third of the colour. A second shadow test, with a bias that skips close occluders,
  finds it. Lookups move 1.5 texels off the surface along the triangle's facing. A large depth bias instead left a gap
  that made shadows look shifted.
- **What casts:** all draws of the scene are kept in the game's order and the solid ones cast, so a blended or 2D draw
  in the middle does not cut the shadows short. Cut-out textures (fences, trees) cast shaped shadows, see-through
  materials none. Casters nearer to the sun than the box are flattened onto its sun side, so they still shade all of it.
- **Out of view:** `GpuEffects_OutOfView`, at the seam `GpuOutOfView` in `boundsTest` (behind `BrOnScreenCheck`), keeps models that are out of view when their shadow can land in
  the far box. It tests against the previous scene's box, with 10% slack for the camera's motion, and before the first
  box within 1.5 near widths of its centre. The GPU clips the models themselves out of the picture.
- **The sky:** its curtain (`DepthEffectSky`) moves onto the camera every frame, so it is the draw whose view-space origin
  is the camera. It neither casts nor receives sun shadows, and takes no ambient occlusion or fire light. It is a picture
  of distant buildings, and shading it like a wall put shadows on the skyline.
- **Pinned by:** in `tests/mods/sun_shadows_tests.c`, `shadow_matrix` and `sun_direction` (placement of the box, depth
  direction, extents, height of the sun) and `far_part_and_reach` (the far map and what casts from out of view). In
  `tests/mods/gpu_effects_tests.c`, `passes_of_the_view_ahead`, `marks_of_the_view_ahead`, `casters_out_of_view`,
  `other_scenes` and `what_the_card_cannot_do`.

## Switches

- **Pinned by:** `parse_sun_shadow_map` and `switches` in `tests/mods/sun_shadows_tests.c`.
