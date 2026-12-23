/* Original assembly of FUN_00434320. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00434320
int C2_NAKED C2_HOOK_CDECL FUN_00434320(br_actor* pActor, int pArg2) {
    __asm {
            mov edx, dword ptr [esp + 4]
            sub esp, 0x44
            mov ecx, dword ptr [edx + 0x60]
            push ebx
            push ebp
            push esi
            test ecx, ecx
            push edi
            je L004348fc
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            je L004348fc
            mov edi, dword ptr [eax + 0x30]
            test edi, edi
            je L004348fc
            mov al, byte ptr [edi + 0x20]
            test al, al
            jne L004348fc
            cmp byte ptr [edi], 0
            je L004348fc
            mov al, byte ptr [edi + 0x15]
            test al, al
            je L004348fc
            mov eax, dword ptr [ecx]
            test eax, eax
            mov dword ptr [esp + 0x18], eax
            je L004348fc
            mov ecx, dword ptr [eax + 0x28]
            test ecx, ecx
            je L004348fc
            mov ecx, dword ptr [ecx + 4]
            test ecx, ecx
            mov dword ptr [esp + 0x20], ecx
            je L004348fc
            mov ebx, dword ptr [eax + 8]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            lea eax, [eax + eax*4]
            lea esi, [ebx + eax*8]
            xor eax, eax
            mov ax, word ptr [edi + 0xe]
            lea ecx, [eax + eax*4]
            xor eax, eax
            fld dword ptr [ebx + ecx*8]
            fsub dword ptr [esi]
            fstp dword ptr [esp + 0x30]
            mov ax, word ptr [edi + 0xe]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 4]
            fsub dword ptr [esi + 4]
            xor eax, eax
            fstp dword ptr [esp + 0x34]
            mov ax, word ptr [edi + 0xe]
            lea ecx, [eax + eax*4]
            fld dword ptr [ebx + ecx*8 + 8]
            fsub dword ptr [esi + 8]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0043442d
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fstp st(0)
            jmp L00434449
    L0043442d:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x30], 0x3f800000
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0
    L00434449:
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [edi + 0x10]
            lea ebp, [eax + eax*4]
            xor eax, eax
            fld dword ptr [ebx + ebp*8]
            fsub dword ptr [esi]
            fstp dword ptr [esp + 0x24]
            mov cx, word ptr [edi + 0x10]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            lea ecx, [ecx + ecx*4]
            fld dword ptr [ebx + ecx*8 + 4]
            fsub dword ptr [esi + 4]
            fstp dword ptr [esp + 0x28]
            mov ax, word ptr [edi + 0x10]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 8]
            fsub dword ptr [esi + 8]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L004344d8
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            jmp L004344f4
    L004344d8:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L004344f4:
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fld st(1)
            fmul st(0), st(2)
            fxch st(5)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            fxch st(4)
            fsubp st(1), st(0)
            fld st(0)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(5), st(0)
            faddp st(4), st(0)
            fxch st(3)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0043458f
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x50]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004345af
    L0043458f:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x48], 0x3f800000
            mov dword ptr [esp + 0x4c], 0
            mov dword ptr [esp + 0x50], 0
    L004345af:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fsubr dword ptr [esp + 0x24]
            fxch st(1)
            fsubr dword ptr [esp + 0x28]
            fxch st(3)
            fsubr dword ptr [esp + 0x2c]
            fxch st(1)
            fstp st(2)
            fld st(1)
            fld st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0043465a
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L0043467a
    L0043465a:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x3c], 0x3f800000
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
    L0043467a:
            mov ecx, dword ptr [edx + 0xc]
            lea eax, [edx + 0x2c]
            push eax
            xor eax, eax
            mov edx, dword ptr [ecx + 0x60]
            mov ax, word ptr [edi + 0x12]
            lea ecx, [esp + 0x28]
            mov edx, dword ptr [edx]
            lea eax, [eax + eax*4]
            mov edx, dword ptr [edx + 8]
            lea edx, [edx + eax*8]
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esi]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fsub dword ptr [esi + 4]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esi + 8]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            je L004346f9
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0
            jmp L00434730
    L004346f9:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            mov dword ptr [esp + 0x1c], eax
    L00434730:
            mov eax, dword ptr [esp + 0x18]
            xor ebp, ebp
            mov dword ptr [esp + 0x10], 0x3ffc
            mov dword ptr [esp + 0x14], 0xc004
            cmp word ptr [eax + 0x10], bp
            jbe L00434821
    L00434750:
            mov edx, dword ptr [esp + 0x20]
            mov eax, ebp
            and eax, 0xffff
            lea ecx, [eax + eax*4]
            test byte ptr [edx + ecx*2 + 6], 2
            je L00434812
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8]
            fsub dword ptr [esi]
            lea eax, [ebx + eax*8]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 4]
            fsub dword ptr [esi + 4]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 8]
            fsub dword ptr [esi + 8]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L00434810
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            mov edx, dword ptr [esp + 0x14]
            mov ecx, eax
            sub ecx, edx
            cmp cx, 0x7ff8
            jae L004347fd
            mov dword ptr [esp + 0x14], eax
    L004347fd:
            mov edx, dword ptr [esp + 0x10]
            sub edx, eax
            cmp dx, 0x7ff8
            jae L00434812
            mov dword ptr [esp + 0x10], eax
            jmp L00434812
    L00434810:
            fstp st(0)
    L00434812:
            mov eax, dword ptr [esp + 0x18]
            inc ebp
            cmp bp, word ptr [eax + 0x10]
            jb L00434750
    L00434821:
            mov bx, word ptr [edi + 4]
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x10]
            add ecx, ebx
            mov eax, ecx
            sub ecx, edx
            sub eax, ebp
            mov ebp, ebx
            lea edx, [ecx + 0x3ffc]
            sub ebp, eax
            mov ecx, edx
            mov word ptr [edi + 2], ax
            sub ecx, eax
            mov word ptr [edi + 6], dx
            cmp bp, cx
            mov word ptr [edi + 8], cx
            jbe L00434893
            mov ecx, ebx
            sub ecx, edx
            cmp cx, 0x7ff8
            jae L0043487a
            sub edx, ebx
            mov ebx, dword ptr [esp + 0x58]
            mov ecx, ebx
            call PipeSingleFlap
            mov dx, word ptr [edi + 6]
            mov word ptr [edi + 4], dx
            jmp L00434897
    L0043487a:
            mov edx, eax
            sub edx, ebx
            mov ebx, dword ptr [esp + 0x58]
            mov ecx, ebx
            call PipeSingleFlap
            mov ax, word ptr [edi + 2]
            mov word ptr [edi + 4], ax
            jmp L00434897
    L00434893:
            mov ebx, dword ptr [esp + 0x58]
    L00434897:
            fld dword ptr [esi + 8]
            fchs
            push ecx
            fstp dword ptr [esp]
            fld dword ptr [esi + 4]
            fchs
            push ecx
            fstp dword ptr [esp]
            fld dword ptr [esi]
            fchs
            push ecx
            lea esi, [ebx + 0x2c]
            fstp dword ptr [esp]
            push esi
            call BrMatrix34Translate
            mov dx, word ptr [edi + 4]
            add esp, 0x10
            lea ecx, [esp + 0x30]
            push ecx
            push edx
            push esi
            call BrMatrix34PostRotate
            mov ecx, dword ptr [ebx + 0xc]
            xor eax, eax
            mov ax, word ptr [edi + 0xc]
            add esp, 0xc
            mov edx, dword ptr [ecx + 0x60]
            lea eax, [eax + eax*4]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax*8 + 8]
            push ecx
            lea eax, [edx + eax*8]
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax]
            push edx
            push eax
            push esi
            call BrMatrix34PostTranslate
            add esp, 0x10
    L004348fc:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x44
            ret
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
