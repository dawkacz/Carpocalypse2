/* Original assembly of FUN_0043a5b0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043a5b0
void C2_NAKED C2_HOOK_FASTCALL FUN_0043a5b0(void* pElement, void* pArg2, void* pArg3) {
    __asm {
            mov eax, 0x3068
            call _chkstk
            mov dword ptr [esp + 0x34], edx
            push ebx
            push ebp
            push esi
            mov esi, ecx
            test esi, esi
            push edi
            mov dword ptr [esp + 0x58], esi
            je L0043aa06
            mov ebp, dword ptr [esi + 0x28]
            test ebp, ebp
            je L0043aa06
            mov eax, dword ptr [ebp + 4]
            test eax, eax
            mov dword ptr [esp + 0x5c], eax
            je L0043aa06
            cmp word ptr [esi + 0x10], 0x400
            jbe L0043a5fc
            mov ecx, offset gMatchFloat_0058fd00
            call PDFatalError
    L0043a5fc:
            mov ebx, dword ptr [esp + 0x307c]
            mov ax, word ptr [ebp + 8]
            xor ecx, ecx
            mov word ptr [esp + 0x28], ax
            cmp word ptr [esi + 0x10], cx
            mov edi, dword ptr [ebx + 0x60]
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x48], ecx
            jbe L0043a9cf
    L0043a623:
            mov eax, dword ptr [esp + 0x5c]
            mov ebp, ecx
            and ebp, 0xffff
            lea edx, [ebp + ebp*4]
            mov al, byte ptr [eax + edx*2 + 6]
            test al, 8
            je L0043a9a8
            mov edx, dword ptr [esi + 8]
            lea ecx, [ebp + ebp*4]
            test al, 0x10
            lea esi, [edx + ecx*8]
            je L0043a6fa
            _emit 0xd9
        _emit 0x06
            lea eax, [ebp + ebp*2]
            mov ebp, dword ptr [esp + 0x44]
            shl eax, 2
            fchs
            fstp dword ptr [esp + eax + 0x78]
            fld dword ptr [esi + 4]
            lea ecx, [esp + eax + 0x78]
            lea edx, [esp + eax + 0x7c]
            fchs
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [esi + 8]
            lea eax, [esp + eax + 0x80]
            mov dword ptr [esp + 0x10], ecx
            fchs
            _emit 0xd9
        _emit 0x18
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x18], eax
            lea eax, [esp + 0x1c]
            fadd dword ptr [esi + 4]
            push ebx
            lea ecx, [esp + 0x64]
            push eax
            push ecx
            mov dword ptr [esp + 0x20], edx
            fstp dword ptr [esp + 0x2c]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x30]
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x6c]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esp + 0x64]
            fsub dword ptr [ebp + 4]
            fstp dword ptr [esi + 4]
            fld dword ptr [esp + 0x68]
            fsub dword ptr [ebp + 8]
            fstp dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x06
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x00
            fadd dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esp + 0x18]
            jmp L0043a98f
    L0043a6fa:
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [edi + 0x78]
            and eax, 0xffff
            push 0x41200000
            push 0xc1200000
            lea ecx, [esp + 0x54]
            lea eax, [eax + eax*2]
            lea edx, [edx + eax*2]
            call ExpandVector3
            fld dword ptr [esp + 0x4c]
            fsub dword ptr [edi + 0x24]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fld dword ptr [ebx + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [edi + 0x28]
            fld dword ptr [ebx + 0x3c]
            fld dword ptr [ebx + 0x34]
            fld dword ptr [ebx + 0x40]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            fsub dword ptr [edi + 0x2c]
            fld dword ptr [ebx + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi + 0x30]
            fdivr dword ptr [esp + 0x1c]
            inc dword ptr [esp + 0x28]
            fst dword ptr [esp + 0x18]
            fld dword ptr [edi + 0x34]
            fdivr dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [edi + 0x38]
            fdivr dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x10]
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(2), st(0)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 0x4c]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [ebx + 0x38]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebx + 0x44]
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [ebx + 0x50]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [edi + 0x44]
            fld dword ptr [edi + 0x50]
            fld dword ptr [edi + 0x48]
            fld dword ptr [edi + 0x54]
            fld dword ptr [edi + 0x4c]
            fld dword ptr [edi + 0x58]
            fld dword ptr [ebx + 0x54]
            fadd dword ptr [esp + 0x2c]
            fmul st(0), st(7)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 0x58]
            fadd dword ptr [esp + 0x30]
            fmul st(0), st(7)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [ebx + 0x5c]
            fadd dword ptr [esp + 0x34]
            fmul st(0), st(7)
            fstp dword ptr [esp + 0x34]
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            faddp st(4), st(0)
            fld dword ptr [edi + 0x5c]
            fmul dword ptr [esp + 0x14]
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [edi + 0x60]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [edi + 0x64]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edi + 0x68]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [esp + 0x44]
            fadd dword ptr [esp + 0x38]
            fld dword ptr [edi + 0x6c]
            fadd dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [edi + 0x70]
            fadd dword ptr [esp + 0x40]
            fmulp st(1), st(0)
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fxch st(2)
            fsub dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            lea eax, [ebp + ebp*2]
            fstp dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(3)
            fchs
            shl eax, 2
            fstp dword ptr [esp + eax + 0x78]
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 0x1c]
            lea ecx, [esp + eax + 0x78]
            lea edx, [esp + eax + 0x7c]
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fchs
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [esi + 8]
            fxch st(3)
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fchs
            fstp dword ptr [esp + eax + 0x80]
            lea eax, [esp + eax + 0x80]
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fsub st(0), st(4)
            fxch st(3)
            fstp st(4)
            fstp dword ptr [esi + 4]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esp + 0x34]
            fxch st(3)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fst dword ptr [esp + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x74]
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esi + 8]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(2)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            _emit 0xd8
        _emit 0x01
            _emit 0xd9
        _emit 0x19
            _emit 0xd9
        _emit 0x02
            fadd dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x1a
    L0043a98f:
            _emit 0xd9
        _emit 0x00
            fadd dword ptr [esi + 8]
            mov esi, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x10], 1
            _emit 0xd9
        _emit 0x18
            jmp L0043a9c0
    L0043a9a8:
            lea ebp, [ebp + ebp*2]
            shl ebp, 2
            xor eax, eax
            mov dword ptr [esp + ebp + 0x78], eax
            mov dword ptr [esp + ebp + 0x7c], eax
            mov dword ptr [esp + ebp + 0x80], eax
    L0043a9c0:
            inc ecx
            cmp cx, word ptr [esi + 0x10]
            mov dword ptr [esp + 0x48], ecx
            jb L0043a623
    L0043a9cf:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L0043aa06
            mov ax, word ptr [esi + 0x20]
            test al, 0x20
            je L0043a9ee
            mov ecx, dword ptr [esi + 0x28]
            test ecx, ecx
            je L0043a9ee
            mov dword ptr [ecx], 1
            jmp L0043a9fb
    L0043a9ee:
            or al, 0x20
            mov dword ptr [esi + 0x24], 0x431590
            mov word ptr [esi + 0x20], ax
    L0043a9fb:
            lea edx, [esp + 0x78]
            mov ecx, esi
            call AddModelMashToPipingSession
    L0043aa06:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3068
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
            nop
            nop
    }
}
