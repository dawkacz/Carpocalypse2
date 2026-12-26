/* Original assembly of NetSummary_Infunc. frontend_networksummary.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00473f40
int C2_NAKED C2_HOOK_FASTCALL NetSummary_Infunc(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            mov ebp, ecx
            xor ebx, ebx
            push esi
            push edi
            mov eax, dword ptr [ebp + 0xad1c]
            mov dword ptr [esp + 0x1c], ebp
            cmp eax, ebx
            jne L00473f79
            call LoadMenuSettings
            mov ecx, ebp
            call FuckWithWidths
            mov eax, dword ptr [ebp + 0x114]
            cmp eax, ebx
            je L00473f79
            mov dword ptr [eax + 0xb8c0], 1
    L00473f79:
            mov dword ptr [gFrontend_scrollbars_updated], ebx
            call EdgeTriggerModeOff
            call WaitForNoKeys
            call EdgeTriggerModeOn
            mov ecx, 0xd2
            mov dword ptr [gCurrent_frontend_scrollbars], ebx
            mov dword ptr [gConnected_items], ebx
            mov dword ptr [gPTR_00686508], ebx
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0x5229]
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
            mov ecx, 0xd3
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0x5381]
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
            mov ecx, 0xd4
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0x54d9]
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
            mov ecx, 0xd5
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0x5631]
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
            mov ecx, 0xb6
            call IString_Get
            mov edi, eax
            or ecx, 0xffffffff
            lea edx, [ebp + 0x5789]
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edx, dword ptr [gNumber_of_net_players]
            cmp edx, ebx
            jle L004740a6
            mov ecx, offset gPlayer_lookup_netsummary
    L0047409c:
            mov dword ptr [ecx], eax
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0047409c
    L004740a6:
            push offset SortScores
            push 4
            push edx
            push offset gPlayer_lookup_netsummary
            call qsort
            mov ecx, dword ptr [gNumber_of_net_players]
            add esp, 0x10
            cmp ecx, ebx
            mov dword ptr [esp + 0x14], ebx
            jle L00474288
            mov dword ptr [esp + 0x10], 0x686ec0
            add ebp, 0x117c
    L004740db:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            or ecx, 0xffffffff
            shl edx, 1
            sub edx, eax
            mov eax, 1
            mov dword ptr [ebp - 0x1020], eax
            mov dword ptr [ebp], eax
            mov dword ptr [ebp + 0x1020], eax
            lea ebx, [edx*4 + gNet_players]
            mov dword ptr [ebp + 0x2040], eax
            mov dword ptr [ebp + 0x3060], eax
            mov dword ptr [ebp + 0x4738], eax
            lea edi, [ebx + 0x28]
            xor eax, eax
            lea edx, [ebp - 0xff3]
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
            mov eax, dword ptr [ebx + 0x20]
            test eax, eax
            je L004741de
            mov edi, offset gMatchData_00655b48
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov dword ptr [esp + 0x18], eax
            mov edi, edx
            mov edx, dword ptr [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, 0x58
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            lea edi, [ebp - 0xff3]
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, offset gMatchData_00655b44
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            lea edi, [ebp - 0xff3]
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L004741de:
            mov eax, dword ptr [ebx + 0x7c]
            lea ecx, [ebp + 0x2d]
            push eax
            push 0x58f418
            push ecx
            call sprintf
            mov edx, dword ptr [ebx + 0x88]
            add esp, 0xc
            lea eax, [ebp + 0x104d]
            push edx
            push 0x58f418
            push eax
            call sprintf
            mov ecx, dword ptr [ebx + 0x90]
            add esp, 0xc
            lea edx, [ebp + 0x206d]
            push ecx
            push 0x58f418
            push edx
            call sprintf
            fild dword ptr [ebx + 0x90]
            fild dword ptr [ebx + 0x7c]
            add esp, 0xc
            fdivp st(1), st(0)
            fidiv dword ptr [gScores_for_places+0x14]
            _emit 0xdc
        _emit 0x0d
        _emit 0xf8
        _emit 0xa0
        _emit 0x58
        _emit 0x00
            call _ftol
            push eax
            lea eax, [ebp + 0x308d]
            push offset gMatchString_00655b3c
            push eax
            call sprintf
            mov eax, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [gNumber_of_net_players]
            add esp, 0xc
            inc eax
            add edi, 4
            add ebp, 0x158
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edi
            jl L004740db
            mov ebp, dword ptr [esp + 0x1c]
            xor ebx, ebx
    L00474288:
            cmp ecx, 0xc
            jge L004742f0
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov edx, 0xc
            sub edx, ecx
            lea eax, [ebp + eax*8 + 0x11a9]
    L004742a8:
            mov byte ptr [eax - 0x1020], 0
            mov byte ptr [eax], 0
            mov byte ptr [eax + 0x1020], 0
            mov byte ptr [eax + 0x2040], 0
            mov byte ptr [eax + 0x3060], 0
            mov dword ptr [eax - 0x104d], ebx
            mov dword ptr [eax - 0x2d], ebx
            mov dword ptr [eax + 0xff3], ebx
            mov dword ptr [eax + 0x2013], ebx
            mov dword ptr [eax + 0x3033], ebx
            mov dword ptr [eax + 0x470b], ebx
            add eax, 0x158
            dec edx
            jne L004742a8
    L004742f0:
            mov ecx, dword ptr [gCurrent_net_game]
            cmp dword ptr [ecx + 0x54], ebx
            je L00474331
            mov ecx, 0x48
            call GetMiscString
            mov edx, dword ptr [gCurrent_net_game]
            push eax
            mov ecx, dword ptr [edx + 0x74]
            add ecx, 0x3b
            call GetMiscString
            mov ecx, 0xcf
            push eax
            call GetMiscString
            push eax
            lea eax, [ebp + 0x6a59]
            push offset gMatchString_00655b1c
            push eax
            jmp L00474365
    L00474331:
            mov ecx, 0x47
            call GetMiscString
            mov ecx, dword ptr [gCurrent_net_game]
            push eax
            mov ecx, dword ptr [ecx + 0x74]
            add ecx, 0x3b
            call GetMiscString
            mov ecx, 0xcf
            push eax
            call GetMiscString
            lea edx, [ebp + 0x6a59]
            push eax
            push offset gMatchString_00655b1c
            push edx
    L00474365:
            call sprintf
            mov ecx, dword ptr [ebp + 0x104]
            add esp, 0x14
            xor eax, eax
            cmp ecx, ebx
            jle L00474396
            lea ecx, [ebp + 0x15c]
    L0047437f:
            mov dword ptr [ecx], 1
            mov edx, dword ptr [ebp + 0x104]
            inc eax
            add ecx, 0x158
            cmp eax, edx
            jl L0047437f
    L00474396:
            mov ecx, ebp
            call FuckWithWidths
            mov eax, 1
            mov dword ptr [gMouse_in_use], ebx
            pop edi
            pop esi
            pop ebp
            mov dword ptr [gFrontend_netsummary_first_iteration], eax
            pop ebx
            add esp, 0x10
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
    }
}
