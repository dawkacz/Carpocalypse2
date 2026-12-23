/* Original assembly of DrawMapSmallBlip. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004967c0
void C2_NAKED C2_HOOK_FASTCALL DrawMapSmallBlip(br_pixelmap* pScreen, tU32 pTime, const br_vector3 *pPos, int pColour) {
    __asm {
            sub esp, 0xc
            test dh, 1
            push ebx
            push ebp
            push esi
            mov esi, ecx
            je L004967d1
            xor ebx, ebx
            jmp L004967d5
    L004967d1:
            mov ebx, dword ptr [esp + 0x20]
    L004967d5:
            mov eax, dword ptr [esp + 0x1c]
            push offset gCurrent_race+0xed4
            lea ecx, [esp + 0x10]
            push eax
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            add esp, 0xc
            fnstsw ax
            test ah, 1
            jne L004968d8
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            mov dword ptr [esp + 0x20], edx
            fild dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L004968d8
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L004968d8
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004968d8
            cmp dword ptr [gMap_view], 2
            jne L00496863
            mov ecx, 1
            call PossibleLock
    L00496863:
            mov ecx, dword ptr [gBack_screen]
            cmp byte ptr [ecx + 0x2c], 3
            je L004968a5
            mov ecx, dword ptr [gRender_palette]
            mov edx, ebx
            call PaletteEntry16Bit
            fld dword ptr [esp + 0x10]
            movsx ebp, word ptr [esi + 0x28]
            mov bx, ax
            call _ftol
            imul ebp, eax
            fld dword ptr [esp + 0xc]
            call _ftol
            lea edx, [ebp + eax*2]
            mov eax, dword ptr [esi + 8]
            mov word ptr [edx + eax], bx
            jmp L004968c5
    L004968a5:
            fld dword ptr [esp + 0x10]
            movsx ebp, word ptr [esi + 0x28]
            call _ftol
            imul ebp, eax
            fld dword ptr [esp + 0xc]
            add ebp, dword ptr [esi + 8]
            call _ftol
            mov byte ptr [ebp + eax], bl
    L004968c5:
            cmp dword ptr [gMap_view], 2
            jne L004968d8
            mov ecx, 1
            call PossibleUnlock
    L004968d8:
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 8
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
            nop
    }
}
