/* Original assembly of SwapPixelmapInStorage. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00502d80
C2_NAKED br_pixelmap* C2_HOOK_FASTCALL SwapPixelmapInStorage(br_pixelmap* pNew, br_pixelmap* pOriginal, tBrender_storage* pStorage) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            mov ebx, ecx
            push esi
            xor esi, esi
            mov ecx, dword ptr [ebp + 0x10]
            push edi
            test ecx, ecx
            mov edi, edx
            jle L00502de1
            mov eax, dword ptr [ebp + 0x30]
    L00502d98:
            cmp edi, dword ptr [eax]
            je L00502db7
            inc esi
            add eax, 4
            cmp esi, ecx
            jl L00502d98
            mov ecx, offset gMaterial_shading_for_callback+0xc
            call PDFatalError
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L00502db7:
            push edi
            call BrMapRemove
            add esp, 4
            push edi
            call BrPixelmapFree
            mov eax, dword ptr [ebp + 0x30]
            add esp, 4
            push ebx
            mov dword ptr [eax + esi*4], ebx
            call BrMapAdd
            add esp, 4
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L00502de1:
            mov ecx, offset gMaterial_shading_for_callback+0xc
            call PDFatalError
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    }
}
