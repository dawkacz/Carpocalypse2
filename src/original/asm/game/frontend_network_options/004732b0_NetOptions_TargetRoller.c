/* Original assembly of NetOptions_TargetRoller. frontend_network_options.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004732b0
int C2_NAKED C2_HOOK_FASTCALL NetOptions_TargetRoller(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push esi
            push edi
            mov ebx, ecx
            call PDGetTotalTime
            mov esi, dword ptr [gFrontend_net_last_roll]
            mov ecx, eax
            sub ecx, esi
            mov dword ptr [gFrontend_net_current_roll], eax
            cmp ecx, 0x12c
            jl L00473444
            mov edi, dword ptr [gFrontend_game_type]
            mov dword ptr [gFrontend_net_last_roll], eax
            mov eax, edi
            dec eax
            je L0047330f
            sub eax, 4
            je L00473301
            sub eax, 2
            jne L00473444
            mov eax, 0x7530
            mov esi, offset gTemporary_physics_render_buffer+0x232c0
            mov edx, eax
            jmp L0047331b
    L00473301:
            mov eax, 1
            mov esi, 0x64
            mov edx, eax
            jmp L0047331b
    L0047330f:
            mov eax, 1
            mov esi, 0x40
            mov edx, eax
    L0047331b:
            mov ecx, dword ptr [gFrontend_selected_item_index]
            cmp ecx, 0x1e
            jne L00473330
            mov ecx, dword ptr [gFrontend_net_options+0x1c]
            add ecx, eax
            jmp L0047333d
    L00473330:
            cmp ecx, 0x1d
            mov ecx, dword ptr [gFrontend_net_options+0x1c]
            jne L00473343
            sub ecx, eax
    L0047333d:
            mov dword ptr [gFrontend_net_options+0x1c], ecx
    L00473343:
            cmp ecx, edx
            jge L0047334b
            mov ecx, edx
            jmp L00473351
    L0047334b:
            cmp ecx, esi
            jle L00473357
            mov ecx, esi
    L00473351:
            mov dword ptr [gFrontend_net_options+0x1c], ecx
    L00473357:
            cmp edi, 7
            ja L0047343d
            jmp dword ptr [edi*4 + 0x47344c]
            push ecx
            lea edx, [ebx + 0x2479]
            push 0x655aa0
            push edx
            call sprintf
            add esp, 0xc
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
            mov eax, 0x10624dd3
            mov edi, 0x3c
            imul ecx
            sar edx, 6
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x91a2b3c5
            mov ecx, edx
            imul ecx
            add edx, ecx
            sar edx, 0xb
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x88888889
            mov esi, edx
            imul ecx
            mov eax, edx
            add eax, ecx
            sar eax, 5
            mov edx, eax
            shr edx, 0x1f
            add eax, edx
            cdq
            idiv edi
            mov eax, ecx
            mov ecx, 0x3c
            mov edi, edx
            cdq
            idiv ecx
            test esi, esi
            push edx
            push edi
            je L00473402
            push esi
            lea edx, [ebx + 0x2479]
            push 0x655b0c
            push edx
            call sprintf
            add esp, 0x14
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
    L00473402:
            lea eax, [ebx + 0x2479]
            push 0x655b00
            push eax
            call sprintf
            add esp, 0x10
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
            _emit 0x8b
        _emit 0x15
        _emit 0xf8
        _emit 0x5a
        _emit 0x65
        _emit 0x00
            lea ecx, [ebx + 0x2479]
            mov dword ptr [ebx + 0x2479], edx
            _emit 0xa0
        _emit 0xfc
        _emit 0x5a
        _emit 0x65
        _emit 0x00
            mov byte ptr [ecx + 4], al
    L0047343d:
            mov ecx, ebx
            call FuckWithWidths
    L00473444:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            ret
            mov edi, edi
            _emit 0x23
            _emit 0x34
            _emit 0x47
            _emit 0x00
            _emit 0x67
            _emit 0x33
            _emit 0x47
            _emit 0x00
            _emit 0x23
            _emit 0x34
            _emit 0x47
            _emit 0x00
            _emit 0x23
            _emit 0x34
            _emit 0x47
            _emit 0x00
            _emit 0x23
            _emit 0x34
            _emit 0x47
            _emit 0x00
            _emit 0x67
            _emit 0x33
            _emit 0x47
            _emit 0x00
            _emit 0x23
            _emit 0x34
            _emit 0x47
            _emit 0x00
            _emit 0x89
            _emit 0x33
            _emit 0x47
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
