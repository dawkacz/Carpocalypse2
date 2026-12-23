/* Original assembly of PFfopen. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4780
C2_NAKED FILE* C2_HOOK_FASTCALL PFfopen(const char* pPath, const char* mode) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            mov ebx, ecx
            push esi
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], ebx
            mov esi, offset gTwatVfsMountPoints+0x104
    L004b4796:
            mov eax, dword ptr [esi - 0x104]
            test eax, eax
            je L004b47ef
            lea edi, [esi - 0x100]
            push edi
            push ebx
            call strstr
            add esp, 8
            cmp eax, ebx
            jne L004b47ef
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov eax, dword ptr [esi]
            xor edi, edi
            not ecx
            dec ecx
            lea ebp, [ecx + ebx + 1]
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jle L004b47ef
            xor ebx, ebx
    L004b47cf:
            mov ecx, dword ptr [esi]
            mov edx, ebp
            lea ecx, [ecx + ebx + 0xc]
            call DRStricmp
            test eax, eax
            je L004b4813
            mov edx, dword ptr [esi]
            inc edi
            add ebx, 0x38
            cmp edi, dword ptr [edx + 4]
            jl L004b47cf
            mov ebx, dword ptr [esp + 0x10]
    L004b47ef:
            add esi, 0x108
            cmp esi, offset gTwatVfsFiles+0xfc
            jl L004b4796
            mov eax, dword ptr [esp + 0x14]
            push eax
            push ebx
            call fopen
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004b4813:
            xor ecx, ecx
            mov eax, offset gTwatVfsFiles+0x10
    L004b481a:
            cmp dword ptr [eax], 0
            je L004b4834
            add eax, 0x10
            inc ecx
            cmp eax, offset gDisableTiffConversionStackPos
            jl L004b481a
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004b4834:
            mov edx, dword ptr [esi]
            mov eax, edi
            shl eax, 3
            sub eax, edi
            pop edi
            mov esi, dword ptr [edx + eax*8 + 0x3c]
            lea edx, [edx + eax*8]
            mov eax, ecx
            shl eax, 4
            mov dword ptr [eax + gTwatVfsFiles+0x10], esi
            mov dword ptr [eax + gTwatVfsFiles+0x14], esi
            mov edx, dword ptr [edx + 8]
            mov esi, dword ptr [eax + gTwatVfsFiles+0x10]
            add edx, esi
            pop esi
            mov dword ptr [eax + gTwatVfsFiles+0x18], edx
            mov dword ptr [eax + gTwatVfsFiles+0x1c], 0
            pop ebp
            lea eax, [ecx + 1]
            pop ebx
            add esp, 8
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
