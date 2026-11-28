# 64-bit compatibility still to do

The 32-bit build is the one that must match the original exe. The 64-bit build (`build64`, VS 18 x64) has to play the same game from the same C. A pointer is 8 bytes there, so any x86 offset, 4-byte pointer slot, or stride copied out of the asm lands on the wrong field. That is a crash or a silent wrong value, and it does not show up in the 32-bit tests.

Write one body that uses the field's name. `offsets.py` without `--x64` is the original offset; `--x64` is where it actually is. Do not add a second implementation under `#if UINTPTR_MAX == 0xffffffff` (bug pattern 7). The asm differential tests stay `#if defined(_M_IX86)` because they call the original instructions. For x64, run `x64_truncations.py` on the file and play `build64`.

## Already done

Leave these alone unless a 64-bit run shows they are still wrong.

- Replay chunks go through the reader structs and `PIPE_CHUNK_DATA` / `SIZE_OFFSET_PIPE_CHUNK` / `PIPE_CHUNK_LENGTH` in `piping.h`. The owner is pointer-sized, so the data starts at +8. In-memory replays from a 64-bit run are not interchangeable with 32-bit ones; do not stuff the pointers back into 32-bit slots to "fix" that.
- Pedestrian shapes and bones, drone path cubes and their materials, incident-camera pointers, detach, the dial UI, and crash earnings use named fields. `softness_factor` is the field that used to be `tCar_spec + 0x18d0` (it is `0x1a3c` on x64).
- `br_token_value` / `br_value` is 8 bytes. Smoke's extra-prim list is a typed array (`spark.c`). `DodgyModelUpdate` must keep model faces on x64: `v11group` face colours are 4 bytes and cannot hold a material pointer.
- `tCrush_info` has a `_WIN64` tail pad so `MoveNonCar` does not write flags onto the next slot's pointer. Replace that pad with the real tail fields when that path is next touched. Do not delete it first.

## Still raw x86 offsets in C

These are C, not the `__asm` blocks. Each one is a candidate, not an automatic bug: an offset into a packed byte buffer with no pointers in front of it (a `tNet_message` header is 0x18 of `undefined4`s, so `message + 0x1c` is still the first contents field) stays put. An offset into `tCar_spec`, `tPhysics_object`, `br_actor`, or anything with a pointer earlier in the struct does not.

Confirmed still raw:

| Where | What |
|---|---|
| `network.c` leave-race loop (~9275) | Five `tCar_spec*` clears at `0x1560`, `0x1564`, `0xc8`, `0x13ec`, `0x13f0`. Name them. |
| `flap.c` | `car + 0x18d0` is `softness_factor`, twice (~4994, ~5314). `pCar + 0xe24` (~6300) and `crush_spec + 0x14c` / `+ 0x150` are the same kind of walk. |
| `crush.c` `FUN_0043a560` | `pThis + 0x60`, then `pArg3 + 0x64` and `+ 0xe14`. `elem++` on an `int**` is fine; the byte offsets are not. |

Counts of `(tU8*)p + 0x…` still in C, highest first: `crush.c` 68, `powerups.c` 25, `network.c` 20, `flap.c` 16, `replay_workers.c` 13, `physics.c` 9, `smashing.c` 7, `controls.c` 7, `world.c` 7, `netgame.c` 5, `powerup.c` 4. Sweep a file by reading each site. Net-message stores of a player id and an index (`+0x1c`, `+0x20`, `+0x28` in `powerups.c` and `controls.c`) are the stable kind until the header grows a pointer.

## Pointers still cut to 32 bits

`python .agents/skills/carpocalypse2-runtime-debugging/scripts/x64_truncations.py <file.c>` (needs `build64` configured) lists C4311 / C4312 / C4302 / C4305 / C4047. A hit is a bug when the value is later used as a pointer. An address compared with an address, or a value used as a random seed, is not.

Same class, not always a warning: a stride taken from the asm (`* 12`, `* 0x14`, `* 0x34`, `* 0x60`) when the element contains a pointer. Use `sizeof`. `ApplySpinDampingFactor` (`physics.c`, `0x4bc8e0`) is still an empty stub; its asm walks a group at stride `0x60`. Port it with the real element size, not that constant.

## When you lift a new function

Capstone output is x86. The C you write from it must use field names and pointer-sized types (`uintptr_t`, the real pointer type) for anything the asm held in a register or a dword that is actually an address. A `tU32` local that is later cast back to a pointer is the bug `finteray.c` already fixed for shape points. Check the new function with `offsets.py` on both layouts before calling it done.
