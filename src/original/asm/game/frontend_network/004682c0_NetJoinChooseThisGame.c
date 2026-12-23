/* Original assembly of NetJoinChooseThisGame. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004682c0
int C2_NAKED C2_HOOK_FASTCALL NetJoinChooseThisGame(tFrontend_spec* pFrontend) {
    __asm {
            mov eax, dword ptr [gFrontend_selected_item_index]
            sub esp, 0x100
            mov edx, 0xffffffff
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov ecx, dword ptr [ebx + 0x880c]
            push edi
            sub eax, ecx
            js L00468306
            mov ecx, dword ptr [eax*8 + gGames_to_join]
            test ecx, ecx
            je L00468306
            mov esi, dword ptr [ecx + 0x54]
            test esi, esi
            jne L004682f9
            mov esi, dword ptr [ecx + 0x3c]
            test esi, esi
            je L00468306
    L004682f9:
            mov esi, dword ptr [ecx + 0x34]
            mov dword ptr [gLast_graph_sel], eax
            cmp esi, 0xc
            jl L0046830c
    L00468306:
            mov dword ptr [gLast_graph_sel], edx
    L0046830c:
            mov ecx, dword ptr [ebx + 0x880c]
            mov dword ptr [ebx + 0x1830], edx
            mov eax, dword ptr [gFrontend_selected_item_index]
            xor esi, esi
            cmp eax, ecx
            jl L0046832f
            cmp eax, dword ptr [ebx + 0x8810]
            jg L0046832f
            sub eax, ecx
            mov esi, eax
    L0046832f:
            mov eax, dword ptr [esi*8 + gGames_to_join]
            test eax, eax
            je L0046844c
            mov eax, dword ptr [eax + 0x74]
            test eax, eax
            jl L0046844c
            cmp eax, 7
            jg L0046844c
            call PDGetTotalTime
            sub eax, dword ptr [esi*8 + gGames_to_join+0x4]
            cmp eax, 0x3a98
            jb L00468389
            mov ecx, dword ptr [esi*8 + gGames_to_join]
            call NetDisposeGameDetails
            mov dword ptr [esi*8 + gGames_to_join], 0
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
            ret
    L00468389:
            mov eax, dword ptr [esi*8 + gGames_to_join]
            lea ecx, [esp + 0x10]
            add eax, 0xe
            push eax
            push offset gMatchString_00655730
            push ecx
            call sprintf
            mov edx, dword ptr [esi*8 + gGames_to_join]
            add esp, 0xc
            mov edi, eax
            mov ecx, dword ptr [edx + 0x74]
            add ecx, 0x3b
            call GetMiscString
            push eax
            lea eax, [esp + edi + 0x14]
            push offset gMatchString_00655724
            push eax
            call sprintf
            mov ecx, dword ptr [esi*8 + gGames_to_join]
            add esp, 0xc
            add edi, eax
            mov edx, dword ptr [ecx + 0x34]
            push edx
            lea eax, [esp + edi + 0x14]
            push offset gMatchString_00655714
            push eax
            call sprintf
            mov ecx, dword ptr [esi*8 + gGames_to_join]
            add esp, 0xc
            add edi, eax
            mov ecx, dword ptr [ecx + 0x40]
            add ecx, 0x44
            call GetMiscString
            mov edx, dword ptr [esi*8 + gGames_to_join]
            mov ebp, eax
            mov ecx, dword ptr [edx + 0x54]
            add ecx, 0x47
            call GetMiscString
            push eax
            push ebp
            lea eax, [esp + edi + 0x18]
            push offset gMatchString_00655700
            push eax
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x10]
            lea esi, [ebx + 0x29d9]
            push ecx
            push offset gMatchData_006556fc
            push esi
            call sprintf
            add esp, 0xc
            mov dl, 0x52
            mov ecx, esi
            push 0xd
            call MungeMetaCharactersChar
    L0046844c:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x100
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
