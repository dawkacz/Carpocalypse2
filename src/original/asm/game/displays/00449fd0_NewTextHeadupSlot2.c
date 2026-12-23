/* Original assembly of NewTextHeadupSlot2. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00449fd0
int C2_NAKED C2_HOOK_FASTCALL NewTextHeadupSlot2(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText, int pQueue_it) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 0x10], esi
            call PDGetTotalTime
            mov ecx, dword ptr [esp + 0x28]
            test ecx, ecx
            je L0044a0a4
            cmp esi, 4
            jne L0044a0a4
            mov edi, dword ptr [gLast_centre_headup]
            mov ecx, eax
            sub ecx, edi
            cmp ecx, 0x3e8
            jae L0044a0a4
            mov edx, dword ptr [gQueued_headup_count]
            cmp edx, esi
            jne L0044a039
            mov edx, 3
            mov ecx, 0xc9
            mov esi, offset gQueued_headups+0x10c
            mov edi, offset gQueued_headups
            mov dword ptr [gQueued_headup_count], edx
            rep movsd
    L0044a039:
            mov eax, edx
            mov ecx, dword ptr [esp + 0x1c]
            shl eax, 5
            add eax, edx
            mov edi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x28], 0xffffffff
            lea eax, [edx + eax*2]
            shl eax, 2
            mov dword ptr [eax + gQueued_headups], ebx
            mov dword ptr [eax + gQueued_headups+0x4], ecx
            mov ecx, dword ptr [esp + 0x20]
            lea ebx, [eax + gQueued_headups+0xc]
            mov dword ptr [eax + gQueued_headups+0x8], ecx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x28]
            and ecx, 3
            inc edx
            rep movsb
            mov dword ptr [gQueued_headup_count], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x10
    L0044a0a4:
            or edi, 0xffffffff
            mov edx, offset gHeadups
            xor ecx, ecx
    L0044a0ae:
            test esi, esi
            jl L0044a0bb
            cmp dword ptr [edx + 0x18], esi
            je L0044a216
    L0044a0bb:
            cmp dword ptr [edx], 0
            jne L0044a0c2
            mov edi, ecx
    L0044a0c2:
            inc ecx
            add edx, 0x164
            cmp ecx, 0x25
            jl L0044a0ae
            mov dword ptr [esp + 0x28], edi
    L0044a0d2:
            mov ecx, dword ptr [esp + 0x28]
            test ecx, ecx
            jl L0044a208
            cmp esi, 4
            jne L0044a0e8
            mov dword ptr [gLast_centre_headup], eax
    L0044a0e8:
            mov eax, dword ptr [gProgram_state+0x4c]
            mov edi, dword ptr [esp + 0x24]
            lea ecx, [eax + eax*4]
            lea eax, [esi + ecx*4]
            sub esi, 4
            lea edx, [eax + eax*4]
            lea eax, [eax + edx*2]
            lea ebp, [eax*4 + gProgram_state+0x7d4]
            mov eax, dword ptr [esp + 0x28]
            lea ecx, [eax + eax*4]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, dword ptr [esp + 0x20]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea ebx, [ecx*4 + gHeadups]
            mov ecx, offset gFonts
            lea eax, [eax + edx*4]
            lea edx, [ebx + 0x4c]
            shl eax, 5
            sub ecx, eax
            neg esi
            sbb esi, esi
            mov dword ptr [ebx + 0x148], ecx
            and esi, 0xfffffffd
            or ecx, 0xffffffff
            add esi, 5
            xor eax, eax
            mov dword ptr [ebx], esi
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            and ecx, 3
            rep movsb
            mov dword ptr [ebx + 0x18], eax
            mov ecx, dword ptr [ebp + 0x24]
            test eax, eax
            mov dword ptr [ebx + 0x40], ecx
            jl L0044a17f
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [ebx + 0x34], edx
            jmp L0044a186
    L0044a17f:
            mov dword ptr [ebx + 0x34], 0
    L0044a186:
            mov eax, dword ptr [ebp + 0x28]
            mov dword ptr [ebx + 0x3c], eax
            mov ecx, dword ptr [ebp + 0x10]
            mov dword ptr [ebx + 0x1c], ecx
            mov edx, dword ptr [ebp + 0x14]
            mov dword ptr [ebx + 0x20], edx
            mov eax, dword ptr [ebp + 0x18]
            mov dword ptr [ebx + 0x24], eax
            mov ecx, dword ptr [ebp + 0x1c]
            mov dword ptr [ebx + 0x28], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov dword ptr [ebx + 0x2c], edx
            mov eax, dword ptr [ebp]
            mov ecx, ebx
            mov dword ptr [ebx + 0xc], eax
            call MungeHeadupWidth
            mov ecx, dword ptr [ebx + 4]
            xor edi, edi
            add eax, ecx
            mov dword ptr [ebx + 0x10], eax
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [ebx + 8], ecx
            mov ecx, dword ptr [esp + 0x14]
            cmp ecx, edi
            je L0044a1dc
            mov eax, 0x3e8
            cdq
            idiv ecx
            mov dword ptr [ebx + 0x14], eax
            jmp L0044a1df
    L0044a1dc:
            mov dword ptr [ebx + 0x14], edi
    L0044a1df:
            mov esi, dword ptr [esp + 0x1c]
            mov dword ptr [ebx + 0x48], edi
            cmp esi, edi
            mov dword ptr [ebx + 0x38], edi
            je L0044a205
            call GetTotalTime
            add eax, esi
            mov dword ptr [ebx + 0x44], eax
            mov eax, dword ptr [esp + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x10
    L0044a205:
            mov dword ptr [ebx + 0x44], edi
    L0044a208:
            mov eax, dword ptr [esp + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x10
    L0044a216:
            mov dword ptr [esp + 0x28], ecx
            jmp L0044a0d2
            nop
    }
}
