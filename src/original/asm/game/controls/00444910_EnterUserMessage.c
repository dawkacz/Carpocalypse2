/* Original assembly of EnterUserMessage. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00444910
void C2_NAKED C2_HOOK_FASTCALL EnterUserMessage(void) {
    __asm {
            mov eax, dword ptr [gEntering_message]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            cmp eax, ebp
            push edi
            je L00444b85
            cmp dword ptr [gNet_mode], ebp
            je L00444b85
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x48], ebp
            je L00444b85
            call PDAnyKeyDown
            mov esi, eax
            mov eax, dword ptr [gEntering_message]
            mov ebx, 1
            cmp eax, ebx
            jne L0044496a
            cmp esi, -1
            jne L00444b85
            mov dword ptr [gEntering_message], 2
            call PDClearKeyboardBuffer
    L0044496a:
            _emit 0x39
        _emit 0x2d
        _emit 0x9c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            je L0044498c
            cmp esi, -1
            jne L00444b85
            _emit 0x89
        _emit 0x2d
        _emit 0x9c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov dword ptr [gEntering_message], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0044498c:
            _emit 0x3b
        _emit 0x35
        _emit 0x64
        _emit 0x0f
        _emit 0x59
        _emit 0x00
            jne L004449b1
            call PDGetTotalTime
            _emit 0x8b
        _emit 0x0d
        _emit 0x54
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            cmp eax, ecx
            jbe L004449aa
            mov eax, ecx
            add eax, 0x64
            jmp L004449c1
    L004449aa:
            mov esi, 0xfffffc18
            jmp L004449c6
    L004449b1:
            _emit 0x89
        _emit 0x35
        _emit 0x64
        _emit 0x0f
        _emit 0x59
        _emit 0x00
            call PDGetTotalTime
            add eax, 0x1f4
    L004449c1:
            _emit 0xa3
        _emit 0x54
        _emit 0xc4
        _emit 0x67
        _emit 0x00
    L004449c6:
            lea eax, [esi + 1]
            cmp eax, 0x47
            ja L00444a9c
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x444bb0]
            jmp dword ptr [ecx*4 + 0x444b8c]
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            or ecx, 0xffffffff
            shl edx, 1
            sub edx, eax
            xor eax, eax
            lea esi, [edx*4 + gNet_players+0x28]
            mov edi, esi
            repne scasb
            not ecx
            dec ecx
            mov ebp, ecx
            cmp ebp, 0x12
            jg L00444b85
            mov edx, offset gString+0x12
            mov edi, esi
            or ecx, 0xffffffff
            sub edx, ebp
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov byte ptr [ebp + edx], 0x3a
            mov byte ptr [ebp + edx + 1], 0x20
            mov ecx, edx
            mov byte ptr [gString+0x53], 0
            call NetSendHeadupToAllPlayers
            mov ecx, 0xe2
            mov byte ptr [gString+0x14], 0
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            _emit 0x89
        _emit 0x1d
        _emit 0x9c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            mov edi, offset gString+0x14
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, ebp
            jle L00444b85
            mov byte ptr [ecx + gString+0x13], al
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00444a9c:
            cmp esi, dword ptr [gKey_mapping+0x11c]
            jne L00444aaf
            _emit 0x89
        _emit 0x1d
        _emit 0x9c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00444aaf:
            cmp esi, 0x4b
            jl L00444b0f
            cmp esi, 0x69
            jg L00444b0f
            cmp esi, 0x51
            jl L00444b04
            cmp esi, 0x5a
            jg L00444b04
            cmp esi, 0x51
            mov eax, 9
            je L00444ad0
            lea eax, [esi - 0x52]
    L00444ad0:
            mov edi, dword ptr [eax*4 + gAbuse_text]
            cmp edi, ebp
            je L00444b85
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gString+0x14
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00444b04:
            mov dword ptr [gEntering_message], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00444b0f:
            call PDGetKeyboardCharacter
            cmp eax, ebp
            je L00444b85
    L00444b18:
            mov cl, al
            call PDConvertToASCIILessThan128
            mov dl, al
            mov edi, offset gString+0x14
            or ecx, 0xffffffff
            xor eax, eax
            and edx, 0xff
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0x3f
            jge L00444b7c
            mov byte ptr [ecx + gString+0x14], dl
            mov eax, dword ptr [gFonts+0xe94]
            and edx, 0xff
            cmp edx, eax
            jl L00444b5c
            mov esi, dword ptr [gFonts+0xe98]
            add eax, esi
            cmp edx, eax
            jl L00444b63
    L00444b5c:
            mov byte ptr [ecx + gString+0x14], 0
    L00444b63:
            push offset gString+0x14
            push offset gMatchFloat_005910ac
            mov byte ptr [ecx + gString+0x15], 0
            call dr_dprintf
            add esp, 8
    L00444b7c:
            call PDGetKeyboardCharacter
            cmp eax, ebp
            jne L00444b18
    L00444b85:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            mov edi, edi
            _emit 0x85
            _emit 0x4b
            _emit 0x44
            _emit 0x00
            _emit 0xa4
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0x7a
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0xe1
            _emit 0x49
            _emit 0x44
            _emit 0x00
            _emit 0xa4
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0xa4
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0x7a
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0x7a
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0x9c
            _emit 0x4a
            _emit 0x44
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x08
            _emit 0x01
            _emit 0x01
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x02
            _emit 0x03
            _emit 0x03
            _emit 0x04
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x05
            _emit 0x08
            _emit 0x06
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x07
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
