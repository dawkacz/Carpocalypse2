/* Original assembly of Controls_SwitchKeymapSet. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00472440

int C2_NAKED C2_HOOK_FASTCALL Controls_SwitchKeymapSet(tFrontend_spec* pFrontend) {
    __asm {
            mov eax, dword ptr [gFrontend_selected_item_index]
            sub esp, 0x100
            mov edx, offset gApplication_path
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            push 0x655ab8
            lea ecx, [esp + 0x14]
            lea ebp, [eax - 0x27]
            call PathCat
            mov dl, byte ptr [gKey_map_index]
            lea edi, [esp + 0x10]
            or ecx, 0xffffffff
            xor eax, eax
            add dl, 0x30
            repne scasb
            not ecx
            lea eax, [esp + 0x10]
            dec ecx
            sub eax, 5
            mov byte ptr [ecx + eax], dl
            lea ecx, [esp + 0x10]
            call PDFileUnlock
            mov edx, 0x655ab4
            lea ecx, [esp + 0x10]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L004724af
            push 9
            call FatalError
            add esp, 4
    L004724af:
            mov edi, offset gKey_mapping
    L004724b4:
            mov ecx, dword ptr [edi]
            push ecx
            push 0x58f418
            push esi
            call fprintf
            add esp, 0xc
            push esi
            push 0xd
            call fputc
            add esp, 8
            push esi
            push 0xa
            call fputc
            add edi, 4
            add esp, 8
            cmp edi, 0x74b714
            jl L004724b4
            mov ecx, esi
            call PFfclose
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x10]
            push 0x655ab8
            mov dword ptr [gKey_map_index], ebp
            call PathCat
            mov dl, byte ptr [gKey_map_index]
            lea edi, [esp + 0x10]
            or ecx, 0xffffffff
            xor eax, eax
            add dl, 0x30
            repne scasb
            not ecx
            lea eax, [esp + 0x10]
            dec ecx
            sub eax, 5
            mov byte ptr [ecx + eax], dl
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x10]
            call DRfopen
            mov edi, eax
            test edi, edi
            jne L00472545
            push 9
            call FatalError
            add esp, 4
    L00472545:
            mov esi, offset gKey_mapping
    L0047254a:
            push esi
            push 0x58f418
            push edi
            call fscanf
            add esi, 4
            add esp, 0xc
            cmp esi, 0x74b714
            jl L0047254a
            mov ecx, edi
            call PFfclose
            mov ecx, dword ptr [gKey_map_index]
            mov edx, 2
            add ecx, 0x27
            push ecx
            mov ecx, ebx
            call SelectThisItemIn
            mov ecx, ebx
            call RefreshScrollSet
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
            ret
            nop
            nop
            nop
            nop
    }
}
