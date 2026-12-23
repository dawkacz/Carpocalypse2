/* Original assembly of ARApplyFlap. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043c0e0
void C2_NAKED C2_HOOK_FASTCALL ARApplyFlap(br_actor* pActor, tS16 pAngle) {
    __asm {
            sub esp, 0xc
            push ebx
            mov ebx, ecx
            push esi
            push edi
            mov edi, dword ptr [ebx + 0x60]
            test edi, edi
            je L0043c234
            mov eax, dword ptr [edi + 8]
            test eax, eax
            je L0043c234
            mov esi, dword ptr [eax + 0x30]
            test esi, esi
            je L0043c234
            add word ptr [esi + 4], dx
            mov eax, dword ptr [edi]
            mov edx, dword ptr [eax + 8]
            xor eax, eax
            mov ax, word ptr [esi + 0xa]
            lea ecx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [esi + 0xe]
            lea ecx, [edx + ecx*8]
            lea eax, [eax + eax*4]
            fld dword ptr [edx + eax*8]
            fsub dword ptr [ecx]
            xor eax, eax
            fstp dword ptr [esp + 0xc]
            mov edx, dword ptr [edi]
            mov ax, word ptr [esi + 0xe]
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [edx + eax*8 + 4]
            fsub dword ptr [ecx + 4]
            xor eax, eax
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [edi]
            mov ax, word ptr [esi + 0xe]
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [edx + eax*8 + 8]
            fsub dword ptr [ecx + 8]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0043c1b3
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            jmp L0043c1cf
    L0043c1b3:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0xc], 0x3f800000
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [esp + 0x14], 0
    L0043c1cf:
            fld dword ptr [ecx + 8]
            fchs
            push ecx
            lea edi, [ebx + 0x2c]
            fstp dword ptr [esp]
            fld dword ptr [ecx + 4]
            fchs
            push ecx
            fstp dword ptr [esp]
            fld dword ptr [ecx]
            fchs
            push ecx
            fstp dword ptr [esp]
            push edi
            call BrMatrix34Translate
            mov cx, word ptr [esi + 4]
            add esp, 0x10
            lea eax, [esp + 0xc]
            push eax
            push ecx
            push edi
            call BrMatrix34PostRotate
            mov edx, dword ptr [ebx + 0xc]
            add esp, 0xc
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [eax]
            xor eax, eax
            mov ax, word ptr [esi + 0xc]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ecx + 8]
            mov ecx, dword ptr [eax + edx*8 + 8]
            lea eax, [eax + edx*8]
            push ecx
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax]
            push edx
            push eax
            push edi
            call BrMatrix34PostTranslate
            add esp, 0x10
    L0043c234:
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
