/* Original assembly of FUN_004227a0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004227a0
C2_NAKED tFace_ref* C2_HOOK_FASTCALL FUN_004227a0(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pHit_normal, br_scalar* pBest_t, br_vector3* pHit_pos, tFace_ref** pFaces, int pFace_count) {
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
            jle L00422846
            mov edi, dword ptr [esp + 0x3c]
            mov ebx, dword ptr [esp + 0x34]
            mov esi, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x44], eax
    L004227d6:
            lea eax, [esp + 0x24]
            lea ecx, [esp + 0x38]
            push eax
            mov eax, dword ptr [esp + 0x14]
            lea edx, [esp + 0x1c]
            push ecx
            mov ecx, dword ptr [esi]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            call CheckSingleFace
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [ebp]
            fnstsw ax
            test ah, 1
            je L00422838
            mov ecx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [ebp], ecx
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x3c], edx
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [ebx], eax
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [ebx + 4], ecx
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [ebx + 8], edx
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [edi], eax
            mov dword ptr [edi + 4], ecx
            mov dword ptr [edi + 8], edx
    L00422838:
            mov eax, dword ptr [esp + 0x44]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x44], eax
            jne L004227d6
    L00422846:
            fld dword ptr [ebp]
            fcomp dword ptr [gFLOAT_00589968]
            fnstsw ax
            test ah, 1
            je L00422864
            mov eax, dword ptr [esp + 0x3c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x14
    L00422864:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x20
            ret 0x14
            push esi
            mov esi, dword ptr [esp + 0x14]
            push edi
            xor eax, eax
            mov ax, word ptr [esi + 0x174]
            xor edi, edi
            mov di, word ptr [esi + 0x176]
            sub edi, eax
            lea eax, [eax + eax*4]
            shl eax, 4
            add eax, offset gFace_list__car
            push edi
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push eax
            call RayCastThruFaceList
            pop edi
            pop esi
            ret 0x10
    }
}
