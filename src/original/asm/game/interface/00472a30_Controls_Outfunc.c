/* Original assembly of Controls_Outfunc. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00472a30

int C2_NAKED C2_HOOK_FASTCALL Controls_Outfunc(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x100
            push esi
            push edi
            mov esi, offset gKey_names
    L00472a3d:
            mov eax, dword ptr [esi]
            push eax
            call BrMemFree
            add esi, 4
            add esp, 4
            cmp esi, offset gFrontend_C_model_to
            jl L00472a3d
            push 0x655ab8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0xc]
            call PathCat
            mov dl, byte ptr [gKey_map_index]
            lea edi, [esp + 8]
            or ecx, 0xffffffff
            xor eax, eax
            add dl, 0x30
            repne scasb
            not ecx
            lea eax, [esp + 8]
            dec ecx
            sub eax, 5
            mov byte ptr [ecx + eax], dl
            lea ecx, [esp + 8]
            call PDFileUnlock
            mov edx, 0x655ab4
            lea ecx, [esp + 8]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L00472aae
            push 9
            call FatalError
            add esp, 4
    L00472aae:
            mov edi, offset gKey_mapping
    L00472ab3:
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
            jl L00472ab3
            mov ecx, esi
            call PFfclose
            mov eax, 1
            pop edi
            pop esi
            add esp, 0x100
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
