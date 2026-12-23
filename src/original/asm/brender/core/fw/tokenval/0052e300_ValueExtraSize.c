/* Original assembly of ValueExtraSize. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052e300
br_size_t C2_NAKED C2_HOOK_STDCALL ValueExtraSize(void* block, br_tv_template_entry* tep) {
    __asm {
            mov eax, dword ptr [esp + 8]
            push esi
            push edi
            mov edi, dword ptr [esp + 0xc]
            test byte ptr [eax + 0xc], 8
            mov ecx, dword ptr [eax + 8]
            jne L0052e315
            add ecx, edi
    L0052e315:
            movsx edx, word ptr [eax + 0xe]
            lea esi, [edx - 2]
            cmp esi, 0x1b
            ja L0052e3cd
            xor edx, edx
            mov dl, byte ptr [esi + 0x52e414]
            jmp dword ptr [edx*4 + 0x52e3d4]
            mov eax, 8
            pop edi
            pop esi
            ret 8
            mov eax, 0xc
            pop edi
            pop esi
            ret 8
            mov eax, 0x10
            pop edi
            pop esi
            ret 8
            mov eax, 0x18
            pop edi
            pop esi
            ret 8
            mov eax, 0x40
            pop edi
            pop esi
            ret 8
            mov eax, 0x30
            pop edi
            pop esi
            ret 8
            mov eax, dword ptr [ecx]
            push eax
            call BrStrLen
            add eax, 4
            add esp, 4
            shr eax, 2
            shl eax, 2
            pop edi
            pop esi
            ret 8
            mov eax, dword ptr [ecx]
            mov ecx, 1
            test eax, eax
            je L0052e3a7
            mov edx, dword ptr [eax]
            add eax, 4
            test edx, edx
            je L0052e3a7
    L0052e39d:
            mov edx, dword ptr [eax]
            inc ecx
            add eax, 4
            test edx, edx
            jne L0052e39d
    L0052e3a7:
            lea eax, [ecx*4]
            pop edi
            pop esi
            ret 8
            mov ecx, dword ptr [eax + 0x10]
            test ecx, ecx
            je L0052e3cd
            mov ecx, dword ptr [ecx + 8]
            test ecx, ecx
            je L0052e3cd
            push eax
            push edi
            call ecx
            add esp, 8
            pop edi
            pop esi
            ret 8
    L0052e3cd:
            pop edi
            xor eax, eax
            pop esi
            ret 8
            _emit 0xb3
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x34
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x3e
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x48
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x52
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x66
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x5c
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x34
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x3e
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x48
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x52
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x66
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x5c
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x70
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x89
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0xcd
            _emit 0xe3
            _emit 0x52
            _emit 0x00
            _emit 0x00
            _emit 0x0f
            _emit 0x01
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x05
            _emit 0x06
            _emit 0x0f
            _emit 0x0f
            _emit 0x0f
            _emit 0x0f
            _emit 0x0f
            _emit 0x0f
            _emit 0x07
            _emit 0x07
            _emit 0x08
            _emit 0x08
            _emit 0x09
            _emit 0x09
            _emit 0x0a
            _emit 0x0a
            _emit 0x0b
            _emit 0x0b
            _emit 0x0c
            _emit 0x0c
            _emit 0x0d
            _emit 0x0e
    }
}
