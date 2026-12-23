---
name: carpocalypse2-capstone-lift
description: >-
  Disassemble the original Carmageddon II exe with Capstone and lift one
  function to C. Use when the user mentions Capstone, disassembling
  CARMA2_HW.EXE or Carma2_SW.exe, a stub with no __asm block, or turning
  binary or asm into C for this port. Also use when a // FUNCTION: CARMA2_HW
  address has no matching asm in the source, or when a table or
  struct initialiser (e.g. an interface spec) exists only in the exe.
---

# Carpocalypse2 Capstone lift (binary to asm to C)

Related: `carpocalypse2-port-verification` (the function already has an `__asm` block, struct offsets, differential tests, port bug patterns), `carpocalypse2-runtime-debugging` (a crash address in the running port, not in the original exe).

Use Capstone only when the original bytes are not already in the source. If the function has a file in `src/original/asm` or an `#else __asm { ... }` block, that text is the original code: extract it with `asm_extract.py` instead of disassembling the exe.

`CARMA2_HW.EXE` (and `Carma2_SW.exe`) live untracked in the repo root. Never commit them.

## Disassemble

`pip install capstone pefile`, then:

```powershell
python .agents/skills/carpocalypse2-capstone-lift/scripts/capstone_disasm.py 0x41ff20
python .agents/skills/carpocalypse2-capstone-lift/scripts/capstone_disasm.py 0x41ff20 --detail
python .agents/skills/carpocalypse2-capstone-lift/scripts/capstone_disasm.py 0x41ff20 --summary
```

The argument is the virtual address from `// FUNCTION: CARMA2_HW 0x...` or `reccmp-report/report.json`. The script stops at the next function. `--detail` prints `base`, `index` and `disp` for every memory operand. `--exe Carma2_SW.exe` reads the software-renderer exe the same way.

How to read the header:

| Line | Meaning |
|---|---|
| `incoming: ecx=arg edx=written` | ECX is a register argument. EDX is overwritten before it is read, so it is not an argument. |
| `frame: sub esp, 0x8c` | Locals live in that stack gap. |
| `ret 0x4` | The callee pops 4 bytes of stack arguments (one argument past the registers). A plain `ret` does not. |
| `no mov ebp, esp` | `[ebp+disp]` is a struct or a local the compiler kept in ebp, not a stack slot. `[esp+disp]` changes after every push. |
| `stack via ebp` | Only printed after `mov ebp, esp`. Negative disps are locals, `+0x8` and up are stack arguments. |
| `calls` / `jump table` | Call targets, and `jmp [reg*4 + imm]` entries read from the exe. |

A call's name comes from reccmp and can be wrong. `0x5334a0` is labelled `BrMatrix34Multiply` and is `BrMatrix34ApplyP`. Trust the address, then find that address in the source.

Capstone walks bytes in order. It does not follow jumps. The script reads a jump table it recognises and does not print those dwords as instructions. A one-off script (different range, one basic block, raw bytes) is in [references/lifting.md](references/lifting.md).

## Lift to C

1. Read the header, then the listing. Note the register arguments, the `ret` pop, every `[reg+disp]`, and each jump condition (`jl` is signed, `jb` is unsigned).
2. Match that to the prototype already declared (`C2_HOOK_FASTCALL` or `C2_HOOK_FAKE_THISCALL`). Do not invent a shorter prototype and do not cast the call. `CARPOCALYPSE2_THISCALL_EDX` is the dummy EDX of a fake thiscall: if every call site passes it, EDX is not a real argument and the first stack slot is the next real one. The full register and stack map is in [references/lifting.md](references/lifting.md).
3. Name every `[reg+disp]` with `offsets.py` from port-verification, on the 32-bit layout, and check the same field with `--x64`. A byte read in the asm stays `tU8` / `tS8`. A dword that is really a pointer is `uintptr_t` or the real pointer type, not `tU32`. The offsets still left raw, and the ones already converted, are in port-verification's [x64-remaining.md](../carpocalypse2-port-verification/references/x64-remaining.md).
4. Write the C in the existing function. Keep the `// FUNCTION: CARMA2_HW` comment. Comment a non-obvious flag test or an x87 subtract, not each instruction.
5. Three stack floats passed as `&first` are one `float v[3]` or a `br_vector3`, not three locals (bug pattern 10 in port-verification's `references/bug-patterns.md`).
6. Grep `NOT_IMPLEMENTED: CARMA2_HW 0x<address>` and wire each call site the way the asm does.
7. Before calling it done, check `references/bug-patterns.md` and add a differential test when the function can run under `ctest` (see port-verification).

## Worked fragment

`DoPullActorFromWorld` (`0x41ff20`) is `__fastcall` with one argument. The script reports `ecx=arg`, `edx=written`, no frame pointer. The first instructions are:

```
0041ff20  push     ecx
0041ff21  push     ebx
0041ff22  push     ebp
0041ff23  mov      ebx, ecx          ; ebx = the br_actor* (the fastcall argument)
0041ff25  push     esi
0041ff26  push     edi
0041ff27  xor      edi, edi
0041ff29  mov      eax, dword ptr [ebx + 0x5c]
0041ff2c  xor      ebp, ebp
0041ff2e  cmp      eax, edi
0041ff30  je       0x41ff3a          ; type_data == NULL: keep going
0041ff32  xor      eax, eax          ; already set: return NULL
0041ff34  pop      edi
0041ff35  pop      esi
0041ff36  pop      ebp
0041ff37  pop      ebx
0041ff38  pop      ecx
0041ff39  ret
```

`[ebx+0x5c]` is `br_actor.type_data` on x86 (`offsets.py br_actor.type_data`). The C is `if (actor->type_data != NULL) return NULL;`, not a naked read of ECX. The native build defines `C2_HOOK_FASTCALL` as nothing, so a body that reads ECX is wrong outside the matching build.
