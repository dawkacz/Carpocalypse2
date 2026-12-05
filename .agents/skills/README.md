# Carpocalypse2 agent skills

Pick by what you are looking at:

| Situation | Skill |
|---|---|
| The game crashed, froze or closed; a fault offset, `Function+offset` or `.map` lookup; live memory | [carpocalypse2-runtime-debugging](carpocalypse2-runtime-debugging/SKILL.md) |
| The game runs but plays wrong: physics, collisions, powerups, AI, "does nothing", "always on" | [carpocalypse2-gameplay-diagnostics](carpocalypse2-gameplay-diagnostics/SKILL.md) |
| Porting a function from its `__asm` block, checking a port against the original, struct offsets, port bug patterns | [carpocalypse2-port-verification](carpocalypse2-port-verification/SKILL.md) |
| A function with no `__asm` block: disassemble `CARMA2_HW.EXE` with Capstone and lift it to C | [carpocalypse2-capstone-lift](carpocalypse2-capstone-lift/SKILL.md) |
| The 64-bit build crashes or disagrees with the 32-bit one | [x64-remaining.md](carpocalypse2-port-verification/references/x64-remaining.md) |
| The game's own cheat codes, edit mode, launch flags, environment variables | [carpocalypse2-cheats-and-switches](carpocalypse2-cheats-and-switches/SKILL.md) |
| Art-heavy assets (cars, track detailing, props): Blender MCP / bpy vs procedural generators | [carpocalypse2-blender-mcp](carpocalypse2-blender-mcp/SKILL.md) |

They hand off to each other. A gameplay symptom is narrowed down with gameplay-diagnostics, the
function that differs from the original is pinned with port-verification, and a crash on the way
goes through runtime-debugging. A stub that has no `__asm` block is disassembled with capstone-lift,
then checked the same way as any other port. Art-heavy mesh work goes through blender-mcp rather
than growing the pure-Python `scripts/testdata/` generators.

## Shared tools

| Tool | Skill | Does |
|---|---|---|
| `crashdbg.py` | runtime-debugging | runs the game under the debug API: faulting function, registers, callers. `--env` passes variables |
| `crashdbg64.py` | runtime-debugging | the same for the 64-bit build (`build64`): RIP, registers, stack callers from the x64 .map |
| `x64_truncations.py` | runtime-debugging | lists pointer truncations in a source file as the x64 compiler sees them (for build64-only bugs) |
| `hang_sample.py` | runtime-debugging | where every thread of a frozen game is executing |
| `map_lookup.py` | runtime-debugging | RVA / static address / symbol ↔ function+offset |
| `listing.py` | runtime-debugging | function+offset → C source line (recompiles with `/FAc`) |
| `memlib.py` | runtime-debugging | read live process memory, ASLR-aware |
| `c2_trace.h` | gameplay-diagnostics | drop-in file tracing with categories, timestamps and caller addresses |
| `resolve_trace.py` | gameplay-diagnostics | caller addresses in `c2_trace.log` → function names |
| `src/carma2/tests/physics_tests.c` | gameplay-diagnostics | offline physics behaviour tests and C-vs-asm differential tests (`c2_physics_tests.exe`) |
| `src/carma2/tests/damage_tests.c` | gameplay-diagnostics | car-damage C ports vs the original asm on the same inputs (`c2_damage_tests.exe`) |
| `src/carma2/tests/collision_tests.c` | port-verification | collision and hull unit tests, plus C-vs-asm benches `asm_collision_leaves` and `asm_hull` (`c2_collision_tests.exe`) |
| `src/carma2/tests/math_util_tests.c` | port-verification | trig, string, path and utility unit tests, plus the C-vs-asm trig bench `asm_*` (`c2_math_util_tests.exe`) |
| `src/carma2/tests/car_tests.c` | — | car damage units, suspension, bounds, and APO unit tests (`c2_car_tests.exe`) |
| `src/carma2/tests/smash_tests.c` | — | smashing, glass, repair-animation and collectible unit tests (`c2_smash_tests.exe`); every suite is listed in `src/carma2/tests/README.md` |
| `asm_extract.py` | port-verification | original asm of functions into a compilable harness (closure, bridges, jump tables; `--exe` resolves original data addresses) |
| `src/carma2/tests/regen_asm_*.sh` | port-verification | rebuild each bench's `asm_*.c` from the source (trig, collision, hull, physics leaves, damage) |
| `naked_status.py` | port-verification | naked functions per file and which C bodies a C-vs-asm bench covers; leaves first |
| `check_constants.py` | port-verification | every `// GLOBAL` float/double constant vs the bytes in the original exe |
| `capstone_disasm.py` | capstone-lift | one function of `CARMA2_HW.EXE` as asm, with calls, stack args and jump tables named (`pip install capstone pefile`) |
| `offsets.py` | port-verification | struct field offsets / sizes as MSVC lays them out (32 or 64-bit) |
| `scalar_triples.py` | port-verification | finds separate scalar locals used as one vector (a recurring port bug) |
| `hash_cheat.py` | cheats-and-switches | hash a candidate cheat code |

Builds: `build32` is VS 2019 x86 + Ninja (`cmake --build build32` from a `vcvars32.bat` shell);
`build64` is VS 18 x64. The scripts assume the 32-bit build. Both trees build the tests too: run
`ctest --test-dir build32 --output-on-failure` and the same for `build64` after a change. Temporary diagnostic code is marked and
removed before a task is reported done.
