/* Original assembly of CrushModelVertices. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043b510
int C2_NAKED C2_HOOK_FASTCALL CrushModelVertices(br_model* pModel, tModel_mash_context* pContext) {
    __asm {
            mov eax, 0x3030
            call _chkstk
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebp, edx
            push edi
            test esi, esi
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x24], esi
            je L0043b72c
            mov eax, dword ptr [esi + 0x28]
            test eax, eax
            je L0043b72c
            mov edi, dword ptr [eax + 4]
            test edi, edi
            je L0043b72c
            cmp word ptr [esi + 0x10], 0x400
            jbe L0043b55a
            mov ecx, offset gMatchFloat_0058fd34
            call PDFatalError
    L0043b55a:
            fld dword ptr [gCrushZero]
            cmp word ptr [esi + 0x10], 0
            mov ebx, dword ptr [esi + 8]
            fst dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x20], 0
            jbe L0043b6c9
            add edi, 6
            xor ebp, ebp
            mov dword ptr [esp + 0x14], edi
            mov edi, ebx
            neg edi
            fstp st(0)
            mov dword ptr [esp + 0x18], edi
            jmp L0043b595
    L0043b58f:
            mov edi, dword ptr [esp + 0x18]
            fstp st(0)
    L0043b595:
            mov eax, dword ptr [esp + 0x14]
            push 0x41200000
            push 0xc1200000
            lea ecx, [esp + 0x3c]
            lea edx, [eax - 6]
            call ExpandVector3
            mov edx, dword ptr [ebx + 4]
            mov ecx, dword ptr [ebx]
            mov eax, dword ptr [ebx + 8]
            mov dword ptr [esp + 0x2c], edx
            fld dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x28], ecx
            lea edx, [esp + edi + 0x34]
            mov dword ptr [esp + 0x30], eax
            xor esi, esi
            mov ecx, ebx
            lea edi, [esp + edi + 0x28]
    L0043b5d3:
            fld dword ptr [edx + ecx]
            fsub dword ptr [edi + ecx]
            fabs
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0043b66e
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 0xc]
            _emit 0xd9
        _emit 0x00
            fadd st(0), st(1)
            _emit 0xd9
        _emit 0x18
            fstp st(0)
            fld dword ptr [edx + ecx]
            fcomp dword ptr [edi + ecx]
            fnstsw ax
            test ah, 1
            je L0043b63b
            mov eax, dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x11
            fcomp dword ptr [edx + ecx]
            fnstsw ax
            test ah, 1
            je L0043b622
            mov eax, dword ptr [edx + ecx]
            mov dword ptr [ecx], eax
    L0043b622:
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edi + ecx]
            lea eax, [esi + ebp]
            fld st(0)
            fsubp st(2), st(0)
            fstp dword ptr [esp + eax*4 + 0x40]
            mov eax, dword ptr [esp + 0x14]
            and byte ptr [eax], 0xfb
            jmp L0043b67b
    L0043b63b:
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x01
            _emit 0xd9
        _emit 0x11
            fcomp dword ptr [edx + ecx]
            fnstsw ax
            test ah, 0x41
            jne L0043b655
            mov eax, dword ptr [edx + ecx]
            mov dword ptr [ecx], eax
    L0043b655:
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edi + ecx]
            lea eax, [esi + ebp]
            fld st(0)
            faddp st(2), st(0)
            fstp dword ptr [esp + eax*4 + 0x40]
            mov eax, dword ptr [esp + 0x14]
            and byte ptr [eax], 0xfb
            jmp L0043b67b
    L0043b66e:
            lea eax, [esi + ebp]
            fstp st(0)
            mov dword ptr [esp + eax*4 + 0x40], 0
    L0043b67b:
            inc esi
            add ecx, 4
            cmp esi, 3
            jl L0043b5d3
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x18]
            add edx, 0xa
            fst dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [esp + 0x24]
            xor ecx, ecx
            inc eax
            mov cx, word ptr [edx + 0x10]
            add ebp, 3
            add ebx, 0x28
            sub esi, 0x28
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x18], esi
            jl L0043b58f
            mov ebp, dword ptr [esp + 0x10]
            mov esi, edx
    L0043b6c9:
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L0043b71c
            mov ax, word ptr [esi + 0x20]
            test al, 0x20
            je L0043b6ed
            mov ecx, dword ptr [esi + 0x28]
            test ecx, ecx
            je L0043b6ed
            mov dword ptr [ecx], 1
            jmp L0043b6fa
    L0043b6ed:
            or al, 0x20
            mov dword ptr [esi + 0x24], 0x431590
            mov word ptr [esi + 0x20], ax
    L0043b6fa:
            lea edx, [esp + 0x40]
            mov ecx, esi
            call AddModelMashToPipingSession
            fld dword ptr [ebp + 8]
            fadd dword ptr [esp + 0x1c]
            xor eax, eax
            fstp dword ptr [ebp + 8]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3030
            ret
    L0043b71c:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3030
            ret
    L0043b72c:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x3030
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
