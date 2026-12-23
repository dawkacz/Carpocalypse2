/* Original assembly of PFForEveryFile. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4c80
void C2_NAKED C2_HOOK_FASTCALL PFForEveryFile(const char* pThe_path, tPDForEveryFileRecurse_cbfn pAction_routine) {
    __asm {
            sub esp, 0x104
            push ebx
            push ebp
            push esi
            mov ebx, edx
            push edi
            mov dword ptr [esp + 0x10], ebx
            mov ebp, ecx
            xor edi, edi
            mov esi, offset gTwatVfsMountPoints+0x4
    L004b4c99:
            mov eax, dword ptr [esi - 4]
            test eax, eax
            je L004b4cad
            mov edx, esi
            mov ecx, ebp
            call DRStricmp
            test eax, eax
            je L004b4cd0
    L004b4cad:
            add esi, 0x108
            inc edi
            cmp esi, offset gDisableTiffConversionStack+0x4
            jl L004b4c99
            mov edx, ebx
            mov ecx, ebp
            call PDForEveryFile
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret
    L004b4cd0:
            mov eax, edi
            xor esi, esi
            shl eax, 5
            add eax, edi
            lea ebx, [eax*8 + gTwatVfsMountPoints]
            mov eax, dword ptr [eax*8 + gTwatVfsMountPoints+0x104]
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jle L004b4d22
            xor edi, edi
    L004b4cf0:
            lea ecx, [edi + eax + 0xc]
            mov edx, ebp
            push ecx
            lea ecx, [esp + 0x18]
            call PathCat
            lea ecx, [esp + 0x14]
            call dword ptr [esp + 0x10]
            mov eax, dword ptr [ebx + 0x104]
            inc esi
            add edi, 0x38
            cmp esi, dword ptr [eax + 4]
            jl L004b4cf0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret
    L004b4d22:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret
            nop
            nop
            nop
    }
}
