/* Original assembly of PFForEveryFile2. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4d30
void C2_NAKED C2_HOOK_FASTCALL PFForEveryFile2(const char* path, tEnumPathCallback pCallback, void* data) {
    __asm {
            sub esp, 0x108
            push ebx
            push ebp
            push esi
            mov ebp, edx
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            xor edi, edi
            mov esi, offset gTwatVfsMountPoints+0x4
    L004b4d4d:
            mov eax, dword ptr [esi - 4]
            test eax, eax
            je L004b4d61
            mov edx, esi
            mov ecx, ebx
            call DRStricmp
            test eax, eax
            je L004b4d8e
    L004b4d61:
            add esi, 0x108
            inc edi
            cmp esi, offset gDisableTiffConversionStack+0x4
            jl L004b4d4d
            mov edx, dword ptr [esp + 0x11c]
            mov ecx, ebx
            push edx
            mov edx, ebp
            call PDEnumPath
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret 4
    L004b4d8e:
            mov eax, edi
            xor esi, esi
            shl eax, 5
            add eax, edi
            lea ebx, [eax*8 + gTwatVfsMountPoints]
            mov eax, dword ptr [eax*8 + gTwatVfsMountPoints+0x104]
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jle L004b4de0
            mov ebp, dword ptr [esp + 0x11c]
            xor edi, edi
    L004b4db5:
            mov edx, dword ptr [esp + 0x14]
            lea ecx, [edi + eax + 0xc]
            push ecx
            lea ecx, [esp + 0x1c]
            call PathCat
            mov edx, ebp
            lea ecx, [esp + 0x18]
            call dword ptr [esp + 0x10]
            mov eax, dword ptr [ebx + 0x104]
            inc esi
            add edi, 0x38
            cmp esi, dword ptr [eax + 4]
            jl L004b4db5
    L004b4de0:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x108
            ret 4
            nop
    }
}
