# From Capstone output to C

`capstone_disasm.py` covers one whole function. Use a short script only when you need a different window (one basic block, the bytes at a file offset, a table the script did not recognise).

## Bytes, then Capstone

Addresses in `// FUNCTION: CARMA2_HW` and in reccmp are virtual addresses. `CARMA2_HW.EXE`'s ImageBase is `0x400000`. The file offset is not `VA - ImageBase`: section alignment differs. Read through pefile.

```python
import capstone
import pefile

pe = pefile.PE('CARMA2_HW.EXE')
base = pe.OPTIONAL_HEADER.ImageBase
va = 0x41ff20
code = pe.get_data(va - base, 0x40)          # RVA, not file offset
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True                             # before disasm, or operands is empty
for ins in md.disasm(code, va):              # the address argument is the VA
    print('%08x  %s %s' % (ins.address, ins.mnemonic, ins.op_str))
    for op in ins.operands:
        if op.type == capstone.x86.X86_OP_MEM:
            print('   base', ins.reg_name(op.mem.base), 'disp', hex(op.mem.disp))
```

`md.disasm` stops at the first byte it will not decode. A jump table in the middle of the window looks like instructions. `jmp dword ptr [reg*4 + imm]` points at dwords of VAs; read them with `struct.unpack_from('<I', pe.get_data(imm - base, n * 4))` and do not lift those bytes.

This exe is 32-bit. `CS_MODE_64` will decode the same bytes as something else.

## Arguments

Matching builds compile `C2_HOOK_FASTCALL` and `C2_HOOK_FAKE_THISCALL` as `__fastcall`. Native builds compile them as ordinary cdecl. Write a normal C body with the declared arguments. The asm's registers are how the matching build passed those arguments, not locals to keep.

| At the first instruction | After `push ebp; mov ebp, esp` | What it is |
|---|---|---|
| ECX | saved by the prologue | argument 1 |
| EDX, if read before it is written | saved by the prologue | argument 2, unless call sites pass `CARPOCALYPSE2_THISCALL_EDX` |
| `[esp+4]` | `[ebp+8]` | first stack argument |
| `[esp+8]` | `[ebp+0xc]` | next stack argument |

`ret 4` pops one stack argument. `ret 8` pops two. A `ret` with no immediate pops none (the caller does), which is cdecl, or fastcall with no stack arguments.

Fake thiscall is fastcall with a dummy in EDX. `MoveJointedObject(pObject CARPOCALYPSE2_THISCALL_EDX, 0.f)` is ECX = object, EDX = 0, `[ebp+8]` = the float. Do not add the dummy to the C you write, and do not drop a real argument to make the call shorter. A cast to a shorter function type puts the real argument in the dummy slot (port bug pattern 1).

Without `mov ebp, esp` the compiler is using esp as the frame. Count the pushes since the entry point before treating `[esp+N]` as an argument or a local. A push or a `call` (4 bytes of return address) changes N.

## Struct fields

`mov eax, [ecx+0x5c]` is field offset `0x5c` of whatever ECX points at. Name it with port-verification's `offsets.py` against the 32-bit layout (`br_actor.type_data` is `0x5c`; on x64 the same field is not at `0x5c`). Write the field name. A later x64 build then moves with the struct. A read of a byte (`movsx ecx, byte ptr [...]`) must be a byte field.

An absolute address (`mov esi, [0x761a48]`) is a global. The script renames ones that have a `// GLOBAL: CARMA2_HW` marker or a reccmp entry. If it stays numeric, search the source for that address before inventing a name.

## Jumps

`jl` / `jg` / `jle` / `jge` are signed. `jb` / `ja` / `jbe` / `jae` are unsigned. `jecxz` is ECX == 0. A loop written `<=` in the asm and `<` in C is off by one (bug pattern 2).

`cmp reg, N` / `ja default` / `jmp [reg*4 + table]` has cases `0..N` (N+1 entries). `jae` has cases `0..N-1`. The script's entry list is those dwords. Each entry is a VA inside the function, the start of that case, not a function.

## x87

The instruction stream is the stack. `fld` pushes, `fstp` pops, `fst` does not. Write the expression, not a stack machine.

`fsubp st(1), st(0)` is `st1 = st1 - st0`, then pop. Swapping the two products is a real bug in this port (a panel that swings against the push). Decide which value is which before writing the C.

After `fcom` / `fcomp` / `fcompp`, `fnstsw ax` leaves the condition in AH:

| `test ah, …` | Bit | Means |
|---|---|---|
| `0x01` | C0 | ST < source |
| `0x40` | C3 | ST == source, or unordered |
| `0x41` | C0 or C3 | ST < source or ST == source |

`test ah, 0x41` / `je` is "ST > source". `test ah, 0x40` / `jne` is "equal". Copy the branch sense. An inverted compare here is bug pattern 11.

`call _ftol` truncates st(0) to an int and pops it. A C cast `(int)` matches that; `BrRadianToAngle` does not (bug pattern 17). Copy integer angle constants from the immediate, not from a degree conversion.

Precision: only what the asm stores (`fst` / `fstp` to memory) is a float. A chain of x87 operations
between stores runs at 80 bits, so write it in `double` and round at the store. Rounding every step to
float shifts results where values cancel or sit on a truncation edge (bug pattern 18).

## Data the source does not have

Sometimes the code is ported but its data is not: a matching-only `gMatchData_00659270[16]` dummy, or a
table the C needs. Read it from the exe with pefile and rebuild it as a C initialiser:

```python
import pefile, struct
pe = pefile.PE("CARMA2_HW.EXE"); base = pe.OPTIONAL_HEADER.ImageBase
words = struct.unpack("<75I", pe.get_data(0x659270 - base, 75 * 4))   # sizeof / 4 of the struct
```

Lay the words over the struct's fields in order (on x86 every int, float and pointer is one word).
Map pointer-sized values back to names with the `// FUNCTION:` / `// GLOBAL: CARMA2_HW 0x...` markers in
the source; a pointer into data that has no marker (flicettes, mouse areas) is another table to dump
the same way. A function pointer with no C name may be a one-instruction thunk: disassemble it
(`0x4943f0` was just `jmp FadePaletteDown`, ported as `QuitVerifyStart`). Values the code patches at
run time (the quit screen's `first_opening_flic`) stay in the initialiser at their file value and
are set by the code as before. `DoVerifyQuit`'s spec in `mainmenu.c` is the worked example.

Constants (`// GLOBAL` floats and doubles) are checked in bulk by
`carpocalypse2-port-verification/scripts/check_constants.py`.

