/* Original assembly of FUN_004b73a0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b73a0
void C2_NAKED C2_HOOK_FASTCALL FUN_004b73a0(tPhysics_object* pObject, const br_matrix34* pParent_matrix, const br_matrix34* pRoot_matrix) {
    __asm {
    L004b73a0:
            sub esp, 0x74
            push ebx
            push esi
            mov esi, ecx
            mov ebx, edx
            test esi, esi
            mov dword ptr [esp + 0xc], ebx
            mov dword ptr [esp + 8], esi
            je L004b7501
            push edi
            push ebp
            mov ebp, dword ptr [esp + 0x88]
            jmp L004b73c8
    L004b73c4:
            mov esi, dword ptr [esp + 0x10]
    L004b73c8:
            mov eax, dword ptr [esi + 0x19c]
            test ah, 4
            je L004b7438
            mov eax, dword ptr [esi + 0x228]
            lea ecx, [esp + 0x24]
            add eax, 0x8c
            push eax
            push ecx
            call BrMatrix34LPInverse
            add esp, 8
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x54]
            push edx
            push eax
            call BrMatrix34LPNormalise
            add esp, 8
            lea ecx, [esp + 0x54]
            lea edx, [esi + 0x8c]
            lea eax, [esp + 0x24]
            push ecx
            push edx
            push eax
            call BrMatrix34Mul
            mov ecx, dword ptr [esi + 0x228]
            add esp, 0xc
            add ecx, 0x1e8
            lea edx, [esp + 0x24]
            push ecx
            lea eax, [esi + 0x1e8]
            push edx
            push eax
            call BrMatrix34Mul
            add esp, 0xc
    L004b7438:
            mov edi, dword ptr [esi + 0x188]
            test edi, edi
            je L004b74ed
            mov eax, dword ptr [esi + 0x19c]
            test ah, 4
            je L004b7461
            mov ecx, dword ptr [esi + 0x224]
            push ebp
            mov edx, ebx
            call L004b73a0
            jmp L004b74ac
    L004b7461:
            lea esi, [edi + 0x14]
            push ebx
            lea ecx, [esp + 0x1c]
            push esi
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            lea edx, [esp + 0x18]
            mov ecx, esi
            push ebp
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [edi]
            cmp eax, 1
            je L004b748b
            cmp eax, 4
            jne L004b74ac
    L004b748b:
            lea esi, [edi + 0x44]
            push ebx
            lea edx, [esp + 0x1c]
            push esi
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esp + 0x18]
            push ebp
            push eax
            push esi
            call BrMatrix34TApplyV
            add esp, 0xc
    L004b74ac:
            mov eax, dword ptr [edi + 0x50]
            xor ebx, ebx
            test eax, eax
            jle L004b74e5
            lea esi, [edi + 0x68]
    L004b74b8:
            mov ecx, dword ptr [esp + 0x14]
            lea edx, [esp + 0x18]
            push ecx
            push esi
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esp + 0x18]
            push ebp
            push eax
            push esi
            call BrMatrix34TApplyV
            mov eax, dword ptr [edi + 0x50]
            add esp, 0xc
            inc ebx
            add esi, 0x20
            cmp ebx, eax
            jl L004b74b8
    L004b74e5:
            mov esi, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x14]
    L004b74ed:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            jne L004b73c4
            pop ebp
            pop edi
    L004b7501:
            pop esi
            pop ebx
            add esp, 0x74
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
