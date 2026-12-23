/* Original assembly of NetHostChooseThisRace. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004691a0
int C2_NAKED C2_HOOK_FASTCALL NetHostChooseThisRace(tFrontend_spec* pFrontend) {
    __asm {
            push ecx
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            xor esi, esi
            push edi
            mov dword ptr [ebp + 0x1830], 1
            mov dword ptr [ebp + 0x2850], 0xffffffff
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [esp + 0x10], ebp
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gNumber_of_races]
            test eax, eax
            lea ebx, [ebp + ecx*8 + 0x189]
            jle L00469206
            mov edi, offset gRace_list
    L004691e9:
            mov edx, edi
            mov ecx, ebx
            call DRStricmp
            test eax, eax
            je L0046920a
            mov eax, dword ptr [gNumber_of_races]
            inc esi
            add edi, 0x244
            cmp esi, eax
            jl L004691e9
    L00469206:
            mov esi, dword ptr [esp + 0x10]
    L0046920a:
            lea ebx, [esi + esi*8]
            or ecx, 0xffffffff
            shl ebx, 4
            add ebx, esi
            xor eax, eax
            shl ebx, 2
            add ebp, 0x29d9
            mov dword ptr [gProgram_state+0x78], esi
            lea edi, [ebx + gRace_list+0x80]
            push 0xd
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov dl, 0x52
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call MungeMetaCharactersChar
            mov eax, dword ptr [ebx + gRace_list+0x194]
            mov dl, 0x4f
            push eax
            mov ecx, ebp
            call MungeMetaCharactersNum
            mov ecx, dword ptr [ebx + gRace_list+0x1dc]
            mov dl, 0x4c
            push ecx
            mov ecx, ebp
            call MungeMetaCharactersNum
            mov ecx, dword ptr [esp + 0x10]
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
