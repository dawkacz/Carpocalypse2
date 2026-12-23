/* Original assembly of FancyDrawLine. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047d2b0
void C2_NAKED C2_HOOK_FASTCALL FancyDrawLine(br_pixelmap *pMap, int pX1, int pY1, int pX2, int pY2, br_uint_32 pColour, tU32 pTime_period) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebx, edx
            mov al, byte ptr [esi + 0x2c]
            mov dword ptr [esp + 0x10], esi
            cmp al, 3
            jne L0047d42f
            mov edi, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x20]
            mov ebp, dword ptr [esp + 0x1c]
            mov ecx, edi
            sub eax, ebx
            sub ecx, ebp
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x1c], ecx
            call PDGetTotalTime
            xor edx, edx
            mov ecx, 5
            div dword ptr [esp + 0x2c]
            xor edx, edx
            mov esi, dword ptr [esp + 0x28]
            div ecx
            mov eax, esi
            mov dword ptr [esp + 0x24], edx
            mov edx, dword ptr [gBack_screen]
            cmp byte ptr [edx + 0x2c], 3
            je L0047d320
            mov ecx, dword ptr [gRender_palette]
            mov edx, esi
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047d320:
            mov ecx, dword ptr [esp + 0x10]
            push eax
            mov eax, dword ptr [esp + 0x24]
            push edi
            push eax
            push ebp
            push ebx
            push ecx
            call BrPixelmapLine
            fild dword ptr [esp + 0x34]
            fild dword ptr [esp + 0x2c]
            add esp, 0x18
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x28]
            fcompp
            fnstsw ax
            test ah, 1
            je L0047d3d5
            mov edx, dword ptr [gBack_screen]
            mov eax, esi
            cmp byte ptr [edx + 0x2c], 3
            je L0047d375
            mov ecx, dword ptr [gRender_palette]
            mov edx, esi
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047d375:
            push eax
            lea eax, [edi - 1]
            mov ecx, dword ptr [esp + 0x14]
            push eax
            mov eax, dword ptr [esp + 0x28]
            push eax
            lea eax, [ebp - 1]
            push eax
            push ebx
            push ecx
            call BrPixelmapLine
            mov edx, dword ptr [gBack_screen]
            add esp, 0x18
            inc edi
            inc ebp
            mov cl, byte ptr [edx + 0x2c]
            mov eax, esi
            cmp cl, 3
            je L0047d3b5
            mov ecx, dword ptr [gRender_palette]
            mov edx, esi
            call PaletteEntry16Bit
            and eax, 0xffff
    L0047d3b5:
            mov ecx, dword ptr [esp + 0x10]
            push eax
            mov eax, dword ptr [esp + 0x24]
            push edi
            push eax
            push ebp
            push ebx
            push ecx
            call BrPixelmapLine
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x14
    L0047d3d5:
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [edx*4 + gMini_map_glowing_line_animation_indices]
            mov edx, dword ptr [esp + 0x20]
            dec edx
            mov ecx, dword ptr [eax*4 + gMini_map_glowing_line_palettes]
            push ecx
            mov ecx, dword ptr [esp + 0x14]
            push esi
            push edi
            push edx
            push ebp
            lea edx, [ebx - 1]
            call DRPixelmapBlendedLine
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [eax*4 + gMini_map_glowing_line_animation_indices]
            mov eax, dword ptr [esp + 0x20]
            inc eax
            mov edx, dword ptr [ecx*4 + gMini_map_glowing_line_palettes]
            mov ecx, dword ptr [esp + 0x10]
            push edx
            push esi
            push edi
            push eax
            push ebp
            lea edx, [ebx + 1]
            call DRPixelmapBlendedLine
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x14
    L0047d42f:
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x20]
            and eax, 0xffff
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            push edx
            push eax
            push ebx
            push esi
            call BrPixelmapLine
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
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
