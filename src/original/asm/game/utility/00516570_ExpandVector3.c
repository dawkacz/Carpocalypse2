/* Original assembly of ExpandVector3. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516570
void C2_NAKED C2_HOOK_FASTCALL ExpandVector3(br_vector3* pDest, const tCompressed_vector3 *pSrc, float pMin, float pMax) {
    __asm {
            fld dword ptr [esp + 8]
            fsub dword ptr [esp + 4]
            xor eax, eax
            push esi
            mov ax, word ptr [edx]
            xor esi, esi
            mov dword ptr [esp + 0xc], eax
            xor eax, eax
            fild dword ptr [esp + 0xc]
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x0d
        _emit 0xd0
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fadd dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x19
            mov ax, word ptr [edx + 2]
            mov dword ptr [esp + 0xc], eax
            fild dword ptr [esp + 0xc]
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x0d
        _emit 0xd0
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fadd dword ptr [esp + 8]
            fstp dword ptr [ecx + 4]
            mov si, word ptr [edx + 4]
            mov dword ptr [esp + 0xc], esi
            pop esi
            fild dword ptr [esp + 8]
            fmul st(0), st(1)
            _emit 0xd8
        _emit 0x0d
        _emit 0xd0
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fadd dword ptr [esp + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
