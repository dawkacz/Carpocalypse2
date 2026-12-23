/* Original assembly of PipeSingleSmashRemoveFaces. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c8980
void C2_NAKED C2_HOOK_FASTCALL PipeSingleSmashRemoveFaces(br_model* pModel, int pCount, const void* pFaces, br_material* pMaterial) {
    __asm {
            push ecx
            push ebp
            mov ebp, dword ptr [gCrush_space]
            test ebp, ebp
            mov dword ptr [esp + 4], ecx
            je L004c89e3
            push edi
            mov eax, dword ptr [esp + 0x14]
            push esi
            mov esi, dword ptr [esp + 0x14]
            push ebx
            lea ebx, [edx*8]
            mov ecx, ebx
            mov dword ptr [ebp + 4], edx
            mov edx, ecx
            lea edi, [ebp + 8]
            shr ecx, 2
            mov dword ptr [ebp], eax
            add ebx, 8
            rep movsd
            mov ecx, edx
            and ecx, 3
            cmp ebx, 0x4000
            rep movsb
            jbe L004c89d0
            push 0x7d
            call FatalError
            add esp, 4
    L004c89d0:
            mov edx, dword ptr [esp + 0x10]
            push ebx
            push ebp
            mov ecx, 0x22
            call ARDoSingleSession
            pop ebx
            pop esi
            pop edi
    L004c89e3:
            pop ebp
            pop ecx
            ret 8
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
