/* Original assembly of FlapBit. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004384c0
intptr_t C2_NAKED C2_HOOK_FASTCALL FlapBit(br_actor* pActor, br_matrix34* pMat, void* pContext) {
    __asm {
            sub esp, 0x28
            mov dword ptr [esp], ecx
            mov ecx, dword ptr [ecx + 0x60]
            push ebx
            push ebp
            push esi
            push edi
            test ecx, ecx
            je L004387be
            mov ebp, dword ptr [ecx + 8]
            test ebp, ebp
            je L004387be
            mov esi, dword ptr [ebp + 0x30]
            test esi, esi
            je L004387be
            mov al, byte ptr [esi + 0x20]
            test al, al
            jne L004387be
            cmp byte ptr [esi], 0
            je L004387be
            mov eax, dword ptr [ecx]
            mov ebx, dword ptr [eax + 8]
            xor eax, eax
            mov ax, word ptr [esi + 0xa]
            lea eax, [eax + eax*4]
            lea edi, [ebx + eax*8]
            xor eax, eax
            mov ax, word ptr [esi + 0xe]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8]
            _emit 0xd8
        _emit 0x27
            xor eax, eax
            fstp dword ptr [esp + 0x14]
            mov ebx, dword ptr [ecx]
            mov ax, word ptr [esi + 0xe]
            mov ebx, dword ptr [ebx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 4]
            fsub dword ptr [edi + 4]
            xor eax, eax
            fstp dword ptr [esp + 0x18]
            mov ebx, dword ptr [ecx]
            mov ax, word ptr [esi + 0xe]
            mov ebx, dword ptr [ebx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 8]
            fsub dword ptr [edi + 8]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L004385a6
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            jmp L004385c2
    L004385a6:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x14], 0x3f800000
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
    L004385c2:
            mov ebx, dword ptr [ecx]
            xor eax, eax
            mov ax, word ptr [esi + 0x10]
            mov ebx, dword ptr [ebx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8]
            _emit 0xd8
        _emit 0x27
            xor eax, eax
            fstp dword ptr [esp + 0x20]
            mov ebx, dword ptr [ecx]
            mov ax, word ptr [esi + 0x10]
            mov ebx, dword ptr [ebx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 4]
            fsub dword ptr [edi + 4]
            xor eax, eax
            fstp dword ptr [esp + 0x24]
            mov ecx, dword ptr [ecx]
            mov ax, word ptr [esi + 0x10]
            mov ecx, dword ptr [ecx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [ecx + eax*8 + 8]
            fsub dword ptr [edi + 8]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0043865c
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            jmp L00438678
    L0043865c:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L00438678:
            lea eax, [esp + 0x20]
            push edx
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x3c]
            fxch st(3)
            mov eax, dword ptr [esp + 0x48]
            add esp, 0xc
            fmul dword ptr [eax + 4]
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            fxch st(4)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0xc]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fsubp st(3), st(0)
            faddp st(1), st(0)
            fld dword ptr [eax + 8]
            fmulp st(2), st(0)
            fld dword ptr [ebp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fmul dword ptr [gFlap_inertia_fudge_biscuit]
            fxch st(1)
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            test ax, ax
            je L004387be
            mov cx, word ptr [esi + 4]
            add eax, ecx
            mov ebp, ecx
            mov cx, word ptr [esi + 2]
            mov edx, eax
            sub edx, ecx
            mov word ptr [esi + 4], ax
            cmp dx, word ptr [esi + 8]
            jbe L0043873f
            mov dx, word ptr [esi + 6]
            sub eax, edx
            cmp ax, 0x3ffc
            jae L0043873b
            mov word ptr [esi + 4], dx
            jmp L0043873f
    L0043873b:
            mov word ptr [esi + 4], cx
    L0043873f:
            fld dword ptr [edi + 8]
            fchs
            push ecx
            mov eax, dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 4]
            fchs
            push ecx
            lea ebx, [eax + 0x2c]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x07
            fchs
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ebx
            call BrMatrix34Translate
            mov dx, word ptr [esi + 4]
            add esp, 0x10
            lea ecx, [esp + 0x14]
            push ecx
            push edx
            push ebx
            call BrMatrix34PostRotate
            mov edi, dword ptr [esp + 0x1c]
            xor eax, eax
            mov ax, word ptr [esi + 0xc]
            add esp, 0xc
            mov ecx, dword ptr [edi + 0xc]
            lea eax, [eax + eax*4]
            mov edx, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax*8 + 8]
            push ecx
            lea eax, [edx + eax*8]
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax]
            push edx
            push eax
            push ebx
            call BrMatrix34PostTranslate
            mov dx, word ptr [esi + 4]
            add esp, 0x10
            cmp bp, dx
            je L004387be
            sub edx, ebp
            mov ecx, edi
            call AddFlapToPipingSession
    L004387be:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x28
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
