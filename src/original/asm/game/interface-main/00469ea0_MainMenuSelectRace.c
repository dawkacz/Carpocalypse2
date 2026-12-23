/* Original assembly of MainMenuSelectRace. interface-main.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00469ea0
int C2_NAKED C2_HOOK_FASTCALL MainMenuSelectRace(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            mov ecx, dword ptr [gFrontend_selected_item_index]
            xor esi, esi
            mov eax, ecx
            push edi
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gNumber_of_races]
            test eax, eax
            lea ebx, [ebp + ecx*8 + 0x189]
            jle L00469ef0
            mov edi, offset gRace_list
    L00469ed3:
            mov edx, edi
            mov ecx, ebx
            call DRStricmp
            test eax, eax
            je L00469ef4
            mov eax, dword ptr [gNumber_of_races]
            inc esi
            add edi, 0x244
            cmp esi, eax
            jl L00469ed3
    L00469ef0:
            mov esi, dword ptr [esp + 0x10]
    L00469ef4:
            mov eax, 0xb
            mov dword ptr [gProgram_state+0x78], esi
            mov dword ptr [ebp + 0x1ed4], eax
            mov dword ptr [ebp + 0x1ed0], eax
            mov eax, dword ptr [gMouse_in_use]
            test eax, eax
            jne L00469f79
            lea ebx, [esi + esi*8]
            or ecx, 0xffffffff
            shl ebx, 4
            add ebx, esi
            xor eax, eax
            shl ebx, 2
            lea edx, [ebp + 0x1f19]
            push 0xd
            lea edi, [ebx + gRace_list+0x80]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov dl, 0x52
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea esi, [ebp + 0x1f19]
            mov ecx, esi
            call MungeMetaCharactersChar
            mov ecx, dword ptr [ebx + gRace_list+0x194]
            mov dl, 0x4f
            push ecx
            mov ecx, esi
            call MungeMetaCharactersNum
            mov edx, dword ptr [ebx + gRace_list+0x1dc]
            mov ecx, esi
            push edx
            mov dl, 0x4c
            call MungeMetaCharactersNum
    L00469f79:
            mov eax, dword ptr [gProgram_state+0x78]
            mov ebx, dword ptr [gRace_groups]
            lea ecx, [eax + eax*8]
            shl ecx, 4
            add ecx, eax
            mov eax, dword ptr [ecx*4 + gRace_list+0x240]
            mov dword ptr [gCurrent_race_group], eax
            sub eax, ebx
            mov ecx, eax
            mov eax, 0x2aaaaaab
            imul ecx
            mov eax, edx
            mov ecx, 0xa
            sar eax, 1
            mov edx, eax
            shr edx, 0x1f
            add eax, edx
            cdq
            idiv ecx
            mov ecx, 0x4e
            inc edx
            push edx
            call IString_Get
            lea edx, [esp + 0x18]
            push eax
            push offset gMatchString_0058fd6c
            push edx
            call sprintf
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0x10
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0x439]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
            nop
            nop
            nop
    }
}
