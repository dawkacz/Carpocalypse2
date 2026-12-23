/* Original assembly of FUN_004c0430. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c0430
int C2_NAKED C2_HOOK_FASTCALL FUN_004c0430(float* pFactors, void* pContact_list, int pCapacity, int pCount) {
    __asm {
            sub esp, 0x40
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [esp + 0x48]
            push ebp
            mov ebp, dword ptr [esp + 0x50]
            push esi
            cmp ebp, ecx
            push edi
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 0x10], 0
            jge L004c045e
            sub ecx, ebp
            lea edi, [ebx + ebp*4]
            xor eax, eax
            rep stosd
    L004c045e:
            test ebp, ebp
            jle L004c0700
            mov esi, ebx
            mov ebx, ebp
            sub esi, edx
    L004c046c:
            mov eax, dword ptr [edx]
            mov edi, dword ptr [eax + 0x5c]
            mov ecx, dword ptr [eax + 4]
            cmp edi, 0xb
            jne L004c04ee
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x7c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x34]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + edx]
            mov eax, dword ptr [edx]
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004c04c5
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x40]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ecx + 0x78]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x3c]
            faddp st(1), st(0)
            fadd dword ptr [esi + edx]
            fstp dword ptr [esi + edx]
    L004c04c5:
            fld dword ptr [esi + edx]
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            je L004c04e1
            mov dword ptr [esi + edx], 0x3a83126f
            jmp L004c06ee
    L004c04e1:
            mov dword ptr [esp + 0x10], 1
            jmp L004c06ee
    L004c04ee:
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x18]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x7c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x1c]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x74]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x78]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x1a8]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x1ac]
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ecx + 0x1b0]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + edx]
            mov eax, dword ptr [edx]
            mov edi, dword ptr [eax + 8]
            test edi, edi
            je L004c0624
            fld dword ptr [eax + 0x28]
            fld dword ptr [edi + 0x78]
            fld dword ptr [eax + 0x24]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [edi + 0x7c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x20]
            fld dword ptr [edi + 0x7c]
            fld dword ptr [eax + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [edi + 0x74]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x24]
            fld dword ptr [edi + 0x74]
            fld dword ptr [eax + 0x20]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [edi + 0x78]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [edi + 0x1a8]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edi + 0x1ac]
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi + 0x1b0]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esi + edx]
            fstp dword ptr [esi + edx]
    L004c0624:
            fld dword ptr [esi + edx]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            jne L004c063c
            mov dword ptr [esp + 0x10], 1
    L004c063c:
            fld dword ptr [esi + edx]
            fcomp qword ptr [gDOUBLE_0058a830]
            fnstsw ax
            test ah, 0x41
            jne L004c069c
            mov eax, dword ptr [edx]
            fld dword ptr [eax]
            fsub dword ptr [gFLOAT_0058a800]
            fsubr qword ptr [gDOUBLE_0058a830]
            fcom dword ptr [gFLOAT_0058a800]
            fnstsw ax
            test ah, 0x41
            jne L004c0671
            fstp st(0)
            fld dword ptr [gFLOAT_0058a800]
    L004c0671:
            fcom qword ptr [gDOUBLE_0058a830]
            fnstsw ax
            test ah, 1
            je L004c0686
            fstp st(0)
            fld dword ptr [gFLOAT_0058a804]
    L004c0686:
            fld dword ptr [esi + edx]
            fsub qword ptr [gDOUBLE_0058a830]
            fxch st(1)
            fmulp st(1), st(0)
            fsub qword ptr [gDOUBLE_0058a838]
            fstp dword ptr [esi + edx]
    L004c069c:
            fld dword ptr [esi + edx]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 1
            je L004c06b3
            mov dword ptr [esi + edx], 0
    L004c06b3:
            fld dword ptr [esi + edx]
            fmul qword ptr [gDOUBLE_0058a7d8]
            test edi, edi
            fsubr qword ptr [gDOUBLE_0058a798]
            fst dword ptr [esp + 0x54]
            fstp dword ptr [esi + edx]
            je L004c06d7
            mov al, byte ptr [edi + 0x1df]
            test al, al
            je L004c06ee
    L004c06d7:
            mov al, byte ptr [ecx + 0x1df]
            test al, al
            je L004c06ee
            fld dword ptr [esp + 0x54]
            fsub qword ptr [gDOUBLE_0058a840]
            fstp dword ptr [esi + edx]
    L004c06ee:
            add edx, 4
            dec ebx
            jne L004c046c
            mov ebx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
    L004c0700:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L004c0aa6
            test ebp, ebp
            mov dword ptr [esp + 0x1c], 0
            jle L004c0a79
            mov edi, ebx
            mov esi, edx
            sub edi, edx
            mov dword ptr [esp + 0x54], ebp
            mov ebx, 5
    L004c072b:
            mov eax, dword ptr [esi]
            cmp dword ptr [eax + 0x5c], 0xb
            jne L004c076a
            fld dword ptr [eax]
            fsubr qword ptr [gDOUBLE_0058a7a0]
            fmul qword ptr [gDOUBLE_0058a7e0]
            fcom qword ptr [gDOUBLE_0058a7a0]
            fstp dword ptr [esi + edi]
            fnstsw ax
            test ah, 1
            je L004c075d
            mov dword ptr [esi + edi], 0x3a83126f
            jmp L004c0a5f
    L004c075d:
            mov dword ptr [esp + 0x10], 1
            jmp L004c0a5f
    L004c076a:
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004c08f8
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [eax + 0x14]
            fadd dword ptr [ecx + 0x14]
            fstp dword ptr [esp + 0x38]
            mov edx, dword ptr [eax + 4]
            fld dword ptr [eax + 0x18]
            fadd dword ptr [edx + 0x18]
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [ecx + 0x1c]
            lea ecx, [esp + 0x20]
            fstp dword ptr [esp + 0x40]
            mov edx, dword ptr [eax + 4]
            lea eax, [esp + 0x38]
            add edx, 0x8c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esi]
            add esp, 0xc
            lea ecx, [esp + 0x2c]
            mov eax, dword ptr [edx + 8]
            lea edx, [esp + 0x20]
            add eax, 0x8c
            push eax
            call DrMatrix34ApplyLPInverse
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 4]
            lea ecx, [esp + 0x38]
            mov eax, dword ptr [edx]
            lea edx, [esp + 0x20]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi]
            add esp, 0xc
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x44]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0x24]
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x44]
            fsub dword ptr [esp + 0x2c]
            mov eax, dword ptr [esi]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x48]
            fsub dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x4c]
            fsub dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x3c]
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a7c8]
            fchs
            fstp dword ptr [esi + edi]
            mov eax, dword ptr [esi]
            cmp dword ptr [eax + 0x5c], ebx
            jne L004c08c3
            mov ecx, dword ptr [eax + 8]
            add eax, 0x38
            add ecx, 0x8c
            lea edx, [esp + 0x20]
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            mov ecx, dword ptr [eax + 8]
            lea eax, [esp + 0x20]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x44]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x3c]
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a7c8]
            fchs
            fcom dword ptr [esi + edi]
            fnstsw ax
            test ah, 0x41
            jne L004c08c1
            fstp dword ptr [esi + edi]
            jmp L004c08c3
    L004c08c1:
            fstp st(0)
    L004c08c3:
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x41
            jne L004c09bc
            fld dword ptr [ecx + 0x10]
            fmul dword ptr [gFLOAT_0058a7c8]
            fcom dword ptr [esi + edi]
            fnstsw ax
            test ah, 0x41
            jne L004c09ba
            fstp dword ptr [esi + edi]
            jmp L004c09bc
    L004c08f8:
            mov ecx, dword ptr [eax + 4]
            lea edx, [esp + 0x38]
            fld dword ptr [eax + 0x14]
            fadd dword ptr [ecx + 0x14]
            lea ebp, [esp + 0x20]
            fstp dword ptr [esp + 0x38]
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [eax + 0x18]
            fadd dword ptr [ecx + 0x18]
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [ecx + 0x1c]
            fstp dword ptr [esp + 0x40]
            mov eax, dword ptr [eax + 4]
            mov ecx, dword ptr [eax]
            add ecx, 0x2c
            push ecx
            push edx
            push ebp
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi]
            add esp, 0xc
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x2c]
            mov eax, dword ptr [eax + 4]
            add eax, 0x8c
            push eax
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x38]
            fxch st(1)
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov eax, dword ptr [esi]
            mov ebp, dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a7c8]
            fsubr qword ptr [gDOUBLE_0058a798]
            fstp dword ptr [esi + edi]
            jmp L004c09bc
    L004c09ba:
            fstp st(0)
    L004c09bc:
            fld dword ptr [esi + edi]
            fcomp qword ptr [gDOUBLE_0058a830]
            fnstsw ax
            test ah, 0x41
            jne L004c0a1e
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_0058a800]
            fsubr qword ptr [gDOUBLE_0058a830]
            fcom dword ptr [gFLOAT_0058a800]
            fnstsw ax
            test ah, 0x41
            jne L004c09f1
            fstp st(0)
            fld dword ptr [gFLOAT_0058a800]
    L004c09f1:
            fcom qword ptr [gDOUBLE_0058a830]
            fnstsw ax
            test ah, 1
            je L004c0a06
            fstp st(0)
            fld dword ptr [gFLOAT_0058a804]
    L004c0a06:
            fld dword ptr [esi + edi]
            fsub qword ptr [gDOUBLE_0058a830]
            fxch st(1)
            fmulp st(1), st(0)
            fsub qword ptr [gDOUBLE_0058a838]
            fstp dword ptr [esi + edi]
            jmp L004c0a35
    L004c0a1e:
            fld dword ptr [esi + edi]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 1
            je L004c0a35
            mov dword ptr [esi + edi], 0
    L004c0a35:
            fld dword ptr [esi + edi]
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 0x41
            jne L004c0a4d
            mov dword ptr [esp + 0x1c], 1
    L004c0a4d:
            fld dword ptr [esi + edi]
            fmul qword ptr [gDOUBLE_0058a7d8]
            fsubr qword ptr [gDOUBLE_0058a798]
            fstp dword ptr [esi + edi]
    L004c0a5f:
            mov eax, dword ptr [esp + 0x54]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x54], eax
            jne L004c072b
            mov ebx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
    L004c0a79:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            jne L004c0aa6
            test ebp, ebp
            jle L004c0aa6
            mov ecx, edx
            mov eax, ebx
            sub ecx, ebx
            mov edx, ebp
            mov esi, 0xb
    L004c0a92:
            mov edi, dword ptr [ecx + eax]
            cmp dword ptr [edi + 0x5c], esi
            je L004c0aa0
            mov dword ptr [eax], 0x3d4ccccd
    L004c0aa0:
            add eax, 4
            dec edx
            jne L004c0a92
    L004c0aa6:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            pop edi
            pop esi
            test ecx, ecx
            pop ebp
            pop ebx
            sete al
            add esp, 0x40
            ret 8
            nop
            nop
            nop
            nop
            nop
    }
}
