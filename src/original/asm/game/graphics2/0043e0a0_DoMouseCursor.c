/* Original assembly of DoMouseCursor. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043e0a0
int C2_NAKED C2_HOOK_FASTCALL DoMouseCursor(void) {
    __asm {
            sub esp, 0xc
            push ebp
            push esi
            push edi
    L0043e0a6:
            call PDGetTotalTime
            mov edi, eax
            _emit 0xa1
        _emit 0x98
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            test eax, eax
            je L0043e0bc
            mov esi, edi
            sub esi, eax
            jmp L0043e0c1
    L0043e0bc:
            mov esi, 0x3e8
    L0043e0c1:
            cmp esi, 0x14
            jle L0043e0a6
            lea edx, [esp + 0x10]
            lea ecx, [esp + 0xc]
            call GetMousePosition
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [gMouse_last_pos]
            cmp eax, ecx
            jne L0043e0f2
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [gMouse_last_pos+0x4]
            cmp ecx, eax
            jne L0043e0f2
            xor ebp, ebp
            jmp L0043e0f7
    L0043e0f2:
            mov ebp, 1
    L0043e0f7:
            call EitherMouseButtonDown
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gMouse_in_use]
            test eax, eax
            jne L0043e111
            test ebp, ebp
            je L0043e3bd
    L0043e111:
            mov ecx, dword ptr [gMouse_last_pos]
            mov eax, dword ptr [esp + 0xc]
            cmp eax, ecx
            mov dword ptr [gMouse_in_use], 1
            jne L0043e144
            _emit 0xa1
        _emit 0xa8
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            mov edx, eax
            inc eax
            cmp edx, 5
            _emit 0xa3
        _emit 0xa8
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            jl L0043e166
            xor eax, eax
            _emit 0xa3
        _emit 0xa0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            jmp L0043e16b
    L0043e144:
            sub eax, ecx
            _emit 0xc7
        _emit 0x05
        _emit 0xa8
        _emit 0xc3
        _emit 0x67
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 3
            cdq
            idiv esi
            _emit 0xa3
        _emit 0xa0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            jmp L0043e16b
    L0043e166:
            _emit 0xa1
        _emit 0xa0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
    L0043e16b:
            cmp eax, -0xa
            jge L0043e174
            xor eax, eax
            jmp L0043e181
    L0043e174:
            xor ecx, ecx
            cmp eax, 0xa
            setg cl
            add ecx, 2
            mov eax, ecx
    L0043e181:
            _emit 0x3b
        _emit 0x05
        _emit 0xa4
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            je L0043e1a6
            _emit 0x8b
        _emit 0x35
        _emit 0x9c
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            mov edx, edi
            sub edx, esi
            cmp edx, 0xc8
            jb L0043e1a6
            _emit 0x89
        _emit 0x3d
        _emit 0x9c
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            _emit 0xa3
        _emit 0xa4
        _emit 0xc3
        _emit 0x67
        _emit 0x00
    L0043e1a6:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0xc]
            add ecx, -7
            mov dword ptr [gCurrent_cursor_index], 2
            lea edx, [eax - 7]
            mov eax, dword ptr [gNoTransients]
            test eax, eax
            jne L0043e234
            mov eax, dword ptr [gTransient_bitmap_index]
            and ecx, 0xfffffffc
            lea eax, [eax + eax*2]
            shl eax, 3
            mov dword ptr [eax + gTransient_bitmaps+0x8], ecx
            mov ecx, dword ptr [gNext_transient]
            mov dword ptr [eax + gTransient_bitmaps+0xc], edx
            mov dword ptr [eax + gTransient_bitmaps+0x4], 1
            mov dword ptr [eax + gTransient_bitmaps+0x10], ecx
            inc ecx
            mov dword ptr [gNext_transient], ecx
            mov ecx, dword ptr [eax + gTransient_bitmaps]
            xor edx, edx
            mov dx, word ptr [ecx + 0x36]
            push edx
            xor edx, edx
            mov dx, word ptr [ecx + 0x34]
            push edx
            mov edx, dword ptr [eax + gTransient_bitmaps+0xc]
            mov eax, dword ptr [eax + gTransient_bitmaps+0x8]
            push edx
            mov edx, dword ptr [gBack_screen]
            push eax
            push edx
            push 0
            push 0
            push ecx
            call BrPixelmapRectangleCopy
            add esp, 0x20
    L0043e234:
            _emit 0xa1
        _emit 0xdc
        _emit 0xfd
        _emit 0x58
        _emit 0x00
            sub eax, 0
            je L0043e3bd
            dec eax
            jne L0043e3bd
            mov ecx, 1
            call PossibleUnlock
            mov eax, dword ptr [esp + 0x10]
            _emit 0x8b
        _emit 0x0d
        _emit 0xe0
        _emit 0xfd
        _emit 0x58
        _emit 0x00
            mov edx, dword ptr [esp + 0xc]
            add eax, -9
            push eax
            push ecx
            mov ecx, dword ptr [gCursor_tinted_top]
            push 0
            dec edx
            call SetTintedPolySize
            _emit 0xa1
        _emit 0xe0
        _emit 0xfd
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 0x10]
            add ecx, -9
            push eax
            dec edx
            push ecx
            mov ecx, dword ptr [gCursor_tinted_left]
            push edx
            xor edx, edx
            call SetTintedPolySize
            mov eax, dword ptr [gCurrent_graf_data]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 4]
            _emit 0xa1
        _emit 0xe0
        _emit 0xfd
        _emit 0x58
        _emit 0x00
            sub edx, eax
            sub edx, ecx
            add edx, 9
            push edx
            push eax
            lea eax, [ecx + eax + 5]
            mov ecx, dword ptr [esp + 0x14]
            push eax
            lea edx, [ecx - 1]
            mov ecx, dword ptr [gCursor_tinted_bottom]
            call SetTintedPolySize
            mov edx, dword ptr [gCurrent_graf_data]
            _emit 0xa1
        _emit 0xe0
        _emit 0xfd
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [esp + 0xc]
            push eax
            mov edx, dword ptr [edx]
            sub edx, eax
            sub edx, ecx
            add edx, 9
            push edx
            mov edx, dword ptr [esp + 0x18]
            dec edx
            push edx
            lea edx, [ecx + eax + 5]
            mov ecx, dword ptr [gCursor_tinted_right]
            call SetTintedPolySize
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0xc]
            push 0x10
            add eax, -7
            push 0x10
            lea edx, [ecx - 7]
            mov ecx, dword ptr [gCursor_tinted_center]
            push eax
            call SetTintedPolySize
            mov ecx, dword ptr [gCursor_tinted_top]
            call TurnTintedPolyOn
            mov ecx, dword ptr [gCursor_tinted_left]
            call TurnTintedPolyOn
            mov ecx, dword ptr [gCursor_tinted_bottom]
            call TurnTintedPolyOn
            mov ecx, dword ptr [gCursor_tinted_right]
            call TurnTintedPolyOn
            mov ecx, dword ptr [gCursor_tinted_center]
            call TurnTintedPolyOn
            mov ecx, dword ptr [gCursor_tinted_top]
            call ProcessTintedPoly
            mov ecx, dword ptr [gCursor_tinted_left]
            call ProcessTintedPoly
            mov ecx, dword ptr [gCursor_tinted_bottom]
            call ProcessTintedPoly
            mov ecx, dword ptr [gCursor_tinted_right]
            call ProcessTintedPoly
            mov ecx, dword ptr [gCursor_tinted_center]
            call ProcessTintedPoly
            call RenderTintedPolys
            mov ecx, dword ptr [gCursor_tinted_top]
            call TurnTintedPolyOff
            mov ecx, dword ptr [gCursor_tinted_left]
            call TurnTintedPolyOff
            mov ecx, dword ptr [gCursor_tinted_bottom]
            call TurnTintedPolyOff
            mov ecx, dword ptr [gCursor_tinted_right]
            call TurnTintedPolyOff
            mov ecx, dword ptr [gCursor_tinted_center]
            call TurnTintedPolyOff
    L0043e3bd:
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 0x14]
            _emit 0x89
        _emit 0x3d
        _emit 0x98
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            mov dword ptr [gMouse_last_pos+0x4], eax
            pop edi
            mov eax, ebp
            pop esi
            mov dword ptr [gMouse_last_pos], edx
            _emit 0x89
        _emit 0x0d
        _emit 0xac
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            pop ebp
            add esp, 0xc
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
