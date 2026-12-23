/* Original assembly of DrawLine3DThroughBRender. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6de0
int C2_NAKED C2_HOOK_FASTCALL DrawLine3DThroughBRender(br_vector3* start, br_vector3* end, br_pixelmap* pScreen, br_pixelmap* pDepth_buffer, float scale, br_pixelmap* shade_table) {
    __asm {
            sub esp, 0x2c
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [esp + 0x34]
            push ebp
            mov ebp, edx
            xor eax, eax
            movsx edx, word ptr [ecx + 0x28]
            _emit 0xd9
        _emit 0x03
            mov ax, word ptr [ecx + 0x32]
            push esi
            imul eax, edx
            xor edx, edx
            push edi
            mov dx, word ptr [ecx + 0x30]
            add eax, edx
            mov edx, dword ptr [ecx + 8]
            add eax, edx
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x44]
            mov edx, dword ptr [eax + 8]
            xor eax, eax
            mov dword ptr [esp + 0x24], edx
            mov edx, dword ptr [esp + 0x4c]
            movsx esi, word ptr [edx + 0x28]
            mov ax, word ptr [edx + 0x32]
            mov edi, dword ptr [edx + 8]
            imul eax, esi
            add eax, edi
            xor edi, edi
            mov di, word ptr [ecx + 0x34]
            mov dword ptr [esp + 0x1c], eax
            shr edi, 1
            call _ftol
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            mov esi, eax
            add esi, edi
            mov dword ptr [esp + 0x34], esi
            call _ftol
            add eax, edi
            xor edi, edi
            fld dword ptr [ebx + 4]
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [esp + 0x40]
            mov di, word ptr [eax + 0x36]
            shr edi, 1
            mov dword ptr [esp + 0x38], edi
            call _ftol
            fld dword ptr [ebp + 4]
            sub edi, eax
            mov dword ptr [esp + 0x28], edi
            call _ftol
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [gMatchFloat_0058afd8]
            mov ecx, dword ptr [esp + 0x38]
            sub ecx, eax
            mov dword ptr [esp + 0x14], ecx
            fnstsw ax
            test ah, 1
            jne L004f7439
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [gFLOAT_0058afdc]
            fnstsw ax
            test ah, 0x41
            je L004f7439
            mov edx, dword ptr [esp + 0x10]
            test esi, esi
            jl L004f6ebd
            test edx, edx
            jge L004f6f3b
    L004f6ebd:
            test esi, esi
            jge L004f6f03
            test edx, edx
            jl L004f7439
            test esi, esi
            jge L004f6f03
            mov eax, edx
            sub eax, esi
            mov dword ptr [esp + 0x20], eax
            mov eax, ecx
            sub eax, edi
            imul eax, edx
            fld dword ptr [ebp + 8]
            fsub dword ptr [ebx + 8]
            fimul dword ptr [esp + 0x10]
            fidiv dword ptr [esp + 0x20]
            cdq
            idiv dword ptr [esp + 0x20]
            mov edx, ecx
            fsubr dword ptr [ebp + 8]
            fstp dword ptr [ebx + 8]
            sub edx, eax
            xor esi, esi
            mov edi, edx
            mov dword ptr [esp + 0x28], edi
            jmp L004f6f3b
    L004f6f03:
            mov eax, esi
            mov dword ptr [esp + 0x10], 0
            sub eax, edx
            mov dword ptr [esp + 0x20], eax
            mov eax, edi
            sub eax, ecx
            mov ecx, edi
            imul eax, esi
            fld dword ptr [ebx + 8]
            fsub dword ptr [ebp + 8]
            fimul dword ptr [esp + 0x34]
            fidiv dword ptr [esp + 0x20]
            cdq
            idiv dword ptr [esp + 0x20]
            fsubr dword ptr [ebx + 8]
            fstp dword ptr [ebp + 8]
            sub ecx, eax
            mov dword ptr [esp + 0x14], ecx
    L004f6f3b:
            mov edx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [edx + 0x34]
            mov edx, dword ptr [esp + 0x10]
            cmp esi, eax
            jge L004f6f55
            cmp edx, eax
            jl L004f7001
    L004f6f55:
            cmp esi, eax
            jl L004f6faf
            cmp edx, eax
            jge L004f7439
            cmp esi, eax
            jl L004f6faf
            sub edx, eax
            mov eax, dword ptr [esp + 0x10]
            sub eax, esi
            inc edx
            mov dword ptr [esp + 0x20], eax
            mov eax, ecx
            sub eax, edi
            mov dword ptr [esp + 0x38], edx
            imul eax, edx
            fld dword ptr [ebp + 8]
            fsub dword ptr [ebx + 8]
            fimul dword ptr [esp + 0x38]
            fidiv dword ptr [esp + 0x20]
            cdq
            idiv dword ptr [esp + 0x20]
            mov edx, ecx
            fsubr dword ptr [ebp + 8]
            fstp dword ptr [ebx + 8]
            sub edx, eax
            xor eax, eax
            mov edi, edx
            mov edx, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x28], edi
            mov ax, word ptr [edx + 0x34]
            mov esi, eax
            dec esi
            jmp L004f6ffd
    L004f6faf:
            mov edx, esi
            sub edx, eax
            mov eax, esi
            inc edx
            mov dword ptr [esp + 0x30], edx
            mov edx, dword ptr [esp + 0x10]
            sub eax, edx
            mov dword ptr [esp + 0x20], eax
            mov eax, edi
            sub eax, ecx
            mov ecx, edi
            imul eax, dword ptr [esp + 0x30]
            fld dword ptr [ebx + 8]
            fsub dword ptr [ebp + 8]
            fimul dword ptr [esp + 0x30]
            fidiv dword ptr [esp + 0x20]
            cdq
            idiv dword ptr [esp + 0x20]
            xor edx, edx
            fsubr dword ptr [ebx + 8]
            fstp dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x14], ecx
            mov dx, word ptr [eax + 0x34]
            dec edx
            mov dword ptr [esp + 0x10], edx
    L004f6ffd:
            mov edx, dword ptr [esp + 0x10]
    L004f7001:
            test edi, edi
            jl L004f700d
            test ecx, ecx
            jge L004f7087
            test edi, edi
            jge L004f704b
    L004f700d:
            test ecx, ecx
            jl L004f7439
            test edi, edi
            jge L004f704b
            mov eax, ecx
            sub eax, edi
            mov dword ptr [esp + 0x20], eax
            mov eax, edx
            sub eax, esi
            mov esi, dword ptr [esp + 0x10]
            imul eax, ecx
            fld dword ptr [ebp + 8]
            fsub dword ptr [ebx + 8]
            fimul dword ptr [esp + 0x14]
            fidiv dword ptr [esp + 0x20]
            cdq
            idiv dword ptr [esp + 0x20]
            fsubr dword ptr [ebp + 8]
            fstp dword ptr [ebx + 8]
            sub esi, eax
            xor edi, edi
            jmp L004f7087
    L004f704b:
            mov eax, edi
            mov dword ptr [esp + 0x14], 0
            sub eax, ecx
            mov ecx, esi
            mov dword ptr [esp + 0x20], eax
            mov eax, esi
            sub eax, edx
            imul eax, edi
            fld dword ptr [ebx + 8]
            fsub dword ptr [ebp + 8]
            fimul dword ptr [esp + 0x28]
            fidiv dword ptr [esp + 0x20]
            cdq
            idiv dword ptr [esp + 0x20]
            fsubr dword ptr [ebx + 8]
            fstp dword ptr [ebp + 8]
            sub ecx, eax
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [esp + 0x14]
    L004f7087:
            mov edx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [edx + 0x36]
            cmp edi, eax
            jge L004f70a1
            cmp ecx, eax
            jl L004f7143
            cmp edi, eax
            jl L004f70f5
    L004f70a1:
            cmp ecx, eax
            jge L004f7439
            cmp edi, eax
            jl L004f70f5
            mov edx, ecx
            sub edx, eax
            mov eax, ecx
            sub eax, edi
            mov edi, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x20], eax
            mov eax, edi
            inc edx
            sub eax, esi
            imul eax, edx
            fld dword ptr [ebp + 8]
            fsub dword ptr [ebx + 8]
            mov dword ptr [esp + 0x38], edx
            fimul dword ptr [esp + 0x38]
            cdq
            idiv dword ptr [esp + 0x20]
            fidiv dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x40]
            fsubr dword ptr [ebp + 8]
            fstp dword ptr [ebx + 8]
            sub edi, eax
            xor eax, eax
            mov ax, word ptr [edx + 0x36]
            mov esi, edi
            mov edi, eax
            dec edi
            jmp L004f7143
    L004f70f5:
            mov edx, edi
            sub edx, eax
            mov eax, edi
            sub eax, ecx
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x20], eax
            mov eax, esi
            inc edx
            sub eax, ecx
            imul eax, edx
            fld dword ptr [ebx + 8]
            fsub dword ptr [ebp + 8]
            mov dword ptr [esp + 0x38], edx
            mov ecx, esi
            fimul dword ptr [esp + 0x38]
            cdq
            idiv dword ptr [esp + 0x20]
            fidiv dword ptr [esp + 0x20]
            xor edx, edx
            fsubr dword ptr [ebx + 8]
            fstp dword ptr [ebp + 8]
            sub ecx, eax
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x10], ecx
            mov dx, word ptr [eax + 0x36]
            dec edx
            mov dword ptr [esp + 0x14], edx
            mov ecx, edx
    L004f7143:
            mov eax, dword ptr [esp + 0x10]
            sub ecx, edi
            sub eax, esi
            mov dword ptr [esp + 0x2c], esi
            mov dword ptr [esp + 0x38], eax
            mov dword ptr [esp + 0x30], edi
            cdq
            fld dword ptr [ebx + 8]
            xor eax, edx
            sub eax, edx
            xor edx, edx
            shl eax, 1
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esp + 0x38]
            test eax, eax
            setge dl
            dec edx
            mov eax, ecx
            and edx, 0xfffffffe
            inc edx
            mov dword ptr [esp + 0x34], edx
            cdq
            fld dword ptr [esp + 0x48]
            xor eax, edx
            sub eax, edx
            shl eax, 1
            mov dword ptr [esp + 0x20], eax
            xor eax, eax
            test ecx, ecx
            mov ecx, dword ptr [esp + 0x40]
            setge al
            movsx edx, word ptr [ecx + 0x28]
            fsub dword ptr [gMatchFloat_0058afd8]
            dec eax
            mov ecx, dword ptr [esp + 0x44]
            and al, 0xfe
            inc eax
            mov dword ptr [esp + 0x38], eax
            mov eax, edi
            imul eax, edx
            mov edx, dword ptr [esp + 0x18]
            add eax, esi
            add edx, eax
            movsx eax, word ptr [ecx + 0x28]
            mov dword ptr [esp + 0x18], edx
            mov ecx, dword ptr [esp + 0x4c]
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x24]
            sar eax, 1
            imul eax, edi
            add eax, esi
            lea esi, [edx + eax*2]
            xor eax, eax
            mov ax, word ptr [ecx + 0x36]
            mov dword ptr [esp + 0x48], eax
            fimul dword ptr [esp + 0x48]
            call _ftol
            mov edi, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x20]
            cmp edi, ecx
            mov dword ptr [esp + 0x48], eax
            jle L004f7311
            mov eax, edi
            cdq
            fld dword ptr [ebp + 8]
            sub eax, edx
            sar eax, 1
            sub ecx, eax
            lea eax, [edi + edi*4]
            fsub dword ptr [ebx + 8]
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x24], ecx
            lea eax, [eax + eax*4]
            shl eax, 2
            cdq
            idiv dword ptr [esp + 0x48]
            fadd st(0), st(0)
            fidiv dword ptr [esp + 0x28]
            mov edx, eax
            mov dword ptr [esp + 0x48], edx
            mov edi, edx
    L004f722e:
            fld dword ptr [gFLOAT_0058afdc]
            fsub st(0), st(2)
            xor eax, eax
            mov ax, word ptr [esi]
            fmul dword ptr [gMatchFloat_0058afe4]
            mov dword ptr [esp + 0x30], eax
            fild dword ptr [esp + 0x30]
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004f7277
            call _ftol
            mov ebx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x1c]
            xor ecx, ecx
            mov word ptr [esi], ax
            mov cl, byte ptr [ebx]
            mov al, byte ptr [ecx + edx]
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x48]
            mov byte ptr [ebx], al
            jmp L004f727d
    L004f7277:
            mov ebx, dword ptr [esp + 0x18]
            fstp st(0)
    L004f727d:
            mov eax, dword ptr [esp + 0x2c]
            mov ebp, dword ptr [esp + 0x10]
            cmp eax, ebp
            je L004f7426
            test ecx, ecx
            jl L004f72c1
            mov edx, dword ptr [esp + 0x40]
            mov ebp, dword ptr [esp + 0x38]
            movsx eax, word ptr [edx + 0x28]
            mov edx, ebp
            imul edx, eax
            mov eax, dword ptr [esp + 0x44]
            add ebx, edx
            movsx eax, word ptr [eax + 0x28]
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x48]
            sar eax, 1
            imul eax, ebp
            lea esi, [esi + eax*2]
            mov eax, dword ptr [esp + 0x28]
            sub ecx, eax
    L004f72c1:
            mov eax, dword ptr [esp + 0x34]
            mov ebp, dword ptr [esp + 0x2c]
            add ebp, eax
            sub edi, 0x3e8
            mov dword ptr [esp + 0x2c], ebp
            mov ebp, dword ptr [esp + 0x20]
            add ebx, eax
            add ecx, ebp
            fld st(0)
            test edi, edi
            mov dword ptr [esp + 0x18], ebx
            lea esi, [esi + eax*2]
            mov dword ptr [esp + 0x24], ecx
            faddp st(2), st(0)
            jg L004f722e
            mov eax, dword ptr [esp + 0x4c]
            movsx eax, word ptr [eax + 0x28]
    L004f72fc:
            mov ebp, dword ptr [esp + 0x1c]
            add edi, edx
            add ebp, eax
            test edi, edi
            mov dword ptr [esp + 0x1c], ebp
            jle L004f72fc
            jmp L004f722e
    L004f7311:
            mov eax, ecx
            mov ecx, edi
            cdq
            fld dword ptr [ebp + 8]
            sub eax, edx
            sar eax, 1
            sub ecx, eax
            mov eax, dword ptr [esp + 0x20]
            fsub dword ptr [ebx + 8]
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x24], ecx
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 2
            cdq
            fadd st(0), st(0)
            idiv dword ptr [esp + 0x48]
            fidiv dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x48], eax
            mov edi, eax
    L004f7347:
            fld dword ptr [gFLOAT_0058afdc]
            fsub st(0), st(2)
            xor edx, edx
            mov dx, word ptr [esi]
            fmul dword ptr [gMatchFloat_0058afe4]
            mov dword ptr [esp + 0x2c], edx
            fild dword ptr [esp + 0x2c]
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004f738c
            call _ftol
            mov edx, dword ptr [esp + 0x1c]
            mov word ptr [esi], ax
            mov eax, dword ptr [esp + 0x18]
            xor ecx, ecx
            mov cl, byte ptr [eax]
            mov cl, byte ptr [ecx + edx]
            mov byte ptr [eax], cl
            mov ecx, dword ptr [esp + 0x24]
            jmp L004f7392
    L004f738c:
            mov eax, dword ptr [esp + 0x18]
            fstp st(0)
    L004f7392:
            mov edx, dword ptr [esp + 0x30]
            mov ebx, dword ptr [esp + 0x14]
            cmp edx, ebx
            je L004f7426
            test ecx, ecx
            jl L004f73b5
            mov edx, dword ptr [esp + 0x34]
            add eax, edx
            lea esi, [esi + edx*2]
            mov edx, dword ptr [esp + 0x20]
            sub ecx, edx
    L004f73b5:
            mov ebx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x30]
            mov ebp, dword ptr [esp + 0x28]
            add edx, ebx
            mov dword ptr [esp + 0x30], edx
            mov edx, dword ptr [esp + 0x40]
            add ecx, ebp
            mov ebp, ebx
            movsx edx, word ptr [edx + 0x28]
            fld st(0)
            faddp st(2), st(0)
            imul ebp, edx
            add eax, ebp
            sub edi, 0x3e8
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x24], ecx
            movsx eax, word ptr [eax + 0x28]
            cdq
            sub eax, edx
            sar eax, 1
            imul eax, ebx
            test edi, edi
            lea esi, [esi + eax*2]
            jg L004f7347
            mov edx, dword ptr [esp + 0x4c]
            movsx eax, word ptr [edx + 0x28]
    L004f740d:
            mov ebp, dword ptr [esp + 0x48]
            mov ebx, dword ptr [esp + 0x1c]
            add edi, ebp
            add ebx, eax
            test edi, edi
            mov dword ptr [esp + 0x1c], ebx
            jle L004f740d
            jmp L004f7347
    L004f7426:
            fstp st(0)
            fstp st(0)
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret 0x10
    L004f7439:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x2c
            ret 0x10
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
