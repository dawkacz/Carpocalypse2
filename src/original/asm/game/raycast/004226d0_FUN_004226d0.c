/* Original assembly of FUN_004226d0. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004226d0
C2_NAKED tFace_ref* C2_HOOK_FASTCALL FUN_004226d0(const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_vector3* pHit_normal, br_scalar* pDistance, br_vector3* pHit_position, tFace_ref* pFaces, int pFace_count) {
    __asm {
            sub esp, 0x20
            mov eax, dword ptr [esp + 0x34]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x30]
            push esi
            push edi
            test eax, eax
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [ebp], 0x40000000
            jle L00422770
            mov edi, dword ptr [esp + 0x3c]
            mov ebx, dword ptr [esp + 0x34]
            mov esi, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x44], eax
    L00422702:
            lea eax, [esp + 0x24]
            lea ecx, [esp + 0x38]
            push eax
            mov eax, dword ptr [esp + 0x14]
            lea edx, [esp + 0x1c]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov ecx, esi
            call CheckSingleFace
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [ebp]
            fnstsw ax
            test ah, 1
            je L00422762
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [ebp], ecx
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [ebx], edx
            mov edx, dword ptr [esp + 0x24]
            mov dword ptr [ebx + 4], eax
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [ebx + 8], ecx
            mov ecx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x3c], esi
            mov dword ptr [edi], edx
            mov dword ptr [edi + 4], eax
            mov dword ptr [edi + 8], ecx
    L00422762:
            mov eax, dword ptr [esp + 0x44]
            add esi, 0x50
            dec eax
            mov dword ptr [esp + 0x44], eax
            jne L00422702
    L00422770:
            fld dword ptr [ebp]
            fcomp dword ptr [gFLOAT_00589968]
            fnstsw ax
            test ah, 1
            je L0042278e
            mov eax, dword ptr [esp + 0x3c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x14
    L0042278e:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x20
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
