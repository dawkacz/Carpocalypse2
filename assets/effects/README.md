# Explosions, fire, smoke, blood and water

The pictures of the effects in the synthetic test data. `scripts/testdata/effects.py` turns them into the game's
files with nothing but Python's standard library, and says how they are played.

| Files | What |
| --- | --- |
| `boom00..09` | The fireball of a car that blows up, and the smoke it turns into |
| `blast00..09` | Smaller bursts around it |
| `cloud00..09` | The smoke that is left |
| `spark00..07` | Glowing scraps that fly off |
| `flame00..19` | A burning car. The sizes are fixed in the game (`gFlame_frame_size`, `spark.c`) |
| `smoke` | One puff, tinted by the game: smoke of a damaged car, tyre smoke, dust |
| `splash0..7` | Spray where something hits water |
| `blood00..05`, `slick`, `burning` | A pedestrian who is hit, the pool on the road, one who burns |
| `water` | Wind ripples, 10 m that repeat without a seam: the river of the test track |

`scripts/testdata/blender/effects/build.py` makes them. Fire and smoke are a gas simulation (`gas.py`), lit from
above; spray, sparks and blood are drops that are thrown and followed. Nothing is a photograph, and nothing comes from
the retail game or from a library. To change one, change the script and run it with the picture's name.

Edges are soft: each picture has an opacity per pixel, which the game keeps in four bits. No visible pixel is pure
black, because the renderers leave that colour out.
