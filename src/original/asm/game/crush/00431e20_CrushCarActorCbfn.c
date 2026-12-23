/* Original assembly of CrushCarActorCbfn. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00431e20
intptr_t C2_NAKED C2_HOOK_FASTCALL CrushCarActorCbfn(br_actor* pActor, br_matrix34* pMat, void* pContext) {
    __asm {
            sub esp, 0x78
            mov al, byte ptr [ecx + 0x12]
            push ebx
            push ebp
            mov ebp, edx
            push esi
            cmp al, 1
            push edi
            mov dword ptr [esp + 0x28], ebp
            mov dword ptr [esp + 0x18], ecx
            jne L004321b9
            mov ecx, dword ptr [ecx + 0x60]
            test ecx, ecx
            mov dword ptr [esp + 0x1c], ecx
            je L004321b9
            mov esi, dword ptr [ecx + 8]
            test esi, esi
            mov dword ptr [esp + 0x30], esi
            je L004321b9
            mov edi, dword ptr [esp + 0x8c]
            mov eax, dword ptr [edi + 4]
            cmp dword ptr [eax], 4
            jle L00431e6f
            mov dword ptr [eax], 4
    L00431e6f:
            mov eax, dword ptr [edi + 4]
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
            mov dword ptr [esp + 0x48], 0
            mov ecx, dword ptr [eax]
            xor ebx, ebx
            test ecx, ecx
            jle L00431edb
            xor ebp, ebp
    L00431e94:
            mov ecx, dword ptr [esp + 0x28]
            lea esi, [esp + ebp + 0x58]
            push ecx
            lea edx, [ebp + eax + 4]
            mov ecx, esi
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x40]
            fadd dword ptr [esi]
            mov eax, dword ptr [edi + 4]
            inc ebx
            add ebp, 0xc
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esi + 4]
            fadd dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esi + 8]
            fadd dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x48]
            cmp ebx, dword ptr [eax]
            jl L00431e94
            mov esi, dword ptr [esp + 0x30]
            mov ebp, dword ptr [esp + 0x28]
    L00431edb:
            mov edx, dword ptr [edi + 4]
            push ebp
            add edx, 0x34
            lea ecx, [esp + 0x44]
            call DrMatrix34ApplyLPInverse
            mov edx, dword ptr [edi + 4]
            lea eax, [esp + 0x4c]
            add edx, 0x44
            push ebp
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esi + 0x28]
            mov ecx, dword ptr [gMax_crush_dist_sq]
            mov eax, dword ptr [edi + 4]
            add esp, 0xc
            lea edx, [esp + 0x58]
            fmul dword ptr [edi + 8]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [eax]
            mov ecx, dword ptr [ecx]
            fstp dword ptr [esp + 0x30]
            call TooFarToCrush
            test eax, eax
            jne L004321b9
            fld dword ptr [esp + 0x4c]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            jne L00431f45
            xor ebx, ebx
            jmp L00431f62
    L00431f45:
            fld dword ptr [esp + 0x50]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov ebx, 1
            fnstsw ax
            test ah, 0x41
            je L00431f62
            mov ebx, 2
    L00431f62:
            fld dword ptr [esp + ebx*4 + 0x4c]
            fcomp dword ptr [gCrushZero]
            mov dword ptr [esp + 0x14], 1
            fnstsw ax
            test ah, 0x41
            je L00431f83
            mov dword ptr [esp + 0x14], 0
    L00431f83:
            mov edx, dword ptr [edi]
            mov ebp, dword ptr [esp + 0x14]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x18d4]
            lea ebp, [ebp + ebx*2]
            mov dword ptr [esp + 0x10], ecx
            mov ebp, dword ptr [eax + ebp*4 + 0x2c]
            lea edx, [eax + 0x44]
            test ebp, ebp
            mov dword ptr [esp + 0x3c], edx
            jle L00431fdd
    L00431fa8:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            lea eax, [ecx + ebx*8]
            je L00431fc4
            fld dword ptr [edx + eax*4 + 0x10]
            fcomp dword ptr [esp + ebx*4 + 0x40]
            fnstsw ax
            test ah, 0x41
            je L00431fd9
            jmp L00431fd2
    L00431fc4:
            fld dword ptr [edx + eax*4]
            fcomp dword ptr [esp + ebx*4 + 0x40]
            fnstsw ax
            test ah, 1
            jne L00431fd9
    L00431fd2:
            inc ecx
            cmp ecx, ebp
            jl L00431fa8
            jmp L00431fdd
    L00431fd9:
            mov dword ptr [esp + 0x10], ecx
    L00431fdd:
            lea ecx, [esp + 0x34]
            lea eax, [esp + 0x20]
            push ecx
            push eax
            mov eax, dword ptr [esp + 0x18]
            lea ecx, [esp + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            push eax
            push ebx
            push edx
            lea edx, [esp + 0x64]
            push ecx
            mov ecx, dword ptr [edi + 4]
            lea eax, [esp + 0x74]
            push edx
            mov edx, dword ptr [ecx]
            push eax
            mov eax, dword ptr [esp + 0x40]
            mov ecx, dword ptr [eax]
            call FUN_00432b80
            mov ecx, dword ptr [edi + 4]
            mov ebp, dword ptr [edi]
            mov edx, dword ptr [esi + 0x3c]
            xor eax, eax
            mov ax, word ptr [esi + 0x38]
            add ecx, 0x34
            test eax, eax
            mov dword ptr [esp + 0x38], ecx
            jle L004320da
            lea esi, [edx + 0x5c]
            mov dword ptr [esp + 0x2c], eax
            jmp L0043203c
    L00432038:
            mov ecx, dword ptr [esp + 0x38]
    L0043203c:
            fld dword ptr [esi - 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [esi]
            fld dword ptr [esi - 8]
            fxch st(2)
            fsubp st(3), st(0)
            fsub dword ptr [ecx + 8]
            fxch st(1)
            fsub dword ptr [ecx]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [gFLOAT_00589acc]
            fnstsw ax
            test ah, 1
            je L0043208f
            fstp st(0)
            fld dword ptr [gFLOAT_00589acc]
    L0043208f:
            fld dword ptr [esp + 0x28]
            fmul dword ptr [gDistortion_factor]
            fxch st(1)
            fsqrt
            mov edx, dword ptr [esp + 0x18]
            push 0
            push ecx
            lea ecx, [esi - 0x5c]
            lea eax, [ebp + 0x4c]
            fxch st(1)
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [esp]
            push ecx
            push 0
            push edx
            mov edx, dword ptr [ebp + 8]
            push 0
            push eax
            mov ecx, ebp
            call FUN_004ee250
            add esi, 0x7c
            mov eax, dword ptr [esp + 0x2c]
            dec eax
            mov dword ptr [esp + 0x2c], eax
            jne L00432038
            mov esi, dword ptr [esp + 0x30]
    L004320da:
            mov eax, dword ptr [esi + 0x34]
            test eax, eax
            je L0043210a
            fld dword ptr [edi + 8]
            fmul dword ptr [esp + 0x24]
            fadd dword ptr [eax]
            fstp dword ptr [eax]
            mov eax, dword ptr [esi + 0x34]
            fld dword ptr [eax]
            fcomp dword ptr [eax + 4]
            fnstsw ax
            test ah, 0x41
            jne L0043210a
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [esp + 0x18]
            push 0
            push 0
            call SetBitForDetachment
    L0043210a:
            mov eax, dword ptr [esi + 0x30]
            test eax, eax
            je L0043214a
            mov cl, byte ptr [eax + 0x20]
            test cl, cl
            jne L0043214a
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0043214a
            mov eax, dword ptr [edi + 4]
            mov edx, dword ptr [esp + 0x34]
            mov ecx, dword ptr [eax + 0x50]
            mov eax, dword ptr [esp + 0x20]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x20]
            lea ecx, [esp + 0x54]
            push eax
            push ecx
            mov ecx, dword ptr [edi]
            call FUN_004321d0
    L0043214a:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L0043215f
            mov byte ptr [esi + 0x2c], 1
    L0043215f:
            mov edx, dword ptr [edi]
            mov esi, 1
            cmp dword ptr [edx + 0xe14], esi
            jle L004321b9
            mov eax, dword ptr [esp + 0x1c]
            lea ebp, [eax + 4]
    L00432175:
            lea ecx, [esp + 0x34]
            lea edx, [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x14]
            lea eax, [esp + 0x28]
            push edx
            mov edx, dword ptr [esp + 0x44]
            push eax
            mov eax, dword ptr [esp + 0x34]
            push ecx
            push ebx
            push edx
            push eax
            mov eax, dword ptr [edi + 4]
            lea ecx, [esp + 0x68]
            lea edx, [esp + 0x74]
            push ecx
            mov ecx, dword ptr [ebp]
            push edx
            mov edx, dword ptr [eax]
            call FUN_00432b80
            mov ecx, dword ptr [edi]
            inc esi
            add ebp, 4
            cmp esi, dword ptr [ecx + 0xe14]
            jl L00432175
    L004321b9:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x78
            ret 4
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
