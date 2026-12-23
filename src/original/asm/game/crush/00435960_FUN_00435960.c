/* Original assembly of FUN_00435960. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435960
void C2_NAKED C2_HOOK_FASTCALL FUN_00435960(br_model* pModel, const br_vector3* pOffset, tCar_spec** ppCar, br_actor* pActor) {
    __asm {
            mov eax, 0x3040
            call _chkstk
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ebp, edx
            test edi, edi
            mov dword ptr [esp + 0x3c], edi
            je L00435d28
            mov ebx, dword ptr [edi + 0x28]
            test ebx, ebx
            je L00435d28
            mov eax, dword ptr [ebx + 4]
            test eax, eax
            mov dword ptr [esp + 0x40], eax
            je L00435d28
            cmp word ptr [edi + 0x10], 0x400
            jbe L004359aa
            mov ecx, offset gMatchData_0058fbd0
            call PDFatalError
    L004359aa:
            mov eax, dword ptr [esp + 0x3054]
            mov cx, word ptr [gCrush_vertex_compression_index]
            xor edx, edx
            mov esi, dword ptr [eax + 0x34]
            mov word ptr [ebx + 8], cx
            cmp word ptr [edi + 0x10], dx
            mov dword ptr [esp + 0x34], edx
            jbe L00435cf5
    L004359cf:
            mov ebx, dword ptr [esp + 0x34]
            mov eax, dword ptr [edi + 8]
            fld dword ptr [ebp + 4]
            and ebx, 0xffff
            lea ecx, [ebx + ebx*4]
            fld dword ptr [eax + ecx*8]
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fld dword ptr [ebp + 8]
            fxch st(1)
            lea edi, [eax + ecx*8]
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fadd dword ptr [edi + 4]
            fstp dword ptr [esp + 0x24]
            fadd dword ptr [edi + 8]
            fst dword ptr [esp + 0x28]
            mov ecx, dword ptr [esi + 0x74]
            fsub dword ptr [esi + 0x20]
            test ecx, ecx
            je L00435a23
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00435a36
            test ecx, ecx
            jne L00435ad0
    L00435a23:
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            jne L00435ad2
            jmp L00435a38
    L00435a36:
            fstp st(0)
    L00435a38:
            mov edx, dword ptr [esp + 0x3054]
            lea eax, [esp + 0x20]
            add edx, 4
            lea ecx, [esp + 0x44]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x4c]
            lea eax, [ebx + ebx*2]
            _emit 0xd9
        _emit 0x07
            lea edx, [ebx + ebx*4]
            add esp, 0xc
            shl eax, 2
            lea edx, [ecx + edx*2 + 6]
            lea ecx, [esp + eax + 0x50]
            lea ebx, [esp + eax + 0x54]
            fchs
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edi + 4]
            fld dword ptr [esp + 0x44]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fxch st(1)
            fchs
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [edi + 8]
            lea eax, [esp + eax + 0x58]
            mov dword ptr [esp + 0x1c], edx
            fchs
            _emit 0xd9
        _emit 0x18
            mov edx, 1
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esp + 0x48]
            fsub dword ptr [ebp + 4]
            fstp dword ptr [edi + 4]
            fld dword ptr [esp + 0x4c]
            fsub dword ptr [ebp + 8]
            fstp dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x07
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edi + 4]
            _emit 0xd8
        _emit 0x03
            _emit 0xd9
        _emit 0x1b
            _emit 0xd9
        _emit 0x00
            fadd dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esp + 0x1c]
            mov cl, byte ptr [eax]
            or cl, 0x18
            jmp L00435cda
    L00435ad0:
            fstp st(0)
    L00435ad2:
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            test ecx, ecx
            fstp dword ptr [esp + 0x18]
            je L00435b12
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00435b2f
    L00435b12:
            test ecx, ecx
            jne L00435cb6
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            jne L00435cb6
    L00435b2f:
            mov ecx, dword ptr [esp + 0x40]
            lea eax, [ebx + ebx*4]
            push 0x41200000
            push 0xc1200000
            lea eax, [ecx + eax*2 + 6]
            lea edx, [esp + 0x28]
            mov cl, byte ptr [eax]
            and cl, 0xef
            or cl, 8
            mov byte ptr [eax], cl
            mov eax, dword ptr [gCrush_vertex_compression_index]
            mov ecx, dword ptr [esi + 0x78]
            and eax, 0xffff
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            call CompressVector3
            inc word ptr [gCrush_vertex_compression_index]
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x30]
            fdivr dword ptr [esp + 0x10]
            fxch st(1)
            fdivr dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x38]
            fdivr dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x44]
            fld dword ptr [esi + 0x50]
            fld dword ptr [esi + 0x48]
            fld dword ptr [esi + 0x54]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x4c]
            fxch st(4)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x58]
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            faddp st(2), st(0)
            fld dword ptr [esi + 0x5c]
            fmul dword ptr [esp + 0x30]
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x38]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esi + 0x60]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(5), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esi + 0x64]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(3), st(0)
            lea ebx, [ebx + ebx*2]
            mov edx, 1
            shl ebx, 2
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x68]
            fadd st(0), st(1)
            fld dword ptr [esi + 0x70]
            fld dword ptr [esi + 0x6c]
            fadd st(0), st(4)
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x18]
            fxch st(5)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fxch st(3)
            fstp dword ptr [esp + ebx + 0x50]
            fxch st(1)
            fstp dword ptr [esp + ebx + 0x54]
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + ebx + 0x58]
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x24]
            fsub dword ptr [ebp + 4]
            fstp dword ptr [edi + 4]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [ebp + 8]
            fstp dword ptr [edi + 8]
            jmp L00435cdc
    L00435cb6:
            lea eax, [ebx + ebx*2]
            xor ecx, ecx
            shl eax, 2
            mov dword ptr [esp + eax + 0x50], ecx
            mov dword ptr [esp + eax + 0x54], ecx
            mov dword ptr [esp + eax + 0x58], ecx
            mov eax, dword ptr [esp + 0x40]
            lea ecx, [ebx + ebx*4]
            lea eax, [eax + ecx*2 + 6]
            mov cl, byte ptr [eax]
            and cl, 0xf7
    L00435cda:
            mov byte ptr [eax], cl
    L00435cdc:
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x3c]
            inc eax
            mov edi, ecx
            cmp ax, word ptr [ecx + 0x10]
            mov dword ptr [esp + 0x34], eax
            jb L004359cf
    L00435cf5:
            test edx, edx
            je L00435d28
            mov ax, word ptr [edi + 0x20]
            test al, 0x20
            je L00435d10
            mov ecx, dword ptr [edi + 0x28]
            test ecx, ecx
            je L00435d10
            mov dword ptr [ecx], 1
            jmp L00435d1d
    L00435d10:
            or al, 0x20
            mov dword ptr [edi + 0x24], 0x431590
            mov word ptr [edi + 0x20], ax
    L00435d1d:
            lea edx, [esp + 0x50]
            mov ecx, edi
            call AddModelMashToPipingSession
    L00435d28:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3040
            ret 8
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
