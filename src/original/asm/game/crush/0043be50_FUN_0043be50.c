/* Original assembly of FUN_0043be50. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043be50
void C2_NAKED C2_HOOK_FASTCALL FUN_0043be50(br_model* pModel, const tCompressed_vector3* pVectors, const tU16* pDeltas) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            push 0x3f800000
            push 0xbf800000
            lea ecx, [esp + 0x18]
            call ExpandVector3
            xor ebx, ebx
            cmp word ptr [esi + 0x10], bx
            jbe L0043bef2
            mov ebp, dword ptr [esp + 0x2c]
            xor edi, edi
    L0043be7a:
            mov cx, word ptr [ebp]
            test cx, cx
            je L0043bee1
            push 0x41200000
            push 0
            call DRU16ToScalar
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fchs
            fstp dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [eax + edi]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            add eax, edi
            _emit 0xd9
        _emit 0x18
            mov ecx, dword ptr [esi + 8]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [ecx + edi + 4]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            lea eax, [ecx + edi + 4]
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            mov edx, dword ptr [esi + 8]
            fadd dword ptr [edx + edi + 8]
            lea eax, [edx + edi + 8]
            _emit 0xd9
        _emit 0x18
    L0043bee1:
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x10]
            add ebp, 2
            add edi, 0x28
            cmp ebx, eax
            jl L0043be7a
    L0043bef2:
            mov ax, word ptr [esi + 0x20]
            test al, 0x20
            je L0043bf11
            mov ecx, dword ptr [esi + 0x28]
            test ecx, ecx
            je L0043bf11
            mov dword ptr [ecx], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 4
    L0043bf11:
            or al, 0x20
            mov dword ptr [esi + 0x24], 0x431590
            mov word ptr [esi + 0x20], ax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 4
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
