/* Original assembly of PaletteOf16Bits. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005170c0
C2_NAKED __inline br_pixelmap* C2_HOOK_FASTCALL PaletteOf16Bits(br_pixelmap* pSrc) {
    __asm {
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push esi
            push edi
            test eax, eax
            mov ebx, ecx
            jne L005170fe
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L005170fe
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L005170fe:
            mov ecx, dword ptr [gPalette_changed]
            test ecx, ecx
            je L00517114
            cmp dword ptr [gPalette_source], ebx
            je L005171a4
    L00517114:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov edi, eax
    L0051711b:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L0051715c
            dec ecx
            je L00517142
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L0051717e
    L00517142:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            jmp L00517174
    L0051715c:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 6
            and eax, 0x7c00
            and edx, 0x3e0
    L00517174:
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            or eax, ecx
    L0051717e:
            mov word ptr [edi], ax
            add esi, 4
            add edi, 2
            cmp esi, 0x400
            jl L0051711b
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebx
    L005171a4:
            pop edi
            pop esi
            pop ebx
            ret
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
