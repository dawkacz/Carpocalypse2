/* Original assembly of BrSwapBlock. bswap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528240
C2_NAKED void* C2_HOOK_CDECL BrSwapBlock(void* block, int count, int size) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x14]
            push esi
            push edi
            lea eax, [ebp - 1]
            cmp eax, 7
            ja L005283a8
            jmp dword ptr [eax*4 + 0x5283f0]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            test edx, edx
            jle L005283e5
    L0052826b:
            mov cl, byte ptr [eax + 1]
            mov bl, byte ptr [eax]
            xor bl, cl
            mov byte ptr [eax], bl
            mov cl, bl
            mov bl, byte ptr [eax + 1]
            add eax, 2
            xor bl, cl
            mov byte ptr [eax - 1], bl
            mov cl, bl
            mov bl, byte ptr [eax - 2]
            xor bl, cl
            dec edx
            mov byte ptr [eax - 2], bl
            jne L0052826b
            mov eax, dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            test edx, edx
            jle L005283e5
    L005282a7:
            mov cl, byte ptr [eax + 2]
            mov bl, byte ptr [eax]
            xor bl, cl
            mov byte ptr [eax], bl
            mov cl, bl
            mov bl, byte ptr [eax + 2]
            add eax, 3
            xor bl, cl
            mov byte ptr [eax - 1], bl
            mov cl, bl
            mov bl, byte ptr [eax - 3]
            xor bl, cl
            dec edx
            mov byte ptr [eax - 3], bl
            jne L005282a7
            mov eax, dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            mov esi, dword ptr [esp + 0x18]
            test esi, esi
            jle L005283e5
            mov edx, dword ptr [esp + 0x14]
            lea eax, [edx + 2]
    L005282e6:
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [eax - 2]
            xor bl, dl
            mov cl, bl
            mov byte ptr [eax - 2], bl
            xor cl, dl
            mov dl, bl
            xor dl, cl
            mov byte ptr [eax + 1], cl
            mov cl, byte ptr [eax - 1]
            mov byte ptr [eax - 2], dl
            mov dl, byte ptr [eax]
            add eax, 4
            xor cl, dl
            mov byte ptr [eax - 5], cl
            mov bl, byte ptr [eax - 5]
            xor cl, dl
            xor bl, cl
            mov byte ptr [eax - 4], cl
            mov byte ptr [eax - 5], bl
            dec esi
            jne L005282e6
            mov eax, dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            mov esi, dword ptr [esp + 0x18]
            test esi, esi
            jle L005283e5
            mov eax, dword ptr [esp + 0x14]
            add eax, 6
    L00528338:
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [eax - 6]
            xor bl, dl
            mov cl, bl
            mov byte ptr [eax - 6], bl
            xor cl, dl
            mov dl, bl
            mov bl, byte ptr [eax - 5]
            xor dl, cl
            mov byte ptr [eax - 6], dl
            mov dl, byte ptr [eax]
            xor bl, dl
            mov byte ptr [eax + 1], cl
            mov cl, bl
            mov byte ptr [eax - 5], bl
            xor cl, dl
            mov dl, bl
            mov bl, byte ptr [eax - 4]
            xor dl, cl
            mov byte ptr [eax - 5], dl
            mov dl, byte ptr [eax - 1]
            xor bl, dl
            mov byte ptr [eax], cl
            mov cl, bl
            mov byte ptr [eax - 4], bl
            xor cl, dl
            mov dl, bl
            xor dl, cl
            mov byte ptr [eax - 1], cl
            mov cl, byte ptr [eax - 3]
            mov byte ptr [eax - 4], dl
            mov dl, byte ptr [eax - 2]
            add eax, 8
            xor cl, dl
            mov byte ptr [eax - 0xb], cl
            mov bl, byte ptr [eax - 0xb]
            xor cl, dl
            xor bl, cl
            mov byte ptr [eax - 0xa], cl
            mov byte ptr [eax - 0xb], bl
            dec esi
            jne L00528338
            mov eax, dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L005283a8:
            mov ecx, dword ptr [esp + 0x18]
            mov esi, dword ptr [esp + 0x14]
            test ecx, ecx
            jle L005283e5
            mov eax, ebp
            cdq
            sub eax, edx
            mov edi, eax
            mov eax, ecx
            sar edi, 1
    L005283bf:
            xor ecx, ecx
            test edi, edi
            jle L005283e0
            lea edx, [esi + ebp]
    L005283c8:
            mov bl, byte ptr [edx - 1]
            xor byte ptr [ecx + esi], bl
            mov bl, byte ptr [ecx + esi]
            xor byte ptr [edx - 1], bl
            mov bl, byte ptr [edx - 1]
            xor byte ptr [ecx + esi], bl
            inc ecx
            dec edx
            cmp ecx, edi
            jl L005283c8
    L005283e0:
            add esi, ebp
            dec eax
            jne L005283bf
    L005283e5:
            mov eax, dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            mov edi, edi
            _emit 0xe5
            _emit 0x83
            _emit 0x52
            _emit 0x00
            _emit 0x5b
            _emit 0x82
            _emit 0x52
            _emit 0x00
            _emit 0x97
            _emit 0x82
            _emit 0x52
            _emit 0x00
            _emit 0xd3
            _emit 0x82
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0x83
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0x83
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0x83
            _emit 0x52
            _emit 0x00
            _emit 0x25
            _emit 0x83
            _emit 0x52
            _emit 0x00
    }
}
