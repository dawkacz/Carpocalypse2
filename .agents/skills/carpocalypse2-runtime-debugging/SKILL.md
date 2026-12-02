---
name: carpocalypse2-runtime-debugging
description: >-
  Debug crashes, hangs and freezes in the Carpocalypse2 (Carmageddon 2 port)
  Windows build. Use whenever the user says the game crashed, froze, hangs or
  closed unexpectedly, or when resolving an RVA / event-log fault offset /
  Function+offset to a source line, reading the linker .map, catching an
  exception live, sampling a hang, or reading live process memory. For wrong
  behaviour without a crash (physics, powerups, "does nothing") use
  carpocalypse2-gameplay-diagnostics.
---

# Carpocalypse2 Runtime Debugging

Tools for diagnosing crashes, hangs, and addresses in the 32-bit Windows build (`build32\carpocalypse2.exe` + `build32\carpocalypse2.map`).

Related skills: `carpocalypse2-gameplay-diagnostics` (the game runs but plays wrong), `carpocalypse2-port-verification` (port bug patterns, C vs original asm).

## Workflow that works

1. **Build.** `build32` uses VS 2019 x86 + Ninja; `build64` uses VS 18 x64. Run `cmake --build build32` from a shell where `vcvars32.bat` has been called (a two-line .bat is easiest). `LNK1104: cannot open carpocalypse2.exe` means the game is still running: ask the user to close it, and don't kill it yourself.
   ```bat
   @call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
   cd /d "%~dp0" && cmake --build build32 2>&1
   ```
   (build64: `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat`.) Write the .bat with the file-writing tool, not `printf`/`echo` from Git Bash, which turns `\b`, `\r`, `\1` in the paths into control characters. `'vswhere.exe' is not recognized` from vcvars is harmless. The whole tree includes the test executables: after any change run `ctest --test-dir build32 --output-on-failure` and the same for build64 (the C-vs-asm parts are x86-only and compile out of build64).
2. **The user plays, you read the evidence.** You can't drive the game. Ask the user to reproduce the problem, then:
   - **Crash, already happened:** read the fault offset from the Application event log, then resolve it with `map_lookup.py`:
     ```powershell
     Get-WinEvent -FilterHashtable @{LogName='Application'; Id=1000} -MaxEvents 3 | Where-Object Message -like '*carpocalypse2*' | Format-List TimeCreated, Message
     ```
   - **Crash, reproducible:** launch it under `crashdbg.py`. You get registers and callers, which say *why* (NULL in which register, garbage index).
   - **Freeze:** run `hang_sample.py <pid>` while it is frozen (`Get-Process carpocalypse2`).
3. **Turn the offset into a source line** with `listing.py`. Reason from the exact line and its register values, not from the function name.
4. **A crash on a line that looks right** (a faithful line reading a garbage pointer) usually means memory was corrupted earlier: look for writes past a fixed array (unbounded walks, missing bounds) rather than patching the crashing line.
5. **Fix the root cause.** Then remove every temporary line before you report done. Wrong behaviour without a crash is `carpocalypse2-gameplay-diagnostics`. Its `c2_trace.h` logs to a file; `fprintf(stderr)` shows nothing, because the game is a windowed program.

Hang signatures seen in this codebase: a linked list turned into a cycle (an object added twice, or a queue overflowing into a neighbour), and a `for` loop that never advances because a cast call corrupts its arguments (see the `carpocalypse2-port-verification` skill, bug patterns).

## 1. Resolving Crash Addresses and Symbols

[map_lookup.py](./scripts/map_lookup.py) translates between RVAs, static addresses (`0x400000` base), and symbol names using the MSVC `/MAP` file:

```powershell
# RVA from Windows Application Event Log (event 1000 fault offset)
python .agents/skills/carpocalypse2-runtime-debugging/scripts/map_lookup.py build32\carpocalypse2.map 0xdc753

# Static address
python .agents/skills/carpocalypse2-runtime-debugging/scripts/map_lookup.py build32\carpocalypse2.map --static 0x4dc753

# Symbol lookup (with or without leading underscore)
python .agents/skills/carpocalypse2-runtime-debugging/scripts/map_lookup.py build32\carpocalypse2.map --sym gList_collision_infos
```

## 2. Catching Crashes Live

[crashdbg.py](./scripts/crashdbg.py) launches the 32-bit executable under the Windows Debug API and prints the faulting `Function+offset`, registers, and stack return-address candidates:

```powershell
python .agents/skills/carpocalypse2-runtime-debugging/scripts/crashdbg.py build32\carpocalypse2.exe --map build32\carpocalypse2.map
```

Useful flags:
- `--first-chance`: stop on the first access violation, even if handled.
- `--env NAME=VALUE`: pass extra environment variables (repeatable, e.g., `--env C2_WHEEL_DEBUG=1`).
- `--args "carpocalypse2.exe -NOCUTSCENE"`: full command line (`argv[0]` included).
- `--cwd <dir>`: working directory (defaults to the exe's folder).

For the 64-bit build use [crashdbg64.py](./scripts/crashdbg64.py) with `build64\carpocalypse2.exe --map build64\carpocalypse2.map`. A crash only on 64-bit is usually a pointer stored in a 4-byte field (`undefined4`, `int`, `tU32`), often where the game passes one struct as another (non-cars as cars), or decompiler-style code that walks structs through `int` addresses with 4-byte-pointer strides. [x64_truncations.py](./scripts/x64_truncations.py) `file.c ...` lists every such spot the x64 compiler sees; the debugger may not reproduce these (its debug heap changes memory), so this static check is often faster. The list of offsets already converted and the ones still raw is `carpocalypse2-port-verification/references/x64-remaining.md`.

First-chance access violations inside graphics or driver DLLs are usually handled and harmless. Only the unhandled one (first chance=0) is the crash.

## 3. Sampling Hangs / Infinite Loops

[hang_sample.py](./scripts/hang_sample.py) attaches briefly without a debugger, suspends threads, and samples `EIP` (plus stack callers when threads are in system DLLs):

```powershell
python .agents/skills/carpocalypse2-runtime-debugging/scripts/hang_sample.py <pid> --map build32\carpocalypse2.map --samples 40
```

Threads repeatedly hitting the same one or two functions in the exe indicate the spin. The exe name is taken from the map name (`carpocalypse2.map` -> `carpocalypse2.exe`).

## 4. Mapping `Function+offset` to C Source Lines

[listing.py](./scripts/listing.py) recompiles a single source file using the exact flags from `<build_dir>/build.ninja` with `/FAc` and prints the source line and assembly instructions around each hex offset:

```powershell
python .agents/skills/carpocalypse2-runtime-debugging/scripts/listing.py build32 src\carma2\common\world3.c MungeTrackModel 0x2d8 0x2c0
```

- Rebuild first if the source changed since the crash/hang.
- Pass `--plain` for standalone `.c` files containing naked asm (e.g., from `asm_extract.py`).
- Pass `--vcvars <path>` to override the default VS 2019 `vcvars32.bat`, and `--context N` to adjust surrounding instructions.

## 5. One-Off Live Memory Probes

[memlib.py](./scripts/memlib.py) provides `Map` and `Process` helpers that handle ASLR relocation (`Process.addr()` for static -> live, `Process.static()` for live -> map):

```python
from memlib import Map, Process
m = Map(r"build32\carpocalypse2.map")
p = Process(pid)
head = p.u32(p.addr(m.sym("_gList_collision_infos")))
```
