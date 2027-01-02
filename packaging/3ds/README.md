# Nintendo 3DS

The experimental build runs the shared C game with SDL3, libctru and the citro3d renderer.
It uses the classic build without the desktop graphics mods. It draws one view on the upper screen.

## Build

From the repository root, with devkitPro's devkitARM, libctru, citro3d, picasso, 3ds-tools,
Git, CMake 3.25 or newer and Make on the path, run

```sh
bash packaging/3ds/build.sh
```

The script builds the SDL3 release in [the project's version file](../../.github/sdl3-version.txt)
for ARM, then builds `carpocalypse2_3dsx`. To work offline, set `SDL3_SOURCE` to an existing
checkout of that release. A path after `build.sh` selects a different build directory.
The **CI Nintendo 3DS** job uses the same script and uploads the **Nintendo-3DS** artifact.

To build in Docker from a POSIX shell, run

```sh
docker run --rm -v "$PWD:/src" -w /src devkitpro/devkitarm \
    bash packaging/3ds/build.sh
```

## Run

Copy `build-3ds/carpocalypse2.3dsx` and your own game files to the SD card. The layout is

```text
/3ds/carpocalypse2/carpocalypse2.3dsx
/3ds/carpocalypse2/DATA/GENERAL.TXT
/3ds/carpocalypse2/DATA/...
/3ds/carpocalypse2/SETTINGS.TXT       (optional)
```

Launch **Carpocalypse 2** from the Homebrew Launcher. A missing `DATA` directory
produces a message with the expected path. Audio requires the console's own DSP firmware
at `/3ds/dspfirm.cdc`. Without it the game selects silent playback.

## Controls

| Input | In a race |
| --- | --- |
| Circle Pad or D-pad left and right | Steer |
| A, B | Accelerate, brake |
| R or ZR | Handbrake |
| L or ZL | Use the selected powerup |
| D-pad down and up | Select previous and next powerup |
| X, Y, Select | Change camera, repair, recover |
| Start | Pause |
| Tap the map | Cycle through three zoom levels |
| Tap the bars | Buy armour, power or offence |

Menus appear on both screens. Touch the lower screen or use the Circle Pad or D-pad
to navigate, A to confirm and B or Start to go back. The lower screen also mirrors
the game during replays and on the full map.

To keep mirroring during a race, put `C2_SECOND_SCREEN=0` on its own line in
`SETTINGS.TXT` and restart. The driving buttons keep working in either mode.

## Checks on a console

1. Start a race. Check that the car moves after a slow load and that the map follows it.
2. Tap the map three times. Check that the zoom returns to the starting level.
3. Hold A while pausing. The menu should wait for a fresh press before confirming.
4. Enter a replay while touching Repair. Return to driving and check that repair stops.
5. Restart with `C2_SECOND_SCREEN=0`. Verify that the race information stays on the upper
   screen and that A accelerates.

The host tests `panel_tests`, `mirrored_screen_tests`, `pica_pixels_tests` and
`speed_tests` run without console headers, a graphics device or game files.
