# Fire and car lights

Explosions, burning cars and the lamps of cars light their surroundings. In the original they do not: explosions and
flames are unlit sprites, and cars have no lights.

- **Switches:** both kinds are on by default. `C2_FIRE_LIGHT=0` and `C2_CAR_LIGHTS=0` turn them off, and so does
  `C2_CLASSIC=1`, unless their own variable is set (`src/mods/mods.h`).
- **Renderer:** only with the SDL3 GPU renderer, which reads the switches when it opens. Without it both stay off.
- **Why:** a presentation upgrade requested for the port. It changes no game state or logic. The lights are BRender
  light actors under `gNon_track_actor` and only affect shading.

## Fire lights

- **Where:** wraps `MungeExplosions` (0x004eaaf0, `src/original/game/explosions.c`), which runs once per race frame.
  The wrapper is in `src/mods/attach.c`; `UpdateFireLights` and `SelectFireLights` are in `lights.c`. The drawing is part
  of the renderer: `fireGlow()` in `lights.frag.glsl`, on the draws that `src/mods/gpu_effects.c` marks (`fire_glow`).
- **What differs:** a pool of 6 point lights moves each frame onto the visible explosions and burning-car flames
  nearest the camera.
  - Explosions are warm orange, at full brightness for the first third of their animation, then fading. They reach 10
    world units. Flames flicker slightly and reach 5.
  - The powerup pickup burst (the explosion animation that the track file stores on `gPowerup_pickup_smashable`) is a
    cold blue-white instead, about 9000 K, reaching 6. It is a short pulse: 60% at the bang, falling with the fourth
    power of the remaining animation, so nearly gone by its middle.
  - Unused lights are taken out of the world, so they never light anything.
- **How it is drawn:** every non-blended main-view surface, lit or unlit, takes these lights per pixel (`fireGlow()`,
  gain 1.5, squared falloff; kept low so that a light never makes the daylit world around it look dim). That comes
  after the sun shadow and the ambient occlusion, so a fire lights its own shaded corner. The vertex shader skips point
  and spot lights on those surfaces, so they are not counted twice. Per pixel matters because most tracks are drawn
  lit, and their triangles are far larger than a light's reach.
- **Fire shadows:** with sun shadows on, the fire light that reaches furthest past its distance from the camera (point
  lights reaching at least 2 units, so not brake lights) also casts shadows. The solid draws are drawn a third time,
  into six 90-degree faces around it (`gpu_fire_shadows.c`; the bottom half of the shadow texture, `C2FireFaceMatrix` in
  `fire_shadow_math.h`), and `fireGlow()` dims that light where a face shows something nearer to it. Casters
  within 0.35 units of the light are clipped, so the burning car around its own flames does not black everything out.
  Surfaces lit per vertex (cars) still take the fire unshadowed.
- **Pinned by:** `select_fire_lights_nearest_first`, `lights_follow_the_fires`, `fire_face_matrix` and
  `fire_caster_in_face` in `tests/mods/lights_tests.c`, and `the_fire_that_casts_shadows`, `passes_of_the_view_ahead` and
  `marks_of_the_view_ahead` in `tests/mods/gpu_effects_tests.c`.

## Light kind of an explosion

- **Where:** the seam `ExplosionSprite` in `Explode` (0x004ead00, `src/original/game/explosions.c`):
  `Lights_MarkExplosion` and `ExplosionLightKind` in `lights.c`.
- **What differs:** each sprite's light kind goes into `field_0xb`, a byte of the explosion slot that the original does
  not use: 0 for fire, 1 for none (`C2_EXPLOSION_LIGHT_NONE`, the pedestrian blood clouds, see `IsBloodExplosion`), 2
  for the cold pickup burst. The byte travels with the slot into the action replay, so a replay shows the same lights.
- **Why:** pedestrian deaths use `Explode` like real explosions, so each kill flashed like a bang.
- **Pinned by:** `blood_explosions_cast_no_light`, `explosion_light_kind` and `explode_marks_sprites` in
  `tests/mods/lights_tests.c`.

## Headlights and brake lights

- **Where:** the same wrapper around `MungeExplosions`, after the fire lights: `UpdateCarLights`,
  `IsCarLightMaterialName`, `CarLightSpotsFromPoints` and `CarHeadlightFrame` in `lights.c`. In the renderer: the spot
  lights in `brender.vert.glsl` (`spotCone`, `lightingColourSpot*`) and `fireGlow()` in `lights.frag.glsl`.
  `ProcessSceneLights` (`commonrend/cache.c`) passes the spot cone as the cosines that `BrSetupLights` supplies.
- **What differs:** the 3 intact cars nearest the camera get lights on their own lamp polygons. These are the faces of
  every part of the car whose material name holds `lit`, `light`, `tail` or `brake` (EALITR, 37backlit, SKFLITL,
  clights, wbhlite, BGBRAKE, Jktailt...), clustered at the very front and rear.
  - The front lamps carry one faint warm-white spot, aimed 8 degrees down, with a 14 to 28 degree cone and a reach of
    six car lengths. It is faint because every track is daylit (all share the same `GLOBAL LIGHTING` data).
  - While the car's `brake_force` is above zero, the rear lamps carry a red point light reaching 0.8 of a car length.
  - Several cars, the Eagle among them, have their lamps painted into the body texture. Without front lamp polygons a
    car gets no headlight, since some cars really have none. Without rear lamp polygons the brake light sits at the
    middle of the body's rear face, 45% up, since almost every car has tail lights.
  - That makes at most 6 lights, which leaves room in BRender's 16 with the 6 fire lights and the track's own.
- **Pinned by:** `car_light_placement` in `tests/mods/lights_tests.c` (lamp names, front and rear clustering, cars
  without lamps, beam direction).

## Switches

- **Pinned by:** `switches` in `tests/mods/lights_tests.c`.
