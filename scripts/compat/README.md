# Original-data compatibility

The port must keep running on the original game data. That data can't go into the repository or CI, so
compatibility is checked in two places:

* **On a machine that has the original game.** `check_original_data.py` runs the engine on it.
* **In CI.** The synthetic test data (`scripts/testdata`) is checked against a *fingerprint* of the
  original data. The fingerprint holds format features only, no content, so it can be committed.

## The rule

The synthetic data follows the original formats; the engine never bends to the synthetic data. When the
two disagree, fix the generator, not the engine. Engine changes are only ever made to match the original
game (`// FUNCTION: CARMA2_HW` code and its `__asm`). Fixing an engine bug found with synthetic data is
fine when the original does the same thing.

## Running the engine on the original data

```sh
# Boot to the front end, then load the first race in RACES.TXT:
python3 scripts/compat/check_original_data.py --game build/carpocalypse2 --data "/path/to/Carmageddon 2"

# Load every race in RACES.TXT, NETRACES.TXT and PEDRACES.TXT:
python3 scripts/compat/check_original_data.py --game build/carpocalypse2 --data "/path/to/Carmageddon 2" --races all

# The same through CTest (skipped when C2_ORIGINAL_DATA is unset):
C2_ORIGINAL_DATA="/path/to/Carmageddon 2" ctest --test-dir build -R original_data --output-on-failure
C2_ORIGINAL_DATA="/path/to/Carmageddon 2" C2_ORIGINAL_RACES=all ctest --test-dir build -R original_data --output-on-failure
```

On Windows, use `build\carpocalypse2.exe` and `set C2_ORIGINAL_DATA=C:\Games\Carma2` (or `$env:` in
PowerShell). `--data` is the game folder that contains `DATA` (or the `DATA` folder itself).

What the check does:

* **Your original files are never touched.** `DATA` is copied to a scratch folder first, because the game
  writes options, saves, shade-table caches and link files next to its data. The copy is deleted on
  success and kept for inspection on failure (`--keep` always keeps it).
* **No window or sound device is needed.** The game runs headless: `SDL_VIDEODRIVER=offscreen`,
  `C2_RENDERER=software` and dummy audio. `--visible` opens a real window, and `--renderer` picks another
  renderer.
* **Each stage runs until a frame count.** Stages are `boot` (the front end) and one `race:<FILE>` per race
  (`C2_RACE`). Each stage must draw `--frames` frames (default 120) in that stage, not counting loading
  screens. The game then logs `C2_CHECK: ...` and exits with status 0. The counter is `C2_CHECK_FRAMES`;
  see `src/carma2/common/checkrun.h`.
* **Failures are reported with their cause.** A stage fails on a `FATAL ERROR` or `BRender FAILURE` in
  `DIAGNOST.TXT`, a crash, an exit before the frame count, or a timeout (`--timeout`, default 180 s).
  The failing stage's `DIAGNOST.TXT` lines leading up to the error are printed.
* **Results can be saved.** `--report results.json` writes them as JSON.
* **Exit status:** 0 all passed, 1 a stage failed, 2 usage error, 77 no data given.

Run it before pushing engine changes that touch loading, file formats, BRender or the front end.

## Format fingerprints

`fingerprint.py scan <DATA>` walks a data tree, including the files inside `.TWT` packs, and records per
extension:

* **The container format:** BRender chunk file, TIFF, TWT pack, text, or other binary.
* **For BRender files:** the chunk ids, FILE_INFO types and pixelmap types used. It also checks that every
  chunk length fits and that the list ends with an END chunk.
* **For TIFF files:** the sample layout.

`fingerprint.py compare <candidate> <reference>` lists everything the candidate uses that the reference
never does. One example is a text placeholder where the original has a BRender actor. Another is a chunk
the original files never contain.

Creating the original fingerprint (once, on a machine with the game; commit the result):

```sh
python3 scripts/compat/fingerprint.py scan "/path/to/Carmageddon 2/DATA" --out scripts/compat/original_fingerprint.json
```

The JSON has extensions, format names, chunk ids, pixelmap types, TIFF layouts and file counts. It also
lists the relative path and error of any file that fails to parse. It contains no file contents. Look
it over before committing.

The CTest entries (`src/carma2/platform/CMakeLists.txt`):

| Test | Needs | Checks |
|---|---|---|
| `compat_tests` | Python | unit tests for these tools |
| `testdata_formats` | Python | the synthetic data parses; with `original_fingerprint.json`, it uses no format the original doesn't |
| `testdata_boot` | the game built | the game reaches the front end on the synthetic data (skipped otherwise) |
| `original_data` | `C2_ORIGINAL_DATA` | the check above, on your original data (skipped otherwise) |

## Found so far

* `DfStructSizeBinary` left out the NUL of strings. As a result, every BRender file the port wrote
  (cached shade tables, saved pixelmaps) had chunk lengths one byte short. The original counts the NUL.
  It was fixed in `src/brender/core/fw/datafile.c`, with a regression test in `brender_v1db_tests.c`.
* `DATA/ACTORS/PROG.ACT` in the synthetic data is a text placeholder. The comparison will flag it if the
  original's is a BRender actor file.
