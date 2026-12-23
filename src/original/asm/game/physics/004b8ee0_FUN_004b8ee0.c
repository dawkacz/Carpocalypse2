/* Original assembly of FUN_004b8ee0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b8ee0
void C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004b8ee0(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time) {
    __asm {
            sub esp, 0x1c
            push ebx
            push edi
            mov edi, dword ptr [esp + 0x28]
            mov ebx, ecx
            lea edx, [esp + 8]
            push edi
            mov dword ptr [esp + 0xc], 0
            call FUN_004b9230
            mov ecx, dword ptr [esp + 8]
            test ecx, ecx
            je L004b8fd6
            mov eax, dword ptr [ecx + 0x230]
            test eax, eax
            je L004b8fd6
            push esi
            push edi
            mov esi, ecx
            call FUN_004b8fe0
            mov edi, dword ptr [esi + 0x230]
    L004b8f26:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x188]
            add eax, 0x2c
            add ecx, 8
            push eax
            lea edx, [esp + 0x14]
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esi + 0x188]
            add esp, 0xc
            add eax, 0x2c
            add ecx, 0x14
            lea edx, [esp + 0x1c]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x28]
            add esp, 0xc
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fsub dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [esi + 0x228]
            fld dword ptr [esp + 0x10]
            mov eax, dword ptr [eax]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov ecx, dword ptr [esi + 0x228]
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [ecx]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov edx, dword ptr [esi + 0x228]
            fld dword ptr [esp + 0x18]
            mov eax, dword ptr [edx]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov esi, dword ptr [esi + 0x230]
            mov edi, dword ptr [esi + 0x230]
            test edi, edi
            jne L004b8f26
            mov ecx, ebx
            call WriteNewPositions
            pop esi
    L004b8fd6:
            pop edi
            pop ebx
            add esp, 0x1c
            ret 4
            nop
            nop
    }
}
