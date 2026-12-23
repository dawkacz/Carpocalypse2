/* Original assembly of DrawCheckpoint. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004969e0
void C2_NAKED C2_HOOK_FASTCALL DrawCheckpoint(br_pixelmap* pMap, int pCheckpoint, tU32 pTime, int pTarget) {
    __asm {
            push ebx
            push esi
            mov esi, edx
            push edi
            test esi, esi
            mov ebx, ecx
            jl L00496a04
            cmp esi, dword ptr [gCurrent_race+0x8]
            jge L00496a04
            mov eax, dword ptr [gTrack_version]
            test eax, eax
            jle L00496a04
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L00496a20
    L00496a04:
            push 0x68d8ec
            mov edx, 0x68d8e8
            mov ecx, 0x12c
            call Flash
            test eax, eax
            je L00496b08
    L00496a20:
            lea eax, [esi + esi*2]
            shl eax, 3
            sub eax, esi
            lea eax, [eax + eax*2]
            fld dword ptr [eax*4 + gCurrent_race+0x328]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            lea edi, [eax*4 + gCurrent_race+0x21c]
            fnstsw ax
            test ah, 1
            jne L00496b08
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x34]
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fcomp dword ptr [edi + 0x10c]
            fnstsw ax
            test ah, 0x41
            jne L00496b08
            fld dword ptr [edi + 0x110]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00496b08
            xor edx, edx
            mov dx, word ptr [ebx + 0x36]
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            fcomp dword ptr [edi + 0x110]
            fnstsw ax
            test ah, 0x41
            jne L00496b08
            cmp dword ptr [gMap_view], 2
            jne L00496aae
            mov ecx, 1
            call PossibleLock
    L00496aae:
            mov eax, dword ptr [gCheckpoint_digit_height]
            fild dword ptr [gCheckpoint_digit_center_y]
            imul esi, eax
            fsubr dword ptr [edi + 0x110]
            mov cx, ax
            push ecx
            mov ecx, dword ptr [gCheckpoint_numbers]
            mov dx, word ptr [ecx + 0x34]
            push edx
            push esi
            push 0
            push ecx
            call _ftol
            fild dword ptr [gCheckpoint_digit_center_x]
            push eax
            fsubr dword ptr [edi + 0x10c]
            call _ftol
            mov edx, eax
            mov ecx, ebx
            call DRPixelmapRectangleMaskedCopy
            cmp dword ptr [gMap_view], 2
            jne L00496b08
            mov ecx, 1
            call PossibleUnlock
    L00496b08:
            pop edi
            pop esi
            pop ebx
            ret 8
            nop
            nop
    }
}
