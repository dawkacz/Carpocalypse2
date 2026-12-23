/* Original assembly of FaceClip. clip.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054b730
C2_NAKED brp_vertex* C2_HOOK_STDCALL FaceClip(br_soft_renderer* self, brp_vertex* clip_in, br_uint_32 mask, br_uint_32 codes, int n, int* n_out) {
    __asm {
            sub esp, 0xc
            mov edx, dword ptr [esp + 0x14]
            push ebx
            mov bl, byte ptr [esp + 0x20]
            push ebp
            push esi
            push edi
            test bl, 0x10
            mov ebp, 0x6b0a60
            mov dword ptr [esp + 0x24], 1
            je L0054b78d
            mov esi, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x30]
            mov eax, esi
            and al, 0xf7
            push eax
            push 3
            push ecx
            push ebp
            push edx
            call ClipFaceToPlus1
            cmp eax, 3
            jge L0054b779
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054b779:
            mov dword ptr [esp + 0x24], 0
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
            jmp L0054b795
    L0054b78d:
            mov eax, dword ptr [esp + 0x30]
            mov esi, dword ptr [esp + 0x28]
    L0054b795:
            test bl, 0x20
            je L0054b7e4
            mov ecx, esi
            and ecx, 0xfffffff7
            push ecx
            push 3
            push eax
            push ebp
            push edx
            call ClipFaceToMinus1
            cmp eax, 3
            jge L0054b7bb
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054b7bb:
            mov edi, dword ptr [esp + 0x24]
            xor ecx, ecx
            test edi, edi
            sete cl
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L0054b7da
            mov edx, 0x6b0e60
            mov ebp, 0x6b0a60
            jmp L0054b7e4
    L0054b7da:
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
    L0054b7e4:
            test bl, 2
            je L0054b833
            mov ecx, esi
            and ecx, 0xfffffffd
            push ecx
            push 1
            push eax
            push ebp
            push edx
            call ClipFaceToPlus1
            cmp eax, 3
            jge L0054b80a
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054b80a:
            mov edi, dword ptr [esp + 0x24]
            xor ecx, ecx
            test edi, edi
            sete cl
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L0054b829
            mov edx, 0x6b0e60
            mov ebp, 0x6b0a60
            jmp L0054b833
    L0054b829:
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
    L0054b833:
            test bl, 1
            je L0054b882
            mov ecx, esi
            and ecx, 0xfffffffd
            push ecx
            push 1
            push eax
            push ebp
            push edx
            call ClipFaceToMinus1
            cmp eax, 3
            jge L0054b859
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054b859:
            mov edi, dword ptr [esp + 0x24]
            xor ecx, ecx
            test edi, edi
            sete cl
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L0054b878
            mov edx, 0x6b0e60
            mov ebp, 0x6b0a60
            jmp L0054b882
    L0054b878:
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
    L0054b882:
            test bl, 4
            je L0054b8d1
            mov ecx, esi
            and ecx, 0xfffffffb
            push ecx
            push 2
            push eax
            push ebp
            push edx
            call ClipFaceToPlus1
            cmp eax, 3
            jge L0054b8a8
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054b8a8:
            mov edi, dword ptr [esp + 0x24]
            xor ecx, ecx
            test edi, edi
            sete cl
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L0054b8c7
            mov edx, 0x6b0e60
            mov ebp, 0x6b0a60
            jmp L0054b8d1
    L0054b8c7:
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
    L0054b8d1:
            test bl, 8
            je L0054b91e
            and esi, 0xfffffffb
            push esi
            push 2
            push eax
            push ebp
            push edx
            call ClipFaceToMinus1
            cmp eax, 3
            jge L0054b8f5
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054b8f5:
            mov esi, dword ptr [esp + 0x24]
            xor ecx, ecx
            test esi, esi
            sete cl
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L0054b914
            mov edx, 0x6b0e60
            mov ebp, 0x6b0a60
            jmp L0054b91e
    L0054b914:
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
    L0054b91e:
            mov ecx, dword ptr [scache+0x110]
            test ecx, ecx
            je L0054bb51
            mov esi, dword ptr [esp + 0x20]
            xor ecx, ecx
            mov dword ptr [esp + 0x18], ecx
            lea ebx, [esi + 0x438]
            mov dword ptr [esp + 0x10], ebx
    L0054b940:
            cmp dword ptr [ebx - 8], 0xe1
            jne L0054bb1a
            mov esi, 0x40
            shl esi, cl
            mov ecx, dword ptr [esp + 0x2c]
            test esi, ecx
            je L0054bb1a
            _emit 0xd9
        _emit 0x03
            mov ecx, eax
            xor edi, edi
            shl ecx, 6
            test eax, eax
            fld dword ptr [ecx + edx - 0x38]
            fld dword ptr [ecx + edx - 0x34]
            fld dword ptr [ecx + edx - 0x30]
            fxch st(3)
            fmulp st(2), st(0)
            lea ecx, [ecx + edx - 0x40]
            mov dword ptr [esp + 0x30], edi
            fmul dword ptr [ebx + 4]
            lea esi, [eax - 1]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebx + 8]
            fld dword ptr [ecx + 4]
            fmul dword ptr [ebx - 4]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esp + 0x20]
            je L0054baea
            inc esi
            mov dword ptr [esp + 0x14], esi
    L0054b9ad:
            _emit 0xd9
        _emit 0x03
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0xc]
            fld dword ptr [ebx + 4]
            fxch st(3)
            fmul dword ptr [ebx - 4]
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [edx + 0x10]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [ebx + 8]
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fcom dword ptr [gMatchData_0058c9cc]
            fld dword ptr [esp + 0x20]
            fnstsw ax
            fcomp dword ptr [gMatchData_0058c9cc]
            test ah, 0x41
            fnstsw ax
            je L0054ba73
            test ah, 0x41
            jne L0054ba5a
            fcom dword ptr [gMatchData_0058c9cc]
            fnstsw ax
            test ah, 1
            je L0054ba5a
            fld st(0)
            fsub dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x28]
            mov eax, edx
            test ebx, ebx
            fdivr st(0), st(1)
            fstp dword ptr [esp + 0x20]
            je L0054ba43
            mov edi, ebp
            sub ecx, ebp
            sub edi, edx
    L0054ba25:
            test bl, 1
            je L0054ba3a
            lea esi, [eax + edi]
            fld dword ptr [ecx + esi]
            _emit 0xd8
        _emit 0x20
            fmul dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x00
            _emit 0xd9
        _emit 0x1e
    L0054ba3a:
            sar ebx, 1
            add eax, 4
            test ebx, ebx
            jne L0054ba25
    L0054ba43:
            mov eax, dword ptr [esp + 0x30]
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [ebp], 0x20000000
            add ebp, 0x40
            inc eax
            mov dword ptr [esp + 0x30], eax
    L0054ba5a:
            mov eax, dword ptr [esp + 0x30]
            mov edi, ebp
            add ebp, 0x40
            mov ecx, 0x10
            mov esi, edx
            inc eax
            rep movsd
            mov dword ptr [esp + 0x30], eax
            jmp L0054bace
    L0054ba73:
            test ah, 1
            je L0054bace
            fld dword ptr [esp + 0x20]
            fsub st(0), st(1)
            mov ebx, dword ptr [esp + 0x28]
            mov eax, ecx
            test ebx, ebx
            fdivr dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            je L0054bab7
            mov esi, ebp
            mov edi, edx
            sub esi, edx
            sub edi, ecx
    L0054ba98:
            test bl, 1
            je L0054baae
            fld dword ptr [eax + edi]
            _emit 0xd8
        _emit 0x20
            lea ecx, [eax + edi]
            fmul dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x00
            fstp dword ptr [ecx + esi]
    L0054baae:
            sar ebx, 1
            add eax, 4
            test ebx, ebx
            jne L0054ba98
    L0054bab7:
            mov eax, dword ptr [esp + 0x30]
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [ebp], 0x20000000
            add ebp, 0x40
            inc eax
            mov dword ptr [esp + 0x30], eax
    L0054bace:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, edx
            fstp dword ptr [esp + 0x20]
            add edx, 0x40
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0054b9ad
            mov edi, dword ptr [esp + 0x30]
    L0054baea:
            cmp edi, 3
            mov eax, edi
            jl L0054bb45
            mov esi, dword ptr [esp + 0x24]
            xor ecx, ecx
            test esi, esi
            sete cl
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L0054bb10
            mov edx, 0x6b0e60
            mov ebp, 0x6b0a60
            jmp L0054bb1a
    L0054bb10:
            mov edx, 0x6b0a60
            mov ebp, 0x6b0e60
    L0054bb1a:
            mov ecx, dword ptr [esp + 0x18]
            add ebx, 0x14
            inc ecx
            mov dword ptr [esp + 0x10], ebx
            cmp ecx, 6
            mov dword ptr [esp + 0x18], ecx
            jl L0054b940
            mov ecx, dword ptr [esp + 0x34]
            mov dword ptr [ecx], eax
            mov eax, edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054bb45:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x18
    L0054bb51:
            mov ecx, dword ptr [esp + 0x34]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [ecx], eax
            mov eax, edx
            pop ebx
            add esp, 0xc
            ret 0x18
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
            nop
            nop
    }
}
