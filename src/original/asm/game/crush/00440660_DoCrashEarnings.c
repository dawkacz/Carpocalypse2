/* Original assembly of DoCrashEarnings. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00440660
int C2_NAKED C2_HOOK_FASTCALL DoCrashEarnings(tCar_spec* pCar1, tCar_spec* pCar2) {
    __asm {
            sub esp, 0x5c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            xor ebp, ebp
            mov ebx, 1
            mov dword ptr [esp + 0x18], edi
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x3c], ebp
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x48], ebp
            mov dword ptr [esp + 0x4c], ebp
            mov dword ptr [esp + 0x34], ebp
            call PDGetTotalTime
            cmp esi, ebp
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x28], ebp
            je L004406b5
            cmp dword ptr [esi + 0xc], 5
            jle L004406b5
            fld dword ptr [esi + 0x133c]
            jmp L004406bb
    L004406b5:
            fld dword ptr [gFloat_00589b64]
    L004406bb:
            call _ftol
            cmp edi, ebp
            mov dword ptr [esp + 0x50], eax
            mov ecx, 5
            je L004406f3
            cmp dword ptr [edi + 0xc], ecx
            jle L004406da
            fld dword ptr [edi + 0x133c]
            jmp L004406e0
    L004406da:
            fld dword ptr [gFloat_00589b64]
    L004406e0:
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            jne L004406f3
            mov dword ptr [esp + 0x44], ebx
            jmp L004406f7
    L004406f3:
            mov dword ptr [esp + 0x44], ebp
    L004406f7:
            cmp esi, ebp
            je L00440700
            cmp dword ptr [esi + 0xc], ecx
            jg L00440760
    L00440700:
            cmp edi, ebp
            je L0044125e
            cmp dword ptr [edi + 0xc], ecx
            jle L0044125e
            cmp esi, ebp
            je L00440754
            mov eax, dword ptr [esi + 0xc]
            cmp eax, ebp
            je L00440754
            cmp eax, 4
            je L0044072b
            cmp eax, 2
            je L0044072b
            cmp eax, 3
            jne L00440754
    L0044072b:
            mov eax, dword ptr [esi + 0xc8]
            cmp eax, ebp
            je L00440754
            cmp dword ptr [eax + 0xc], ecx
            jle L00440754
            cmp eax, edi
            je L00440754
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [edi + 0x13e4], eax
            mov edx, dword ptr [esi + 0xc8]
            mov dword ptr [edi + 0x13ec], edx
    L00440754:
            mov esi, edi
            xor edi, edi
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x18], edi
    L00440760:
            cmp edi, ebp
            je L004407b4
            mov eax, dword ptr [edi + 0xc]
            cmp eax, ecx
            jg L004407b4
            cmp eax, ebp
            je L004407b0
            cmp eax, 4
            je L0044077e
            cmp eax, 2
            je L0044077e
            cmp eax, 3
            jne L004407b0
    L0044077e:
            mov eax, dword ptr [edi + 0xc8]
            cmp eax, ebp
            je L004407b0
            cmp esi, ebp
            je L004407b0
            cmp dword ptr [esi + 0xc], ecx
            jle L004407b0
            cmp dword ptr [eax + 0xc], ecx
            jle L004407b0
            cmp eax, esi
            je L004407b0
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esi + 0x13e4], eax
            mov ecx, dword ptr [edi + 0xc8]
            mov dword ptr [esi + 0x13ec], ecx
    L004407b0:
            mov dword ptr [esp + 0x18], ebp
    L004407b4:
            cmp dword ptr [esi + 0x1d8], ebp
            jne L00441239
            mov edx, dword ptr [esp + 0x18]
            test edx, edx
            je L0044080c
            mov eax, dword ptr [edx + 0x1d8]
            test eax, eax
            jne L00441239
            test edx, edx
            je L0044080c
            fld dword ptr [edx + 0x133c]
            fcomp dword ptr [gMatchFloat_00589bd8]
            fnstsw ax
            test ah, 0x41
            je L0044080c
            mov edx, dword ptr [esp + 0x24]
            fld dword ptr [edx + 0x133c]
            fcomp dword ptr [gMatchFloat_00589bd8]
            fnstsw ax
            test ah, 0x41
            jne L00441239
            mov edx, dword ptr [esp + 0x18]
    L0044080c:
            mov esi, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esi + 0x6f4]
            cmp ecx, 2
            je L00440829
            cmp ecx, 3
            je L00440829
            test ecx, ecx
            je L00440829
            cmp ecx, 1
            jne L0044085b
    L00440829:
            fld dword ptr [esi + 0x13e0]
            fcomp qword ptr [gMatchDouble_00589be0]
            fnstsw ax
            test ah, 1
            je L00440843
            mov edi, 4
            jmp L0044085d
    L00440843:
            fld dword ptr [esi + 0x13e0]
            fcomp qword ptr [gMatchDouble_00589be8]
            mov edi, 5
            fnstsw ax
            test ah, 0x41
            je L0044085d
    L0044085b:
            mov edi, ecx
    L0044085d:
            fld dword ptr [esi + 0x13c4]
            fld dword ptr [esi + 0x13c0]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x40]
            fld st(1)
            fld dword ptr [esi + 0x13c8]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fcomp dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x2c], edi
            fnstsw ax
            fabs
            fstp dword ptr [esp + 0x38]
            test ah, 0x41
            jne L004408c4
            fcom dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            jne L004408c4
            fstp st(0)
            fld dword ptr [esi + 0x13c0]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 1
            je L004408bd
            mov eax, 2
            jmp L0044091d
    L004408bd:
            mov eax, 3
            jmp L0044091d
    L004408c4:
            fld dword ptr [esp + 0x30]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00440900
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            jne L00440900
            fld dword ptr [esi + 0x13c4]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 1
            je L004408fc
            mov eax, 1
            jmp L0044091d
    L004408fc:
            xor eax, eax
            jmp L0044091d
    L00440900:
            fld dword ptr [esi + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 1
            mov eax, 4
            jne L0044091d
            mov eax, 5
    L0044091d:
            xor ecx, ecx
            cmp edi, eax
            sete cl
            test edx, edx
            mov edi, ecx
            je L00440a6d
            mov ecx, dword ptr [edx + 0x6f4]
            cmp ecx, 2
            je L00440947
            cmp ecx, 3
            je L00440947
            test ecx, ecx
            je L00440947
            cmp ecx, 1
            jne L00440979
    L00440947:
            fld dword ptr [edx + 0x13e0]
            fcomp qword ptr [gMatchDouble_00589be0]
            fnstsw ax
            test ah, 1
            je L00440961
            mov ebp, 4
            jmp L0044097b
    L00440961:
            fld dword ptr [edx + 0x13e0]
            fcomp qword ptr [gMatchDouble_00589be8]
            mov ebp, 5
            fnstsw ax
            test ah, 0x41
            je L0044097b
    L00440979:
            mov ebp, ecx
    L0044097b:
            fld dword ptr [edx + 0x13c4]
            fld dword ptr [edx + 0x13c0]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x40]
            fld st(1)
            fld dword ptr [edx + 0x13c8]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fcomp dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x30], ebp
            fnstsw ax
            fabs
            fstp dword ptr [esp + 0x40]
            test ah, 0x41
            jne L004409f7
            fcom dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L004409f7
            fstp st(0)
            fld dword ptr [edx + 0x13c0]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 1
            je L004409e7
            mov eax, 2
            xor ecx, ecx
            cmp ebp, eax
            sete cl
            mov ebp, ecx
            jmp L00440a71
    L004409e7:
            mov eax, 3
            xor ecx, ecx
            cmp ebp, eax
            sete cl
            mov ebp, ecx
            jmp L00440a71
    L004409f7:
            fld dword ptr [esp + 0x38]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00440a45
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L00440a45
            fld dword ptr [edx + 0x13c4]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 1
            je L00440a38
            mov eax, 1
            xor ecx, ecx
            cmp ebp, eax
            sete cl
            mov ebp, ecx
            jmp L00440a71
    L00440a38:
            xor eax, eax
            xor ecx, ecx
            cmp ebp, eax
            sete cl
            mov ebp, ecx
            jmp L00440a71
    L00440a45:
            fld dword ptr [edx + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 1
            mov eax, 4
            jne L00440a62
            mov eax, 5
    L00440a62:
            xor ecx, ecx
            cmp ebp, eax
            sete cl
            mov ebp, ecx
            jmp L00440a71
    L00440a6d:
            mov ebp, dword ptr [esp + 0x50]
    L00440a71:
            test esi, esi
            mov ecx, 0x40000
            mov eax, 7
            je L00440b0c
            cmp dword ptr [esi + 0xc], eax
            jl L00440b0c
            test edx, edx
            je L00440b7f
            test edi, edi
            je L00440b7b
            fld dword ptr [esi + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            jne L00440b7b
            fld dword ptr [esi + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x41
            jne L00440acd
            mov eax, 1
            jmp L00440acf
    L00440acd:
            xor eax, eax
    L00440acf:
            xor ebx, ebx
            cmp dword ptr [esi + 0x135c], ebx
            setg bl
            xor ebx, eax
            je L00440b7b
            test dword ptr [esi + 0x12d0], ecx
            jne L00440afa
            cmp dword ptr [esi + 0x12dc], 0x8000
            jle L00440b7b
    L00440afa:
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [edx + 0x13ec], esi
            mov dword ptr [edx + 0x13e4], eax
            jmp L00440b7b
    L00440b0c:
            test edx, edx
            je L00440b7f
            cmp dword ptr [edx + 0xc], eax
            jl L00440b7b
            test ebp, ebp
            je L00440b7b
            fld dword ptr [edx + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            jne L00440b7b
            fld dword ptr [edx + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x41
            jne L00440b46
            mov eax, 1
            jmp L00440b48
    L00440b46:
            xor eax, eax
    L00440b48:
            xor ebx, ebx
            cmp dword ptr [edx + 0x135c], ebx
            setg bl
            xor ebx, eax
            je L00440b7b
            test dword ptr [edx + 0x12d0], ecx
            jne L00440b6b
            cmp dword ptr [edx + 0x12dc], 0x8000
            jle L00440b7b
    L00440b6b:
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esi + 0x13ec], edx
            mov dword ptr [esi + 0x13e4], eax
    L00440b7b:
            test edx, edx
            jne L00440bb7
    L00440b7f:
            mov ecx, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esi + 0x13e4]
            sub ecx, edi
            cmp ecx, 0x1388
            jge L00441251
            mov edi, dword ptr [esi + 0x13ec]
            mov ecx, 1
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x28], ecx
            jmp L00440d1a
    L00440bb7:
            test edi, edi
            je L00440c50
            fld dword ptr [esi + 0x13a4]
            fmul dword ptr [gFloat_00589ba8]
            fcomp dword ptr [edx + 0x13a4]
            fnstsw ax
            test ah, 0x41
            jne L00440c50
            fld dword ptr [esi + 0x13a4]
            fcomp dword ptr [gMatchFloat_00589bf0]
            fnstsw ax
            test ah, 0x41
            jne L00440c50
            test esi, esi
            je L00440c49
            cmp dword ptr [esi + 0xc], 7
            jl L00440c49
            fld dword ptr [esi + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            jne L00440c50
            fld dword ptr [esi + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x41
            jne L00440c22
            mov eax, 1
            jmp L00440c24
    L00440c22:
            xor eax, eax
    L00440c24:
            mov edi, dword ptr [esi + 0x135c]
            xor ebx, ebx
            test edi, edi
            setg bl
            xor ebx, eax
            je L00440c50
            test dword ptr [esi + 0x12d0], ecx
            jne L00440c49
            cmp dword ptr [esi + 0x12dc], 0x8000
            jle L00440c50
    L00440c49:
            mov edi, 1
            jmp L00440c54
    L00440c50:
            mov edi, dword ptr [esp + 0x48]
    L00440c54:
            test ebp, ebp
            je L00440ceb
            fld dword ptr [edx + 0x13a4]
            fmul dword ptr [gFloat_00589ba8]
            fcomp dword ptr [esi + 0x13a4]
            fnstsw ax
            test ah, 0x41
            jne L00440ceb
            fld dword ptr [edx + 0x13a4]
            fcomp dword ptr [gMatchFloat_00589bf0]
            fnstsw ax
            test ah, 0x41
            jne L00440ceb
            cmp dword ptr [edx + 0xc], 7
            jl L00440ce2
            fld dword ptr [edx + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            jne L00440ceb
            fld dword ptr [edx + 0x13c8]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x41
            jne L00440cbb
            mov eax, 1
            jmp L00440cbd
    L00440cbb:
            xor eax, eax
    L00440cbd:
            mov ebp, dword ptr [edx + 0x135c]
            xor ebx, ebx
            test ebp, ebp
            setg bl
            xor ebx, eax
            je L00440ceb
            test dword ptr [edx + 0x12d0], ecx
            jne L00440ce2
            cmp dword ptr [edx + 0x12dc], 0x8000
            jle L00440ceb
    L00440ce2:
            mov ecx, 1
            mov eax, ecx
            jmp L00440cf4
    L00440ceb:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, 1
    L00440cf4:
            mov ebx, dword ptr [gNet_mode]
            test ebx, ebx
            je L00441268
            test edi, edi
            je L00441268
            test eax, eax
            je L00441274
            mov dword ptr [esp + 0x34], ecx
    L00440d16:
            mov edi, dword ptr [esp + 0x10]
    L00440d1a:
            mov eax, dword ptr [esp + 0x34]
            test eax, eax
            jne L00440db7
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L00440d38
            test edi, edi
            je L00440d38
            cmp dword ptr [edi + 0xc], 7
            jge L00440db7
    L00440d38:
            test edx, edx
            je L00440d6a
            cmp dword ptr [edx + 0x13f0], esi
            jne L00440d6a
            mov eax, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [edx + 0x13e8]
            mov ebx, eax
            sub ebx, ebp
            cmp ebx, 0x2ee
            jge L00440d6e
            mov edi, esi
            mov dword ptr [esp + 0x28], ecx
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x14], edx
            jmp L00440db7
    L00440d6a:
            mov eax, dword ptr [esp + 0x1c]
    L00440d6e:
            test edx, edx
            je L00440d98
            cmp dword ptr [esi + 0x13f0], edx
            jne L00440d94
            mov ebp, dword ptr [esi + 0x13e8]
            mov ebx, eax
            sub ebx, ebp
            cmp ebx, 0x2ee
            jge L00440d94
            mov dword ptr [esp + 0x28], ecx
            mov edi, edx
            jmp L00440daf
    L00440d94:
            test edx, edx
            jne L00440db7
    L00440d98:
            sub eax, dword ptr [esi + 0x13e8]
            cmp eax, 0x2ee
            jge L00440db7
            mov edi, dword ptr [esi + 0x13f0]
            mov dword ptr [esp + 0x28], ecx
    L00440daf:
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x14], esi
    L00440db7:
            test edi, edi
            je L00440e7e
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L00440e7e
            mov edi, dword ptr [esp + 0x10]
            mov ebp, eax
            mov edx, ebp
            mov ecx, edi
            call RecordOpponentTwattageOccurrence
            lea ebx, [edi + 0x4e4]
            lea esi, [ebp + 0x4e0]
            sub edi, ebp
            mov dword ptr [esp + 0x2c], 0
            mov ebp, 0xc
    L00440df5:
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [esi]
            cmp ecx, eax
            mov dword ptr [esp + 0x4c], ecx
            jge L00440e3b
            fild dword ptr [esp + 0x4c]
            sub eax, ecx
            mov dword ptr [esp + 0x4c], eax
            fild dword ptr [esp + 0x4c]
            fmul qword ptr [gMatchDouble_00589bf8]
            fsubp st(1), st(0)
            call _ftol
            cmp eax, 0x63
            mov dword ptr [esi], eax
            jl L00440e2a
            mov dword ptr [esi], 0x63
    L00440e2a:
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [esp + 0x2c]
            sub edx, ecx
            add eax, edx
            mov dword ptr [esp + 0x2c], eax
    L00440e3b:
            mov ecx, dword ptr [ebx]
            mov eax, dword ptr [edi + esi]
            cmp ecx, eax
            mov dword ptr [esp + 0x4c], ecx
            jge L00440e71
            fild dword ptr [esp + 0x4c]
            sub eax, ecx
            mov dword ptr [esp + 0x4c], eax
            fild dword ptr [esp + 0x4c]
            fmul qword ptr [gMatchDouble_00589c00]
            fsubp st(1), st(0)
            call _ftol
            test eax, eax
            mov dword ptr [edi + esi], eax
            jge L00440e71
            mov dword ptr [edi + esi], 0
    L00440e71:
            add esi, 0x2c
            add ebx, 0x2c
            dec ebp
            jne L00440df5
    L00440e7e:
            mov esi, dword ptr [esp + 0x34]
            xor eax, eax
            test esi, esi
            setne al
            inc eax
            mov dword ptr [esp + 0x38], 0
            test eax, eax
            mov dword ptr [esp + 0x4c], eax
            jle L0044121f
    L00440e9e:
            mov eax, dword ptr [esp + 0x34]
            test eax, eax
            je L00440ed0
            mov eax, dword ptr [esp + 0x38]
            test eax, eax
            je L00440ec0
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], ecx
            jmp L00440ed0
    L00440ec0:
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x14], eax
    L00440ed0:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L0044120a
            mov ecx, eax
            cmp dword ptr [ecx + 0xc], 8
            je L00440ef1
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0044120a
    L00440ef1:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0044120a
            mov edi, eax
            mov ecx, edi
            call SetKnackeredFlag
            mov eax, dword ptr [edi + 0x1d4]
            test eax, eax
            je L00440ffe
            mov eax, dword ptr [edi + 0x1d8]
            test eax, eax
            jne L00440ffe
            mov dword ptr [edi + 0x1d8], 1
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00440f95
            xor edx, edx
            mov cl, 0x19
            call NetBuildGuaranteedMessage
            mov ecx, edi
            mov esi, eax
            call NetPlayerFromCar
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 0x24]
            mov ecx, ebx
            mov dword ptr [esi + 0x1c], edx
            call NetPlayerFromCar
            test eax, eax
            je L00440f7d
            mov ecx, ebx
            call NetPlayerFromCar
            mov eax, dword ptr [eax + 0x24]
            mov edx, esi
            mov dword ptr [esi + 0x20], eax
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            call NetGuaranteedSendMessageToEverybody
            jmp L00441002
    L00440f7d:
            mov dword ptr [esi + 0x20], 0xfffffffe
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            mov edx, esi
            call NetGuaranteedSendMessageToEverybody
            jmp L00441002
    L00440f95:
            mov ecx, 0x20
            call PratcamEvent
            mov ecx, 0x14
            call DoFancyHeadup
            fld dword ptr [edi + 0x18d0]
            fdivr qword ptr [gMatchDouble_00589c08]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call sqr
            mov ecx, dword ptr [gProgram_state+0x20]
            fimul dword ptr [ecx*4 + gCredits_wasting_car]
            fsub qword ptr [gMatchDouble_00589c10]
            fmul qword ptr [gMatchDouble_00589c18]
            call _ftol
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            shl ecx, 2
            call EarnCredits
            mov edx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [edx*4 + gTime_wasting_car]
            call AwardTime
    L00440ffe:
            mov ebx, dword ptr [esp + 0x10]
    L00441002:
            mov eax, dword ptr [esp + 0x28]
            mov ebp, dword ptr [esp + 0x1c]
            test eax, eax
            mov dword ptr [edi + 0x13e4], ebp
            mov dword ptr [edi + 0x13ec], ebx
            jne L00441026
            mov dword ptr [edi + 0x13e8], ebp
            mov dword ptr [edi + 0x13f0], ebx
    L00441026:
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x74]
            fabs
            fcomp dword ptr [gFloat_00589ba0]
            fnstsw ax
            test ah, 0x41
            je L0044105f
            fld dword ptr [ecx + 0x78]
            fabs
            fcomp dword ptr [gMatchFloat_00589c20]
            fnstsw ax
            test ah, 0x41
            je L0044105f
            fld dword ptr [ecx + 0x7c]
            fabs
            fcomp dword ptr [gFloat_00589ba0]
            fnstsw ax
            test ah, 0x41
            jne L0044106c
    L0044105f:
            mov eax, dword ptr [esp + 0x20]
            lea ebx, [eax + eax]
            mov dword ptr [esp + 0x20], ebx
            jmp L00441070
    L0044106c:
            mov ebx, dword ptr [esp + 0x20]
    L00441070:
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [eax + 0x12e8]
            test ecx, ecx
            jne L004410a7
            mov eax, dword ptr [eax + 8]
            lea edx, [esp + 0x54]
            lea ecx, [eax + 0x8c]
            add eax, 0x14
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x64]
            fsub dword ptr [gMatchFloat_00589c24]
            add esp, 0xc
            fstp dword ptr [esp + 0x58]
    L004410a7:
            mov esi, dword ptr [esp + 0x18]
            test esi, esi
            je L004410e2
            mov eax, dword ptr [esi + 0x12e8]
            test eax, eax
            jne L004410e2
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x60]
            lea ecx, [eax + 0x8c]
            add eax, 0x14
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x70]
            fsub dword ptr [gMatchFloat_00589c24]
            add esp, 0xc
            fstp dword ptr [esp + 0x64]
    L004410e2:
            fld dword ptr [edi + 0x18d0]
            fdivr qword ptr [gMatchDouble_00589c08]
            fimul dword ptr [esp + 0x2c]
            call _ftol
            mov ecx, dword ptr [edi + 0x1cc]
            mov dword ptr [esp + 0x2c], eax
            test ecx, ecx
            jne L0044120a
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L0044120a
            cmp ebx, 8
            mov dword ptr [esp + 0x40], ebx
            jle L00441127
            mov dword ptr [esp + 0x40], 8
    L00441127:
            fild dword ptr [esp + 0x2c]
            mov eax, dword ptr [gProgram_state+0x20]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax*4 + gCredits_per_unit_car_damage]
            fmul dword ptr [esp + 0x30]
            fimul dword ptr [esp + 0x40]
            fsub dword ptr [gFloat_00589bc4]
            fmul dword ptr [gMatchFloat_00589c28]
            call _ftol
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 2
            jne L0044116d
            mov ecx, dword ptr [edi + 0x1d4]
            test ecx, ecx
            je L0044120a
    L0044116d:
            mov ecx, dword ptr [edi + 0x1d4]
            test ecx, ecx
            jne L004411f4
            cmp eax, 0x7d0
            jl L00441183
            mov eax, 0x7d0
    L00441183:
            mov ecx, eax
            call EarnCredits
            mov ecx, dword ptr [gProgram_state+0x20]
            mov dword ptr [gLast_credit_award_time], ebp
            fld dword ptr [ecx*4 + gSeconds_per_unit_car_damage]
            fmul dword ptr [esp + 0x30]
            fsub qword ptr [gMatchDouble_00589c30]
            fmul qword ptr [gMatchDouble_00589c38]
            call _ftol
            lea eax, [eax + eax*4]
            cmp eax, 0x5a
            jl L004411bf
            mov eax, 0x5a
    L004411bf:
            mov ecx, eax
            call AwardTime
            test esi, esi
            je L004411f4
            mov eax, dword ptr [esp + 0x3c]
            test eax, eax
            je L004411d9
            mov ecx, 0x13
            jmp L004411ef
    L004411d9:
            cmp ebx, 2
            jle L004411e5
            mov ecx, 3
            jmp L004411ef
    L004411e5:
            cmp ebx, 1
            jle L004411f4
            mov ecx, 2
    L004411ef:
            call DoFancyHeadup
    L004411f4:
            lea eax, [edi + 0x4e4]
            mov ecx, 0xc
    L004411ff:
            mov edx, dword ptr [eax - 4]
            mov dword ptr [eax], edx
            add eax, 0x2c
            dec ecx
            jne L004411ff
    L0044120a:
            mov eax, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esp + 0x4c]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x38], eax
            jl L00440e9e
    L0044121f:
            mov eax, dword ptr [esp + 0x24]
            xor ecx, ecx
            mov dword ptr [eax + 0x133c], ecx
            mov eax, dword ptr [esp + 0x18]
            cmp eax, ecx
            je L00441239
            mov dword ptr [eax + 0x133c], ecx
    L00441239:
            mov eax, dword ptr [esp + 0x50]
            test eax, eax
            jne L00441251
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0044125e
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0044125e
    L00441251:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x5c
            ret
    L0044125e:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x5c
            ret
    L00441268:
            test eax, eax
            je L00441274
            cmp dword ptr [edx + 0xc], 8
            jne L00441274
            xor edi, edi
    L00441274:
            test edi, edi
            je L004412a2
            fld dword ptr [edx + 0x13a8]
            fld dword ptr [esi + 0x13a8]
            fld dword ptr [edx + 0x13ac]
            fld dword ptr [esi + 0x13ac]
            fld dword ptr [edx + 0x13b0]
            mov edi, esi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], edi
            jmp L004412d2
    L004412a2:
            test eax, eax
            je L00440d16
            fld dword ptr [edx + 0x13a8]
            fld dword ptr [esi + 0x13a8]
            fld dword ptr [edx + 0x13ac]
            fld dword ptr [esi + 0x13ac]
            fld dword ptr [edx + 0x13b0]
            mov edi, edx
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x10], edi
    L004412d2:
            fxch st(3)
            fmulp st(4), st(0)
            mov ebx, dword ptr [esp + 0x2c]
            mov eax, 4
            fmulp st(1), st(0)
            cmp ebx, eax
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x13b0]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x38]
            jne L00441341
            cmp dword ptr [esp + 0x30], eax
            jne L00441341
            fld dword ptr [esi + 0x13a4]
            fcomp dword ptr [gFloat_00589b60]
            fnstsw ax
            test ah, 0x41
            jne L00441341
            fld dword ptr [edx + 0x13a4]
            fcomp dword ptr [gFloat_00589b60]
            fnstsw ax
            test ah, 0x41
            jne L00441341
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchFloat_00589bf4]
            fnstsw ax
            test ah, 1
            je L00441341
            mov dword ptr [esp + 0x3c], ecx
            mov dword ptr [esp + 0x20], 2
            jmp L00440d1a
    L00441341:
            mov dword ptr [esp + 0x20], ecx
            jmp L00440d1a
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
