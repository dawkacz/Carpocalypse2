/* Original assembly of BitObjectIsSufficientlyOutsideCarObjectToDetach. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00434910
int C2_NAKED C2_HOOK_FASTCALL BitObjectIsSufficientlyOutsideCarObjectToDetach(tPhysics_object* pObject) {
    __asm {
            sub esp, 0x18
            push ebx
            push esi
            push edi
            mov edi, ecx
            xor ebx, ebx
            mov ecx, dword ptr [edi + 0x188]
            mov eax, dword ptr [ecx + 0x50]
            test eax, eax
            jle L004349b2
            xor esi, esi
    L0043492d:
            mov eax, dword ptr [edi]
            lea ecx, [esi + ecx + 0x5c]
            add eax, 0x2c
            lea edx, [esp + 0x18]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [edi + 0x228]
            add esp, 0xc
            lea edx, [esp + 0x18]
            mov ecx, dword ptr [eax]
            lea eax, [esp + 0xc]
            add ecx, 0x2c
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [edi + 0x188]
            add esp, 0xc
            fld dword ptr [esi + ecx + 0x70]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esi + ecx + 0x6c]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fld dword ptr [esi + ecx + 0x68]
            fmul dword ptr [esp + 0xc]
            faddp st(1), st(0)
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            je L004349a6
            mov eax, dword ptr [ecx + 0x50]
            inc ebx
            add esi, 0x20
            cmp ebx, eax
            jl L0043492d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x18
            ret
    L004349a6:
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x18
            ret
    L004349b2:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            add esp, 0x18
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
