/* Original assembly of PoshDrawLine. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047c740
void C2_NAKED C2_HOOK_FASTCALL PoshDrawLine(br_pixelmap* pDest, int pX1, br_scalar pAngle, int pY1, int pX2, int pY2, int pColour) {
    __asm {
            push ecx
            push ebx
            mov ebx, edx
            mov edx, dword ptr [esp + 0x1c]
            push esi
            mov esi, ecx
            test edx, edx
            mov dword ptr [esp + 8], esi
            jl L0047c791
            mov ecx, dword ptr [gBack_screen]
            mov eax, edx
            cmp byte ptr [ecx + 0x2c], 3
            je L0047c771
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047c771:
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x14]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push edx
            push eax
            push ecx
            push ebx
            push esi
            call BrPixelmapLine
            add esp, 0x18
            pop esi
            pop ebx
            pop ecx
            ret 0x14
    L0047c791:
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gMatchDouble_0058a1b8]
            push edi
            push ebp
            fnstsw ax
            test ah, 1
            jne L0047c8f1
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1c0]
            fnstsw ax
            test ah, 0x41
            je L0047c8f1
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1c8]
            fnstsw ax
            test ah, 0x41
            jne L0047c7e3
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1d0]
            fnstsw ax
            test ah, 1
            jne L0047c8f1
    L0047c7e3:
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1b8]
            fnstsw ax
            test ah, 0x41
            jne L0047c805
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1d8]
            fnstsw ax
            test ah, 1
            jne L0047c827
    L0047c805:
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1d0]
            fnstsw ax
            test ah, 0x41
            jne L0047c875
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gMatchDouble_0058a1e0]
            fnstsw ax
            test ah, 1
            je L0047c875
    L0047c827:
            mov eax, 1
            sub eax, edx
            mov edx, dword ptr [gBack_screen]
            cmp byte ptr [edx + 0x2c], 3
            je L0047c84c
            mov ecx, dword ptr [gRender_palette]
            mov edx, eax
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047c84c:
            mov edi, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x10]
            push eax
            lea eax, [edi - 1]
            push esi
            push eax
            lea ecx, [ebx - 1]
            push ebp
            push ecx
            push edx
            call BrPixelmapLine
            add esp, 0x18
            or edx, 0xffffffff
            jmp L0047c8c1
    L0047c875:
            mov ecx, dword ptr [gBack_screen]
            or eax, 0xffffffff
            sub eax, edx
            cmp byte ptr [ecx + 0x2c], 3
            je L0047c898
            mov ecx, dword ptr [gRender_palette]
            mov edx, eax
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047c898:
            mov edi, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x10]
            push eax
            lea edx, [edi - 1]
            push esi
            push edx
            lea eax, [ebx - 1]
            push ebp
            push eax
            push ecx
            call BrPixelmapLine
            add esp, 0x18
            mov edx, 1
    L0047c8c1:
            mov eax, dword ptr [esp + 0x28]
            sub edx, eax
            mov eax, dword ptr [gBack_screen]
            cmp byte ptr [eax + 0x2c], 3
            je L0047c8e4
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            and eax, 0xffff
            mov edx, eax
    L0047c8e4:
            push edx
            lea ecx, [edi + 1]
            push esi
            push ecx
            lea edx, [ebx + 1]
            push ebp
            push edx
            jmp L0047c96b
    L0047c8f1:
            mov ecx, dword ptr [gBack_screen]
            or eax, 0xffffffff
            sub eax, edx
            cmp byte ptr [ecx + 0x2c], 3
            je L0047c914
            mov ecx, dword ptr [gRender_palette]
            mov edx, eax
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047c914:
            mov esi, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esi + 1]
            push eax
            push edx
            lea eax, [ebp + 1]
            push edi
            push eax
            push ebx
            push ecx
            call BrPixelmapLine
            mov eax, dword ptr [esp + 0x40]
            mov edx, 1
            sub edx, eax
            mov eax, dword ptr [gBack_screen]
            add esp, 0x18
            cmp byte ptr [eax + 0x2c], 3
            je L0047c960
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            and eax, 0xffff
            mov edx, eax
    L0047c960:
            lea ecx, [esi - 1]
            push edx
            push ecx
            lea edx, [ebp - 1]
            push edi
            push edx
            push ebx
    L0047c96b:
            mov eax, dword ptr [esp + 0x24]
            push eax
            call BrPixelmapLine
            mov ecx, dword ptr [gBack_screen]
            mov edx, dword ptr [esp + 0x40]
            add esp, 0x18
            mov al, byte ptr [ecx + 0x2c]
            neg edx
            cmp al, 3
            je L0047c99d
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            and eax, 0xffff
            mov edx, eax
    L0047c99d:
            push edx
            mov edx, dword ptr [esp + 0x14]
            push esi
            push edi
            push ebp
            push ebx
            push edx
            call BrPixelmapLine
            add esp, 0x18
            pop ebp
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret 0x14
            nop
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
