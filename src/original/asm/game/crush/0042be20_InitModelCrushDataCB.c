/* Original assembly of InitModelCrushDataCB. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042be20
intptr_t C2_NAKED C2_HOOK_CDECL InitModelCrushDataCB(br_actor* actor, void* data) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            sub esp, 0x28
            mov eax, dword ptr [ecx + 0x60]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            je L0042bf6c
            mov ebx, dword ptr [eax]
            test ebx, ebx
            je L0042bf6c
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L0042bf6c
            mov ebp, dword ptr [eax + 0x34]
            test ebp, ebp
            je L0042bf6c
            mov eax, dword ptr [ecx + 0xc]
            lea edi, [ecx + 0x2c]
            push edi
            lea ecx, [esp + 0x24]
            mov edx, dword ptr [eax + 0x60]
            lea eax, [ebx + 0x34]
            push eax
            push ecx
            mov esi, dword ptr [edx]
            mov dword ptr [esp + 0x48], 0x7f7fffff
            mov dword ptr [esp + 0x1c], 0x7f7fffff
            call BrMatrix34ApplyP
            add esp, 0xc
            add ebx, 0x40
            lea edx, [esp + 0x2c]
            push edi
            push ebx
            push edx
            call BrMatrix34ApplyP
            xor edx, edx
            add esp, 0xc
            cmp word ptr [esi + 0x10], dx
            jbe L0042bf6c
    L0042bea1:
            mov edi, dword ptr [esi + 8]
            mov eax, edx
            fld dword ptr [esp + 0x20]
            and eax, 0xffff
            fld dword ptr [esp + 0x24]
            fxch st(1)
            lea ecx, [eax + eax*4]
            shl ecx, 3
            fsub dword ptr [ecx + edi]
            fxch st(1)
            fsub dword ptr [ecx + edi + 4]
            lea eax, [ecx + edi]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [esp + 0x3c]
            fnstsw ax
            test ah, 1
            je L0042bf07
            fstp dword ptr [esp + 0x3c]
            mov word ptr [ebp + 8], dx
            jmp L0042bf09
    L0042bf07:
            fstp st(0)
    L0042bf09:
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [eax + ecx]
            fxch st(1)
            fsub dword ptr [eax + ecx + 4]
            add eax, ecx
            fld dword ptr [esp + 0x34]
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042bf5f
            fstp dword ptr [esp + 0x10]
            mov word ptr [ebp + 0xa], dx
            jmp L0042bf61
    L0042bf5f:
            fstp st(0)
    L0042bf61:
            inc edx
            cmp dx, word ptr [esi + 0x10]
            jb L0042bea1
    L0042bf6c:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x28
            ret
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
