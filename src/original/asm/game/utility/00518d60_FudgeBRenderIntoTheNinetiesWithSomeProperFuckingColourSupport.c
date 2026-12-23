/* Original assembly of FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00518d60
tU32 C2_NAKED C2_HOOK_FASTCALL FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(br_pixelmap* pm, tU32 red, tU32 grn, tU32 blu, tU32 alp) {
    __asm {
            xor eax, eax
            mov al, byte ptr [ecx + 0x2c]
            add eax, -4
            cmp eax, 0x1b
            ja L00518e13
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x518e4c]
            jmp dword ptr [ecx*4 + 0x518e2c]
            mov eax, edx
            and eax, 0xf8
            jmp L00518df2
            mov ecx, dword ptr [esp + 8]
            mov eax, edx
            mov edx, dword ptr [esp + 4]
            and eax, 0xf8
            shl eax, 5
            and edx, 0xfc
            or eax, edx
            shr ecx, 3
            shl eax, 3
            and ecx, 0x1f
            or eax, ecx
            ret 0xc
            mov eax, dword ptr [esp + 0xc]
            shl eax, 8
            or eax, edx
            jmp L00518e15
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 4]
            and al, 0xf0
            and edx, 0xfffffff0
            shl eax, 4
            or eax, edx
            mov edx, dword ptr [esp + 8]
            shl eax, 4
            shr edx, 4
            or eax, edx
            and ecx, 0xfffffff0
            or eax, ecx
            ret 0xc
            mov eax, dword ptr [esp + 0xc]
            and edx, 0xf8
            and al, 0x80
            shl eax, 1
            or eax, edx
    L00518df2:
            mov edx, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 8]
            shl eax, 5
            and edx, 0xf8
            or eax, edx
            shr ecx, 3
            shl eax, 2
            and ecx, 0x1f
            or eax, ecx
            ret 0xc
    L00518e13:
            mov eax, edx
    L00518e15:
            mov ecx, dword ptr [esp + 4]
            shl eax, 8
            or eax, ecx
            mov ecx, dword ptr [esp + 8]
            shl eax, 8
            or eax, ecx
            ret 0xc
            mov edi, edi
            _emit 0x80
            _emit 0x8d
            _emit 0x51
            _emit 0x00
            _emit 0x89
            _emit 0x8d
            _emit 0x51
            _emit 0x00
            _emit 0x13
            _emit 0x8e
            _emit 0x51
            _emit 0x00
            _emit 0x13
            _emit 0x8e
            _emit 0x51
            _emit 0x00
            _emit 0xb1
            _emit 0x8d
            _emit 0x51
            _emit 0x00
            _emit 0xbc
            _emit 0x8d
            _emit 0x51
            _emit 0x00
            _emit 0xe2
            _emit 0x8d
            _emit 0x51
            _emit 0x00
            _emit 0x13
            _emit 0x8e
            _emit 0x51
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x05
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x06
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
