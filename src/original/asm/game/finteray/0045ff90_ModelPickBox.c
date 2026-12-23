/* Original assembly of ModelPickBox. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045ff90
int C2_NAKED C2_HOOK_FASTCALL ModelPickBox(br_actor* actor, tBounds* bnds, br_model* model, br_material* model_material, tFace_ref* face_list, int max_face, br_matrix34* pMat) {
    __asm {
            sub esp, 0x22c
            mov eax, dword ptr [esp + 0x230]
            mov dword ptr [esp + 0x68], ecx
            mov dword ptr [esp + 0x60], edx
            mov ecx, dword ptr [eax + 0x4c]
            mov eax, dword ptr [esp + 0x23c]
            test eax, eax
            mov dword ptr [esp + 0x64], ecx
            jg L0045ffc2
            xor eax, eax
            add esp, 0x22c
            ret 0x14
    L0045ffc2:
            cmp word ptr [ecx + 8], 0
            push edi
            push esi
            push ebp
            push ebx
            mov dword ptr [esp + 0x60], 0
            jbe L00460bb9
            xor ebx, ebx
            mov dword ptr [esp + 0x44], ebx
    L0045ffdf:
            mov edx, dword ptr [ecx + 0x18]
            add ecx, 0x18
            mov dword ptr [esp + 0x54], 0
            cmp word ptr [ebx + edx + 0x1c], 0
            lea eax, [ebx + edx]
            mov edx, dword ptr [ebx + edx + 4]
            mov dword ptr [esp + 0x3c], edx
            jbe L00460b86
            mov edx, dword ptr [esp + 0x248]
            mov dword ptr [esp + 0x5c], 0
            add edx, 0x10
            mov dword ptr [esp + 0x4c], edx
    L0046001a:
            mov ebp, dword ptr [esp + 0x3c]
            mov edx, dword ptr [eax + 0x10]
            xor esi, esi
            mov edi, dword ptr [esp + 0x70]
            mov si, word ptr [ebp]
            shl esi, 5
            mov dword ptr [esp + 0x68], esi
            fld dword ptr [edx + esi + 8]
            fld dword ptr [edx + esi + 4]
            fsub dword ptr [edi + 0x20]
            fxch st(1)
            fsub dword ptr [edi + 0x24]
            fld dword ptr [ebp + 0x10]
            fld dword ptr [ebp + 0x14]
            fld dword ptr [edx + esi]
            fsub dword ptr [edi + 0x1c]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ebp + 0xc]
            faddp st(1), st(0)
            fabs
            fcomp dword ptr [edi + 0x28]
            fnstsw ax
            test ah, 0x41
            je L00460b45
            xor eax, eax
            mov ax, word ptr [ebp + 2]
            xor ebp, ebp
            fld dword ptr [edx + esi]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x3c]
            mov bp, word ptr [eax + 4]
            mov eax, dword ptr [edi + 0x2c]
            mov dword ptr [esp + 0x10], eax
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004600c2
            mov eax, dword ptr [esp + 0x14]
            shl eax, 5
            fld dword ptr [eax + edx]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004600c2
            mov eax, ebp
            shl eax, 5
            fld dword ptr [eax + edx]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            jne L00460b45
    L004600c2:
            mov eax, dword ptr [edi + 0x38]
            fld dword ptr [edx + esi]
            mov dword ptr [esp + 0x10], eax
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00460103
            mov eax, dword ptr [esp + 0x14]
            shl eax, 5
            fld dword ptr [eax + edx]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00460103
            mov eax, ebp
            shl eax, 5
            fld dword ptr [eax + edx]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L00460b45
    L00460103:
            mov eax, dword ptr [edi + 0x30]
            fld dword ptr [edx + esi + 4]
            mov dword ptr [esp + 0x10], eax
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L00460147
            mov eax, dword ptr [esp + 0x14]
            shl eax, 5
            fld dword ptr [eax + edx + 4]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L00460147
            mov eax, ebp
            shl eax, 5
            fld dword ptr [eax + edx + 4]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            jne L00460b45
    L00460147:
            mov eax, dword ptr [edi + 0x3c]
            fld dword ptr [edx + esi + 4]
            mov dword ptr [esp + 0x10], eax
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0046018b
            mov eax, dword ptr [esp + 0x14]
            shl eax, 5
            fld dword ptr [eax + edx + 4]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0046018b
            mov eax, ebp
            shl eax, 5
            fld dword ptr [eax + edx + 4]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L00460b45
    L0046018b:
            mov eax, dword ptr [edi + 0x34]
            fld dword ptr [edx + esi + 8]
            mov dword ptr [esp + 0x10], eax
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004601cf
            mov eax, dword ptr [esp + 0x14]
            shl eax, 5
            fld dword ptr [eax + edx + 8]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004601cf
            mov eax, ebp
            shl eax, 5
            fld dword ptr [eax + edx + 8]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            jne L00460b45
    L004601cf:
            mov eax, dword ptr [edi + 0x40]
            fld dword ptr [edx + esi + 8]
            mov dword ptr [esp + 0x10], eax
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00460213
            mov eax, dword ptr [esp + 0x14]
            shl eax, 5
            fld dword ptr [eax + edx + 8]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00460213
            mov eax, ebp
            shl eax, 5
            fld dword ptr [eax + edx + 8]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L00460b45
    L00460213:
            mov eax, dword ptr [edi]
            fld dword ptr [edx + esi]
            fsub dword ptr [eax + 0x24]
            shl ebp, 5
            push eax
            mov dword ptr [esp + 0x70], ebp
            fstp dword ptr [esp + 0x9c]
            mov edx, dword ptr [ecx]
            mov edx, dword ptr [ebx + edx + 0x10]
            fld dword ptr [edx + esi + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0xa0]
            mov edx, dword ptr [ecx]
            mov edx, dword ptr [ebx + edx + 0x10]
            fld dword ptr [edx + esi + 8]
            fsub dword ptr [eax + 0x2c]
            mov edx, dword ptr [esp + 0x18]
            shl edx, 5
            mov dword ptr [esp + 0x68], edx
            fstp dword ptr [esp + 0xa4]
            mov esi, dword ptr [ecx]
            mov esi, dword ptr [ebx + esi + 0x10]
            fld dword ptr [esi + edx]
            fsub dword ptr [eax + 0x24]
            fstp dword ptr [esp + 0xa8]
            mov esi, dword ptr [ecx]
            mov esi, dword ptr [ebx + esi + 0x10]
            fld dword ptr [esi + edx + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0xac]
            mov esi, dword ptr [ecx]
            mov esi, dword ptr [ebx + esi + 0x10]
            fld dword ptr [esi + edx + 8]
            fsub dword ptr [eax + 0x2c]
            fstp dword ptr [esp + 0xb0]
            mov edx, dword ptr [ecx]
            mov edx, dword ptr [ebx + edx + 0x10]
            fld dword ptr [edx + ebp]
            fsub dword ptr [eax + 0x24]
            fstp dword ptr [esp + 0xb4]
            mov edx, dword ptr [ecx]
            mov edx, dword ptr [ebx + edx + 0x10]
            fld dword ptr [edx + ebp + 4]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0xb8]
            mov ecx, dword ptr [ecx]
            mov edx, dword ptr [ebx + ecx + 0x10]
            lea ecx, [esp + 0x90]
            fld dword ptr [edx + ebp + 8]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0x9c]
            push eax
            push ecx
            fstp dword ptr [esp + 0xc4]
            call BrMatrix34TApplyV
            mov edx, dword ptr [edi]
            add esp, 0xc
            lea eax, [esp + 0xa4]
            lea ecx, [esp + 0x98]
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov edx, dword ptr [edi]
            add esp, 0xc
            lea eax, [esp + 0xb0]
            lea ecx, [esp + 0xa4]
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            add esp, 0xc
            xor esi, esi
            add edi, 0x10
            mov dword ptr [esp + 0x18], 3
            mov dword ptr [esp + 0x50], esi
            mov dword ptr [esp + 0x58], edi
            jmp L0046033c
    L00460338:
            mov ebx, dword ptr [esp + 0x44]
    L0046033c:
            mov edx, dword ptr [esp + 0x58]
            xor ecx, ecx
            mov dword ptr [esp + 0x14], ecx
            mov eax, dword ptr [edx - 0xc]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            lea edx, [eax - 1]
            jle L00460542
            lea ecx, [esp + 0x124]
            xor eax, eax
            mov dword ptr [esp + 0x2c], ecx
            lea ecx, [esp + 0x120]
            mov dword ptr [esp + 0x30], ecx
            lea ecx, [esp + 0x11c]
            lea edx, [edx + edx*2]
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x20], ecx
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x38], eax
            shl edx, 2
            lea ebp, [esp + esi + 0x8c]
            lea eax, [esp + esi + 0x11c]
            mov edi, edx
            mov dword ptr [esp + 0x34], ebp
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x18], ecx
    L004603b1:
            fld dword ptr [ebp]
            fcomp dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 0x41
            jne L004603c6
            mov ecx, 1
            jmp L004603c8
    L004603c6:
            xor ecx, ecx
    L004603c8:
            lea eax, [esi + edi]
            fld dword ptr [esp + eax + 0x8c]
            fcomp dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 0x41
            jne L004603e4
            mov eax, 1
            jmp L004603e6
    L004603e4:
            xor eax, eax
    L004603e6:
            cmp ecx, eax
            je L004604a7
            mov eax, dword ptr [esp + 0x1c]
            xor ecx, ecx
            lea edx, [esp + edx + 0x8c]
            lea ebx, [esp + eax + 0x8c]
    L00460402:
            cmp ecx, dword ptr [esp + 0x50]
            je L0046044a
            fld dword ptr [esp + 0x48]
            fld dword ptr [ebx]
            fsub dword ptr [edx]
            fxch st(1)
            lea eax, [esi + edi]
            lea ebp, [esi + edi]
            mov dword ptr [esp + 0x7c], eax
            mov eax, ebp
            mov ebp, dword ptr [esp + 0x34]
            fsub dword ptr [esp + eax + 0x8c]
            fld dword ptr [ebp]
            fsub dword ptr [esp + eax + 0x8c]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            mov eax, dword ptr [esp + 0x24]
            add eax, ecx
            fadd dword ptr [edx]
            fstp dword ptr [esp + eax*4 + 0x11c]
    L0046044a:
            inc ecx
            add ebx, 4
            add edx, 4
            cmp ecx, 3
            jl L00460402
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x20]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [esp + 0x24]
            add ecx, 3
            inc edx
            mov dword ptr [esp + 0x24], ecx
            mov ecx, 0xc
            mov ebx, dword ptr [esp + 0x44]
            add eax, ecx
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esp + 0x2c]
            add edi, ecx
            add edx, ecx
            add eax, ecx
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x2c], eax
            jmp L004604ab
    L004604a7:
            mov ecx, dword ptr [esp + 0x14]
    L004604ab:
            fld dword ptr [ebp]
            fcomp dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 1
            jne L00460512
            mov edx, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x20]
            inc ecx
            lea eax, [esp + edx + 0x8c]
            mov dword ptr [esp + 0x14], ecx
            mov edx, dword ptr [eax]
            mov dword ptr [edi], edx
            mov edx, dword ptr [esp + 0x30]
            mov edi, dword ptr [eax + 4]
            mov dword ptr [edx], edi
            mov edi, dword ptr [eax + 8]
            mov eax, dword ptr [esp + 0x2c]
            add edx, 0xc
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [eax], edi
            mov edi, dword ptr [esp + 0x24]
            add edi, 3
            mov dword ptr [esp + 0x24], edi
            mov edi, dword ptr [esp + 0x28]
            add edi, 0xc
            mov dword ptr [esp + 0x28], edi
            mov edi, dword ptr [esp + 0x20]
            add edi, 0xc
            add eax, 0xc
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x2c], eax
    L00460512:
            mov eax, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x1c]
            mov edi, eax
            add eax, 0xc
            mov dword ptr [esp + 0x38], eax
            mov eax, edx
            add eax, 0xc
            add ebp, 0xc
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x18]
            dec eax
            mov dword ptr [esp + 0x34], ebp
            mov dword ptr [esp + 0x18], eax
            jne L004603b1
    L00460542:
            test ecx, ecx
            mov dword ptr [esp + 0x18], ecx
            jle L0046057e
            xor eax, eax
            mov edx, ecx
    L0046054e:
            mov edi, dword ptr [esp + eax + 0x11c]
            mov dword ptr [esp + eax + 0x8c], edi
            mov edi, dword ptr [esp + eax + 0x120]
            mov dword ptr [esp + eax + 0x90], edi
            mov edi, dword ptr [esp + eax + 0x124]
            mov dword ptr [esp + eax + 0x94], edi
            add eax, 0xc
            dec edx
            jne L0046054e
    L0046057e:
            cmp ecx, 3
            jl L004607e3
            mov eax, dword ptr [esp + 0x58]
            xor edi, edi
            test ecx, ecx
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x40], edx
            lea edx, [ecx - 1]
            jle L0046077e
            lea eax, [esp + 0x1b4]
            lea edx, [edx + edx*2]
            mov dword ptr [esp + 0x18], eax
            lea eax, [esp + 0x1b0]
            mov dword ptr [esp + 0x28], eax
            lea eax, [esp + 0x1ac]
            mov dword ptr [esp + 0x30], eax
            lea eax, [esp + esi + 0x1ac]
            xor ecx, ecx
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esp + 0x14]
            lea ebx, [esp + esi + 0x8c]
            shl edx, 2
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [esp + 0x34], ecx
            mov edi, edx
            mov dword ptr [esp + 0x38], ebx
            mov dword ptr [esp + 0x14], eax
    L004605f7:
            fld dword ptr [ebx]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L0046060b
            mov ebp, 1
            jmp L0046060d
    L0046060b:
            xor ebp, ebp
    L0046060d:
            lea eax, [esi + edi]
            fld dword ptr [esp + eax + 0x8c]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L00460629
            mov eax, 1
            jmp L0046062b
    L00460629:
            xor eax, eax
    L0046062b:
            cmp ebp, eax
            je L004606e6
            mov eax, dword ptr [esp + 0x24]
            xor ecx, ecx
            lea edx, [esp + edx + 0x8c]
            lea ebp, [esp + eax + 0x8c]
    L00460647:
            cmp ecx, dword ptr [esp + 0x50]
            je L0046068f
            fld dword ptr [esp + 0x40]
            fld dword ptr [ebp]
            fsub dword ptr [edx]
            fxch st(1)
            lea eax, [esi + edi]
            lea ebx, [esi + edi]
            mov dword ptr [esp + 0x7c], eax
            mov eax, ebx
            mov ebx, dword ptr [esp + 0x38]
            fsub dword ptr [esp + eax + 0x8c]
            fld dword ptr [ebx]
            fsub dword ptr [esp + eax + 0x8c]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            mov eax, dword ptr [esp + 0x1c]
            add eax, ecx
            fadd dword ptr [edx]
            fstp dword ptr [esp + eax*4 + 0x1ac]
    L0046068f:
            inc ecx
            add ebp, 4
            add edx, 4
            cmp ecx, 3
            jl L00460647
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x30]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [esp + 0x1c]
            add ecx, 3
            inc edx
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, 0xc
            add eax, ecx
            mov dword ptr [esp + 0x20], edx
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esp + 0x18]
            add edi, ecx
            add edx, ecx
            add eax, ecx
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x18], eax
    L004606e6:
            fld dword ptr [ebx]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 0x41
            je L0046074e
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + ecx + 0x8c]
            mov edi, dword ptr [esp + ecx + 0x90]
            mov ebp, dword ptr [esp + ecx + 0x94]
            mov dword ptr [eax], edx
            mov edx, dword ptr [esp + 0x28]
            add eax, 0xc
            mov dword ptr [edx], edi
            mov edi, dword ptr [esp + 0x18]
            add edx, 0xc
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [edi], ebp
            mov ebp, dword ptr [esp + 0x20]
            inc ebp
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x20], ebp
            mov ebp, dword ptr [esp + 0x1c]
            add ebp, 3
            mov dword ptr [esp + 0x1c], ebp
            mov ebp, dword ptr [esp + 0x2c]
            add ebp, 0xc
            add edi, 0xc
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x18], edi
    L0046074e:
            mov eax, dword ptr [esp + 0x34]
            mov edx, ecx
            mov edi, eax
            add eax, 0xc
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [esp + 0x14]
            add ebx, 0xc
            add ecx, 0xc
            dec eax
            mov dword ptr [esp + 0x38], ebx
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x14], eax
            jne L004605f7
            mov edi, dword ptr [esp + 0x20]
    L0046077e:
            test edi, edi
            mov dword ptr [esp + 0x18], edi
            jle L004607ba
            xor eax, eax
            mov ecx, edi
    L0046078a:
            mov edx, dword ptr [esp + eax + 0x1ac]
            mov dword ptr [esp + eax + 0x8c], edx
            mov edx, dword ptr [esp + eax + 0x1b0]
            mov dword ptr [esp + eax + 0x90], edx
            mov edx, dword ptr [esp + eax + 0x1b4]
            mov dword ptr [esp + eax + 0x94], edx
            add eax, 0xc
            dec ecx
            jne L0046078a
    L004607ba:
            cmp edi, 3
            jl L004607df
            mov edi, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x58]
            add esi, 4
            inc edi
            add ecx, 4
            cmp esi, 0xc
            mov dword ptr [esp + 0x50], edi
            mov dword ptr [esp + 0x58], ecx
            jl L00460338
    L004607df:
            mov ebx, dword ptr [esp + 0x44]
    L004607e3:
            cmp dword ptr [esp + 0x18], 3
            jl L00460b45
            mov eax, dword ptr [esp + 0x250]
            test eax, eax
            je L004608aa
            mov edi, dword ptr [esp + 0x240]
            mov esi, dword ptr [esp + 0x4c]
            mov ebp, dword ptr [esp + 0x250]
            mov ecx, dword ptr [edi + 0x4c]
            lea eax, [esi - 0xc]
            push ebp
            mov dword ptr [esp + 0x38], eax
            mov edx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [edx + ebx + 0x10]
            mov edx, dword ptr [esp + 0x6c]
            add ecx, edx
            push ecx
            push eax
            call BrMatrix34ApplyP
            mov edx, dword ptr [edi + 0x4c]
            add esp, 0xc
            mov eax, dword ptr [edx + 0x18]
            push ebp
            mov ecx, dword ptr [eax + ebx + 0x10]
            mov eax, dword ptr [esp + 0x68]
            add ecx, eax
            push ecx
            push esi
            call BrMatrix34ApplyP
            mov edx, dword ptr [edi + 0x4c]
            add esp, 0xc
            mov eax, dword ptr [edx + 0x18]
            push ebp
            lea edx, [esi + 0xc]
            mov ecx, dword ptr [eax + ebx + 0x10]
            mov eax, dword ptr [esp + 0x70]
            add ecx, eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x48]
            add esp, 0xc
            mov ecx, dword ptr [eax + 0xc]
            push ebp
            mov dword ptr [esp + 0x84], ecx
            mov edx, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x88], edx
            mov eax, dword ptr [eax + 0x14]
            mov dword ptr [esp + 0x8c], eax
            lea ecx, [esp + 0x84]
            lea eax, [esi + 0x24]
            push ecx
            push eax
            mov dword ptr [esp + 0x44], eax
            call BrMatrix34ApplyV
            add esp, 0xc
            jmp L00460988
    L004608aa:
            mov ecx, dword ptr [esp + 0x240]
            mov eax, dword ptr [esp + 0x4c]
            mov ebp, dword ptr [esp + 0x250]
            mov edx, dword ptr [ecx + 0x4c]
            lea esi, [eax - 0xc]
            mov dword ptr [esp + 0x34], esi
            mov edx, dword ptr [edx + 0x18]
            mov edi, dword ptr [edx + ebx + 0x10]
            mov edx, dword ptr [esp + 0x68]
            mov edi, dword ptr [edi + edx]
            mov dword ptr [esi], edi
            mov esi, dword ptr [ecx + 0x4c]
            mov edi, dword ptr [esp + 0x240]
            mov esi, dword ptr [esi + 0x18]
            mov esi, dword ptr [esi + ebx + 0x10]
            mov esi, dword ptr [esi + edx + 4]
            mov dword ptr [eax - 8], esi
            mov esi, dword ptr [ecx + 0x4c]
            mov esi, dword ptr [esi + 0x18]
            mov esi, dword ptr [esi + ebx + 0x10]
            mov edx, dword ptr [esi + edx + 8]
            mov dword ptr [eax - 4], edx
            mov edx, dword ptr [ecx + 0x4c]
            mov edx, dword ptr [edx + 0x18]
            mov esi, dword ptr [edx + ebx + 0x10]
            mov edx, dword ptr [esp + 0x64]
            mov esi, dword ptr [esi + edx]
            mov dword ptr [eax], esi
            mov esi, dword ptr [ecx + 0x4c]
            mov esi, dword ptr [esi + 0x18]
            mov esi, dword ptr [esi + ebx + 0x10]
            mov esi, dword ptr [esi + edx + 4]
            mov dword ptr [eax + 4], esi
            mov esi, dword ptr [ecx + 0x4c]
            mov esi, dword ptr [esi + 0x18]
            mov esi, dword ptr [esi + ebx + 0x10]
            mov edx, dword ptr [esi + edx + 8]
            mov dword ptr [eax + 8], edx
            mov edx, dword ptr [ecx + 0x4c]
            mov edx, dword ptr [edx + 0x18]
            mov esi, dword ptr [edx + ebx + 0x10]
            mov edx, dword ptr [esp + 0x6c]
            mov esi, dword ptr [esi + edx]
            mov dword ptr [eax + 0xc], esi
            mov esi, dword ptr [ecx + 0x4c]
            mov esi, dword ptr [esi + 0x18]
            mov esi, dword ptr [esi + ebx + 0x10]
            mov esi, dword ptr [esi + edx + 4]
            mov dword ptr [eax + 0x10], esi
            mov ecx, dword ptr [ecx + 0x4c]
            mov ecx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [ecx + ebx + 0x10]
            mov edx, dword ptr [ecx + edx + 8]
            mov ecx, dword ptr [esp + 0x3c]
            mov dword ptr [eax + 0x14], edx
            lea edx, [eax + 0x24]
            mov esi, dword ptr [ecx + 0xc]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [edx], esi
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [eax + 0x28], edx
            mov ecx, dword ptr [ecx + 0x14]
            mov dword ptr [eax + 0x2c], ecx
            mov esi, eax
    L00460988:
            mov edx, dword ptr [edi + 0x4c]
            mov eax, dword ptr [edx + 0x18]
            mov ecx, dword ptr [eax + ebx + 8]
            mov eax, dword ptr [ecx]
            test eax, eax
            jne L0046099f
            mov eax, dword ptr [esp + 0x244]
    L0046099f:
            mov edx, dword ptr [esp + 0x248]
            test ebp, ebp
            mov dword ptr [edx], eax
            jne L004609b5
            mov eax, dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x18]
            jmp L004609d7
    L004609b5:
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi - 4]
            fld dword ptr [esi + 0x28]
            mov ecx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x38]
            fld dword ptr [esi - 8]
            fld dword ptr [ecx]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax]
            faddp st(1), st(0)
    L004609d7:
            mov ecx, dword ptr [esp + 0x78]
            fstp dword ptr [esi + 0x34]
            mov dword ptr [esi + 0x38], ecx
            mov al, byte ptr [edi + 0x20]
            test al, 0x80
            je L00460a6e
            mov word ptr [esi + 0x3c], 0xffff
            mov eax, dword ptr [edi + 0x4c]
            mov ecx, dword ptr [eax + 0x18]
            mov eax, dword ptr [ecx + ebx + 0xc]
            mov ecx, dword ptr [esp + 0x54]
            mov ax, word ptr [eax + ecx*2]
            mov word ptr [esi + 0x3e], ax
            mov ecx, dword ptr [edi + 0xc]
            and eax, 0xffff
            lea ebp, [eax + eax*4]
            xor eax, eax
            mov al, byte ptr [ecx + ebp*8 + 0x10]
            xor ecx, ecx
            mov dword ptr [esi + 0x30], eax
            mov ebp, dword ptr [edi + 0xc]
            xor eax, eax
            mov ax, word ptr [esi + 0x3e]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov cx, word ptr [eax + ebp]
            mov ebp, dword ptr [edi + 8]
            lea ecx, [ecx + ecx*4]
            lea ecx, [ebp + ecx*8 + 0xc]
            mov dword ptr [esi + 0x18], ecx
            mov ebp, dword ptr [edi + 0xc]
            xor ecx, ecx
            mov cx, word ptr [eax + ebp + 2]
            mov ebp, dword ptr [edi + 8]
            lea ecx, [ecx + ecx*4]
            lea ecx, [ebp + ecx*8 + 0xc]
            mov dword ptr [esi + 0x1c], ecx
            mov ebp, dword ptr [edi + 0xc]
            xor ecx, ecx
            mov cx, word ptr [eax + ebp + 4]
            lea eax, [ecx + ecx*4]
            mov ecx, dword ptr [edi + 8]
            lea eax, [ecx + eax*8 + 0xc]
            jmp L00460b08
    L00460a6e:
            mov cx, word ptr [esp + 0x60]
            mov ax, word ptr [esp + 0x54]
            mov word ptr [esi + 0x3c], cx
            mov ecx, dword ptr [esp + 0x74]
            mov word ptr [esi + 0x3e], ax
            mov dword ptr [esi + 0x30], 0
            mov eax, dword ptr [ecx + 0x18]
            mov ebp, dword ptr [ebx + eax + 4]
            mov eax, dword ptr [esp + 0x5c]
            cmp word ptr [ebp + eax + 6], 0
            jne L00460aa2
            or dword ptr [esi + 0x30], 1
    L00460aa2:
            mov ebp, dword ptr [ecx + 0x18]
            mov ebp, dword ptr [ebx + ebp + 4]
            cmp word ptr [ebp + eax + 8], 0
            jne L00460ab5
            or dword ptr [esi + 0x30], 2
    L00460ab5:
            mov ecx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [ebx + ecx + 4]
            cmp word ptr [ecx + eax + 0xa], 0
            jne L00460acc
            mov eax, dword ptr [esi + 0x30]
            or al, 4
            mov dword ptr [esi + 0x30], eax
    L00460acc:
            mov eax, dword ptr [edi + 0x4c]
            mov ecx, dword ptr [eax + 0x18]
            mov eax, dword ptr [ecx + ebx + 0x10]
            mov ecx, dword ptr [esp + 0x68]
            lea eax, [eax + ecx + 0xc]
            mov dword ptr [esi + 0x18], eax
            mov ecx, dword ptr [edi + 0x4c]
            mov eax, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [eax + ebx + 0x10]
            mov eax, dword ptr [esp + 0x64]
            lea ecx, [ecx + eax + 0xc]
            mov dword ptr [esi + 0x1c], ecx
            mov eax, dword ptr [edi + 0x4c]
            mov ecx, dword ptr [eax + 0x18]
            mov eax, dword ptr [ecx + ebx + 0x10]
            mov ecx, dword ptr [esp + 0x6c]
            lea eax, [eax + ecx + 0xc]
    L00460b08:
            mov dword ptr [esi + 0x20], eax
            mov eax, dword ptr [edx]
            test eax, eax
            je L00460b23
            mov eax, dword ptr [eax + 4]
            test eax, eax
            je L00460b23
            cmp byte ptr [eax], 0x21
            jne L00460b23
            mov dword ptr [gPling_face], edx
    L00460b23:
            mov eax, dword ptr [esp + 0x24c]
            add edx, 0x50
            add esi, 0x50
            dec eax
            mov dword ptr [esp + 0x248], edx
            mov dword ptr [esp + 0x4c], esi
            mov dword ptr [esp + 0x24c], eax
            je L00460b86
    L00460b45:
            mov ecx, dword ptr [esp + 0x5c]
            mov eax, 0x1c
            add ecx, eax
            mov ebp, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x5c], ecx
            mov ecx, dword ptr [esp + 0x240]
            mov edx, dword ptr [esp + 0x54]
            add ebp, eax
            mov ecx, dword ptr [ecx + 0x4c]
            xor esi, esi
            add ecx, 0x18
            inc edx
            mov dword ptr [esp + 0x54], edx
            mov dword ptr [esp + 0x3c], ebp
            mov eax, dword ptr [ecx]
            add eax, ebx
            mov si, word ptr [eax + 0x1c]
            cmp edx, esi
            jl L0046001a
    L00460b86:
            mov eax, dword ptr [esp + 0x24c]
            test eax, eax
            je L00460bb9
            mov ecx, dword ptr [esp + 0x240]
            mov eax, dword ptr [esp + 0x60]
            xor edx, edx
            inc eax
            mov ecx, dword ptr [ecx + 0x4c]
            add ebx, 0x24
            mov dword ptr [esp + 0x60], eax
            mov dword ptr [esp + 0x44], ebx
            mov dx, word ptr [ecx + 8]
            cmp eax, edx
            jl L0045ffdf
    L00460bb9:
            mov eax, dword ptr [esp + 0x24c]
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x22c
            ret 0x14
            nop
            nop
            nop
    }
}
