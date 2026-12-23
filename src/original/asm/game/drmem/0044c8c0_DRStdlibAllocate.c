/* Original assembly of DRStdlibAllocate. drmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044c8c0
C2_NAKED void* C2_HOOK_CDECL DRStdlibAllocate(br_size_t size, br_uint_8 type) {
    __asm {
            sub esp, 0x100
            push esi
            push edi
            mov edi, dword ptr [esp + 0x10c]
            test edi, edi
            je L0044c983
            push edi
            push 0
            _emit 0xff
        _emit 0x15
        _emit 0xa0
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xa4
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov esi, eax
            test esi, esi
            je L0044c943
            mov ecx, dword ptr [gPage_size]
            test ecx, ecx
            jne L0044c90e
            push offset gSystem_info
            _emit 0xff
        _emit 0x15
        _emit 0x50
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [gSystem_info]
            mov dword ptr [gPage_size], ecx
    L0044c90e:
            mov eax, ecx
            shl eax, 4
            cmp eax, edi
            jae L0044c938
    L0044c917:
            shl ecx, 4
            mov edx, eax
            sub edx, ecx
            lea ecx, [edx + esi]
            mov dl, byte ptr [edx + esi]
            mov byte ptr [ecx], dl
            mov cl, byte ptr [eax + esi]
            mov byte ptr [eax + esi], cl
            mov ecx, dword ptr [gPage_size]
            add eax, ecx
            cmp eax, edi
            jb L0044c917
    L0044c938:
            mov eax, esi
            pop edi
            pop esi
            add esp, 0x100
            ret
    L0044c943:
            mov eax, dword ptr [gNon_fatal_allocation_errors]
            test eax, eax
            jne L0044c983
            mov edx, dword ptr [esp + 0x110]
            push edi
            and edx, 0xff
            lea ecx, [esp + 0xc]
            mov eax, dword ptr [edx*4 + gMem_names]
            push eax
            push offset gMatchString_0058f444
            push ecx
            call sprintf
            add esp, 0x10
            lea edx, [esp + 8]
            push edx
            push 0x5e
            call FatalError
            add esp, 8
    L0044c983:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x100
            ret
            nop
            nop
    }
}
