/* Original assembly of SplashScreenWith. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047b990
void C2_NAKED C2_HOOK_FASTCALL SplashScreenWith(const char* pPixmap_name) {
    __asm {
            push ebx
            push esi
            push edi
            mov edi, ecx
            push edi
            call BrMapFind
            mov esi, eax
            mov eax, dword ptr [gCurrent_splash]
            add esp, 4
            test eax, eax
            je L0047b9cc
            cmp esi, eax
            je L0047ba75
            test eax, eax
            je L0047b9cc
            push eax
            call BrMapRemove
            mov eax, dword ptr [gCurrent_splash]
            add esp, 4
            push eax
            call BrPixelmapFree
            add esp, 4
    L0047b9cc:
            mov ebx, dword ptr [gPixelFlags]
            mov ecx, esi
            test esi, esi
            mov dword ptr [gCurrent_splash], ecx
            jne L0047ba15
            mov ecx, edi
            call LoadPixelmap
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            mov dword ptr [gCurrent_splash], eax
            mov dl, byte ptr [ecx + 0x2c]
            mov ecx, eax
            call BRPM_convert
            mov ecx, dword ptr [gCurrent_splash]
            test ecx, ecx
            je L0047ba15
            push ecx
            call BrMapAdd
            mov ecx, dword ptr [gCurrent_splash]
            add esp, 4
    L0047ba15:
            test ecx, ecx
            mov dword ptr [gPixelFlags], ebx
            je L0047ba75
            call PixelmapSwapByteOrder
            mov eax, dword ptr [gCurrent_splash]
            mov dx, word ptr [eax + 0x36]
            mov cx, word ptr [eax + 0x34]
            push edx
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push 0
            push 0
            push eax
            push 0
            xor edx, edx
            call FRONTEND_Redraw
            xor ecx, ecx
            call PDScreenBufferSwap
            mov edx, dword ptr [gCurrent_splash]
            push edx
            call BrMapRemove
            mov eax, dword ptr [gCurrent_splash]
            add esp, 4
            push eax
            call BrPixelmapFree
            add esp, 4
            mov dword ptr [gCurrent_splash], 0
    L0047ba75:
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
    }
}
