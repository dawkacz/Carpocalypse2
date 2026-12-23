/* Original assembly of FUN_00433b90. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00433b90
void C2_NAKED C2_HOOK_FASTCALL FUN_00433b90(br_model* pModel, const br_vector3* pOffset) {
    __asm {
            sub esp, 0x18
            fld dword ptr [ecx + 0x40]
            fld dword ptr [ecx + 0x44]
            fld dword ptr [ecx + 0x48]
            fxch st(2)
            fadd dword ptr [ecx + 0x34]
            fxch st(1)
            fadd dword ptr [ecx + 0x38]
            fxch st(2)
            fadd dword ptr [ecx + 0x3c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fxch st(2)
            fsub st(0), st(5)
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x10]
            fxch st(3)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 4]
            push esi
            xor esi, esi
            cmp word ptr [ecx + 0x10], si
            fstp dword ptr [esp + 0xc]
            fstp st(0)
            jbe L00433c41
    L00433bfe:
            mov edx, dword ptr [ecx + 8]
            mov eax, esi
            and eax, 0xffff
            fld dword ptr [esp + 4]
            lea eax, [eax + eax*4]
            shl eax, 3
            add edx, eax
            inc esi
            _emit 0xd8
        _emit 0x02
            _emit 0xd9
        _emit 0x1a
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [esp + 8]
            fadd dword ptr [eax + edx + 4]
            lea edx, [eax + edx + 4]
            _emit 0xd9
        _emit 0x1a
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [eax + edx + 8]
            lea eax, [eax + edx + 8]
            _emit 0xd9
        _emit 0x18
            cmp si, word ptr [ecx + 0x10]
            jb L00433bfe
    L00433c41:
            mov ax, word ptr [ecx + 0x20]
            test al, 0x20
            je L00433c5b
            mov edx, dword ptr [ecx + 0x28]
            test edx, edx
            je L00433c5b
            mov dword ptr [edx], 1
            pop esi
            add esp, 0x18
            ret
    L00433c5b:
            or al, 0x20
            mov dword ptr [ecx + 0x24], 0x431590
            mov word ptr [ecx + 0x20], ax
            pop esi
            add esp, 0x18
            ret
            nop
            nop
            nop
    }
}
