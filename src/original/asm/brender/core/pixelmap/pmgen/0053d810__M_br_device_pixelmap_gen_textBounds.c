/* Original assembly of _M_br_device_pixelmap_gen_textBounds. pmgen.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053d810
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_gen_textBounds(br_device_pixelmap* self, br_rectangle* rect, br_font* font, const char* text) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0x10]
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            mov edi, dword ptr [esp + 0x1c]
            xor eax, eax
            mov dword ptr [esi], 0
            mov dword ptr [esi + 4], 0
            mov dword ptr [esi + 8], 0
            mov ax, word ptr [ebx + 6]
            test edi, edi
            mov dword ptr [esi + 0xc], eax
            je L0053d88d
            mov al, byte ptr [ebx]
            push edi
            test al, 1
            je L0053d877
            call BrStrLen
            add esp, 4
            test eax, eax
            jle L0053d86a
    L0053d853:
            movsx ecx, byte ptr [edi]
            mov edx, dword ptr [ebx + 0xc]
            movsx ecx, byte ptr [ecx + edx]
            mov edx, dword ptr [esi + 8]
            inc ecx
            add edx, ecx
            inc edi
            dec eax
            mov dword ptr [esi + 8], edx
            jne L0053d853
    L0053d86a:
            mov eax, dword ptr [esi + 8]
            dec eax
            mov dword ptr [esi + 8], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
    L0053d877:
            call BrStrLen
            xor edx, edx
            add esp, 4
            mov dx, word ptr [ebx + 4]
            inc edx
            imul eax, edx
            dec eax
            mov dword ptr [esi + 8], eax
    L0053d88d:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            ret
    }
}
