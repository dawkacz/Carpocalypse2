/* Original assembly of DrawCockpitHands. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044b050
void C2_NAKED C2_HOOK_FASTCALL DrawCockpitHands(void) {
    __asm {
            mov eax, dword ptr [gProgram_state+0x8c]
            mov ecx, dword ptr [gProgram_state+0xac]
            cmp eax, ecx
            push esi
            jne L0044b160
            mov eax, dword ptr [gProgram_state+0x4c]
            test eax, eax
            je L0044b160
            mov eax, dword ptr [gProgram_state+0x50]
            test eax, eax
            jl L0044b160
            cmp dword ptr [gProgram_state+0x90], 2
            jne L0044b160
            fld dword ptr [gProgram_state+0x54c]
            fmul dword ptr [gFLOAT_00589d78]
            fild dword ptr [gProgram_state+0x40c]
            fxch st(1)
            fsubr dword ptr [gFLOAT_00589d7c]
            fxch st(1)
            sub esp, 8
            fmulp st(1), st(0)
            fmul qword ptr [gDOUBLE_00589d80]
            fstp qword ptr [esp]
            call floor
            add esp, 8
            call _ftol
            mov esi, eax
            test esi, esi
            jge L0044b0cc
            xor esi, esi
            jmp L0044b0d8
    L0044b0cc:
            mov eax, dword ptr [gProgram_state+0x40c]
            cmp esi, eax
            jl L0044b0d8
            lea esi, [eax - 1]
    L0044b0d8:
            mov eax, dword ptr [esi*4 + gProgram_state+0x218]
            test eax, eax
            je L0044b11c
            mov cx, word ptr [eax + 0x36]
            mov dx, word ptr [eax + 0x34]
            push ecx
            push edx
            mov dx, word ptr [esi*4 + gProgram_state+0x39c]
            push 0
            add dx, word ptr [gScreen_wobble_x]
            mov ecx, dword ptr [gBack_screen]
            push 0
            push eax
            mov ax, word ptr [esi*4 + gProgram_state+0x3b8]
            add ax, word ptr [gScreen_wobble_y]
            push eax
            call DRPixelmapRectangleMaskedCopy
    L0044b11c:
            mov eax, dword ptr [esi*4 + gProgram_state+0x234]
            test eax, eax
            je L0044b160
            mov cx, word ptr [eax + 0x36]
            mov dx, word ptr [eax + 0x34]
            push ecx
            push edx
            mov dx, word ptr [esi*4 + gProgram_state+0x3d4]
            push 0
            add dx, word ptr [gScreen_wobble_x]
            mov ecx, dword ptr [gBack_screen]
            push 0
            push eax
            mov ax, word ptr [esi*4 + gProgram_state+0x3f0]
            add ax, word ptr [gScreen_wobble_y]
            push eax
            call DRPixelmapRectangleMaskedCopy
    L0044b160:
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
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
