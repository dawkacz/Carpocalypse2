/* Original assembly of GenerateDarkenedShadeTable. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00514eb0
C2_NAKED br_pixelmap* C2_HOOK_FASTCALL GenerateDarkenedShadeTable(int pHeight, br_pixelmap* pPalette, int pRed_mix, int pGreen_mix, int pBlue_mix, float pQuarter, float pHalf, float pThree_quarter, br_scalar pDarken) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x1ac
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [esp + 0x50], edx
            mov eax, ecx
            push esi
            cdq
            and edx, 0xf
            push edi
            add eax, edx
            mov edi, 0x660cbc
            sar eax, 4
            add al, 0x41
            mov byte ptr [esp + 0x38], 0x73
            mov byte ptr [esp + 0x14], al
            mov byte ptr [esp + 0x3a], al
            mov eax, ecx
            mov ecx, dword ptr [ebp + 0xc]
            cdq
            xor eax, edx
            mov byte ptr [esp + 0x39], 0x74
            sub eax, edx
            mov byte ptr [esp + 0x40], 0
            and eax, 0xf
            mov dword ptr [esp + 0x24], ebx
            xor eax, edx
            sub eax, edx
            add al, 0x41
            mov byte ptr [esp + 0x17], al
            mov byte ptr [esp + 0x3b], al
            mov eax, ecx
            cdq
            and edx, 0xf
            add eax, edx
            sar eax, 4
            add al, 0x41
            mov byte ptr [esp + 0x16], al
            mov byte ptr [esp + 0x3c], al
            mov eax, ecx
            mov ecx, dword ptr [ebp + 0x10]
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 0xf
            xor eax, edx
            sub eax, edx
            add al, 0x41
            mov byte ptr [esp + 0x13], al
            mov byte ptr [esp + 0x3d], al
            mov eax, ecx
            cdq
            and edx, 0xf
            add eax, edx
            sar eax, 4
            add al, 0x41
            mov byte ptr [esp + 0x15], al
            mov byte ptr [esp + 0x3e], al
            mov eax, ecx
            or ecx, 0xffffffff
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 0xf
            xor eax, edx
            sub eax, edx
            lea edx, [esp + 0x38]
            add al, 0x41
            mov byte ptr [esp + 0x12], al
            mov byte ptr [esp + 0x3f], al
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0xb8]
            and ecx, 3
            rep movsb
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x59126c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L0051502d
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0xb8]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0xb8]
            and ecx, 3
            rep movsb
            mov edi, 0x59126c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L0051502d:
            lea edi, [esp + 0xb8]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0xb8]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x38]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L005150c6
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0xb8]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0xb8]
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x38]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L005150c6:
            lea eax, [esp + 0xb8]
            push eax
            call BrPixelmapLoad
            mov esi, eax
            add esp, 4
            test esi, esi
            jne L005155ad
            push eax
            push eax
            push ebx
            push 0x100
            push 3
            call BrPixelmapAllocate
            mov esi, eax
            add esp, 0x14
            test esi, esi
            mov dword ptr [esp + 0x5c], esi
            jne L00515106
            push 0x6d
            call FatalError
            add esp, 4
    L00515106:
            mov ecx, dword ptr [esp + 0x58]
            mov edi, dword ptr [esi + 8]
            mov dword ptr [esp + 0x30], 0x100
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x20], edx
    L0051511c:
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x80], 0
            mov esi, dword ptr [eax]
            mov ecx, esi
            shr ecx, 0x10
            and ecx, 0xff
            mov dword ptr [esp + 0x7c], ecx
            fild qword ptr [esp + 0x7c]
            fmul dword ptr [ebp + 0x20]
            call _ftol
            mov edx, esi
            mov dword ptr [esp + 0x88], 0
            shr edx, 8
            and edx, 0xff
            mov dword ptr [esp + 0x64], eax
            mov dword ptr [esp + 0x84], edx
            fild qword ptr [esp + 0x84]
            fmul dword ptr [ebp + 0x20]
            call _ftol
            and esi, 0xff
            mov dword ptr [esp + 0x68], eax
            mov dword ptr [esp + 0x8c], esi
            xor esi, esi
            mov dword ptr [esp + 0x90], esi
            fild qword ptr [esp + 0x8c]
            fmul dword ptr [ebp + 0x20]
            call _ftol
            mov dword ptr [esp + 0x34], edi
            inc edi
            cmp ebx, 1
            mov dword ptr [esp + 0x6c], eax
            mov dword ptr [esp + 0x60], edi
            jne L005151bb
            fld qword ptr [gMatchDouble_0058b288]
            jmp L005151c6
    L005151bb:
            lea eax, [ebx - 1]
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
    L005151c6:
            cmp ebx, esi
            mov dword ptr [esp + 0x28], esi
            jle L005155c1
            fild dword ptr [ebp + 8]
            fild dword ptr [esp + 0x64]
            fild dword ptr [ebp + 0xc]
            fild dword ptr [esp + 0x68]
            fild dword ptr [ebp + 0x10]
            fild dword ptr [esp + 0x6c]
            fxch st(2)
            fstp qword ptr [esp + 0xb0]
            fstp qword ptr [esp + 0xa0]
            fstp qword ptr [esp + 0xa8]
            jmp L00515204
    L00515200:
            mov ebx, dword ptr [esp + 0x24]
    L00515204:
            cmp ebx, 1
            jne L0051520f
            mov dword ptr [esp + 0x18], ebx
            jmp L00515217
    L0051520f:
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x18], ecx
    L00515217:
            fild dword ptr [esp + 0x18]
            fdiv st(0), st(4)
            fcom qword ptr [gMatchDouble_0058b290]
            fnstsw ax
            test ah, 1
            je L00515263
            fcom qword ptr [gMatchDouble_0058b298]
            fnstsw ax
            test ah, 1
            je L00515242
            fmul dword ptr [ebp + 0x14]
            fmul qword ptr [gMatchDouble_0058b2a0]
            jmp L005152b0
    L00515242:
            fld dword ptr [ebp + 0x18]
            fsub dword ptr [ebp + 0x14]
            fxch st(1)
            fsub qword ptr [gMatchDouble_0058b298]
            fld dword ptr [ebp + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b2a8]
            fsubp st(1), st(0)
            jmp L005152b0
    L00515263:
            fcom qword ptr [gMatchDouble_0058b2b0]
            fnstsw ax
            test ah, 1
            je L00515291
            fld dword ptr [ebp + 0x1c]
            fsub dword ptr [ebp + 0x18]
            fxch st(1)
            fsub qword ptr [gMatchDouble_0058b290]
            fld dword ptr [ebp + 0x18]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b2a8]
            fsubp st(1), st(0)
            jmp L005152b0
    L00515291:
            fld dword ptr [gMatchFloat_0058b2b8]
            fld qword ptr [gMatchDouble_0058b288]
            fsubrp st(2), st(0)
            fsub dword ptr [ebp + 0x1c]
            fmulp st(1), st(0)
            fmul qword ptr [gMatchDouble_0058b2a0]
            fsubr qword ptr [gMatchDouble_0058b288]
    L005152b0:
            fld qword ptr [gMatchDouble_0058b288]
            fsub st(0), st(1)
            fld st(1)
            fld st(4)
            fxch st(1)
            fmul st(0), st(6)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            call _ftol
            fld st(1)
            fld qword ptr [esp + 0xb0]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(2)
            mov ebx, eax
            faddp st(1), st(0)
            call _ftol
            fld qword ptr [esp + 0xa8]
            fxch st(2)
            fmul qword ptr [esp + 0xa0]
            fxch st(2)
            fmul st(0), st(1)
            mov dword ptr [esp + 0x98], eax
            faddp st(2), st(0)
            fxch st(1)
            call _ftol
            mov edx, dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x9c], eax
            fstp st(0)
            fld qword ptr [gMatchData_0058b2c0]
            mov edi, dword ptr [edx + 8]
            mov dword ptr [esp + 0x1c], 0x7f
            fstp qword ptr [esp + 0x70]
            mov dword ptr [esp + 0x18], 0
    L00515333:
            mov eax, dword ptr [edi]
            xor ecx, ecx
            mov cl, ah
            mov dword ptr [esp + 0x2c], eax
            xor edx, edx
            mov esi, ecx
            mov dl, byte ptr [esp + 0x2e]
            mov ecx, ebx
            sub ecx, edx
            mov edx, dword ptr [esp + 0x98]
            sub edx, esi
            mov esi, dword ptr [esp + 0x9c]
            and eax, 0xff
            sub esi, eax
            mov eax, ecx
            imul eax, ecx
            mov ecx, edx
            imul ecx, edx
            mov edx, esi
            add eax, ecx
            imul edx, esi
            add eax, edx
            mov dword ptr [esp + 0x2c], eax
            fild dword ptr [esp + 0x2c]
            fcom qword ptr [esp + 0x70]
            fnstsw ax
            test ah, 1
            je L00515394
            mov eax, dword ptr [esp + 0x18]
            fstp qword ptr [esp + 0x70]
            mov dword ptr [esp + 0x1c], eax
            jmp L00515396
    L00515394:
            fstp st(0)
    L00515396:
            mov eax, dword ptr [esp + 0x18]
            add edi, 4
            inc eax
            cmp eax, 0x100
            mov dword ptr [esp + 0x18], eax
            jl L00515333
            mov eax, dword ptr [esp + 0x34]
            mov cl, byte ptr [esp + 0x1c]
            mov byte ptr [eax], cl
            mov ecx, dword ptr [esp + 0x24]
            add eax, 0x100
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x28], eax
            jl L00515200
            mov edi, dword ptr [esp + 0x60]
            mov ebx, ecx
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L005153df:
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x30]
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x30], eax
            jne L0051511c
            mov al, byte ptr [esp + 0x17]
            mov cl, byte ptr [esp + 0x16]
            mov byte ptr [esp + 0x3b], al
            mov al, byte ptr [esp + 0x15]
            mov byte ptr [esp + 0x3c], cl
            mov cl, byte ptr [esp + 0x12]
            mov dl, byte ptr [esp + 0x14]
            mov byte ptr [esp + 0x3e], al
            mov byte ptr [esp + 0x3f], cl
            mov edi, 0x660cbc
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov byte ptr [esp + 0x3a], dl
            mov dl, byte ptr [esp + 0x13]
            not ecx
            mov byte ptr [esp + 0x3d], dl
            sub edi, ecx
            lea edx, [esp + 0x38]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            mov byte ptr [esp + 0x38], 0x73
            mov byte ptr [esp + 0x39], 0x74
            mov byte ptr [esp + 0x40], 0
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0xb8]
            and ecx, 3
            rep movsb
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov edx, dword ptr [gDir_separator]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x59126c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L005154ff
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea ebx, [esp + 0xb8]
            mov esi, edi
            mov edi, ebx
            mov ebx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea ebx, [esp + 0xb8]
            and ecx, 3
            rep movsb
            mov edi, 0x59126c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, ebx
            mov ebx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L005154ff:
            lea edi, [esp + 0xb8]
            or ecx, 0xffffffff
            xor eax, eax
            lea ebx, [esp + 0xb8]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x38]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00515594
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea ebx, [esp + 0xb8]
            mov esi, edi
            mov edx, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0xb8]
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x38]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00515594:
            mov eax, dword ptr [esp + 0x5c]
            lea ecx, [esp + 0xb8]
            push eax
            push ecx
            call BrPixelmapSave
            mov esi, dword ptr [esp + 0x64]
            add esp, 8
    L005155ad:
            push esi
            call BrTableAdd
            add esp, 4
            mov eax, esi
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x1c
    L005155c1:
            fstp st(0)
            jmp L005153df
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
