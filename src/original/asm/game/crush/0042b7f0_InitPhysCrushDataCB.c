/* Original assembly of InitPhysCrushDataCB. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042b7f0
intptr_t C2_NAKED C2_HOOK_CDECL InitPhysCrushDataCB(br_actor* actor, void* data) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x2c
            mov eax, dword ptr [eax + 0x60]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            je L0042baf0
            mov edi, dword ptr [eax + 8]
            test edi, edi
            mov dword ptr [esp + 0x14], edi
            je L0042baf0
            mov esi, dword ptr [eax]
            test esi, esi
            je L0042baf0
            fld dword ptr [esi + 0x44]
            fld dword ptr [esi + 0x40]
            fsub dword ptr [esi + 0x34]
            fxch st(1)
            fsub dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x48]
            fsub dword ptr [esi + 0x3c]
            fxch st(1)
            fmulp st(2), st(0)
            mov edx, dword ptr [esp + 0x44]
            fmulp st(1), st(0)
            fmul dword ptr [edx + 4]
            fcom dword ptr [gFLOAT_00589a58]
            fstp dword ptr [edi + 0x24]
            fnstsw ax
            test ah, 1
            je L0042b857
            mov dword ptr [edi + 0x24], 0x3c23d70a
    L0042b857:
            mov ebx, dword ptr [edi + 0x30]
            test ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            je L0042bad2
            test byte ptr [ebx + 0x20], 2
            jne L0042b9b2
            mov ax, word ptr [ebx + 0xe]
            mov ecx, dword ptr [edx]
            mov ebp, dword ptr [esi + 8]
            and eax, 0xffff
            mov ecx, dword ptr [ecx + 8]
            xor edx, edx
            mov dx, word ptr [ebx + 0xa]
            lea eax, [eax + eax*4]
            add ecx, 0x14
            xor edi, edi
            fld dword ptr [ebp + eax*8]
            mov di, word ptr [ebx + 0x10]
            lea eax, [ebp + eax*8]
            lea ebx, [edx + edx*4]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            fsub dword ptr [ebp + ebx*8]
            fxch st(1)
            fsub dword ptr [ebp + ebx*8 + 4]
            fxch st(2)
            fsub dword ptr [ebp + ebx*8 + 8]
            lea eax, [ebp + ebx*8]
            lea edi, [edi + edi*4]
            fld dword ptr [ebp + edi*8]
            fld dword ptr [ebp + edi*8 + 4]
            fld dword ptr [ebp + edi*8 + 8]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            lea edi, [ebp + edi*8]
            fxch st(5)
            fst dword ptr [esp + 0x1c]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0x24]
            fsub dword ptr [eax + 4]
            fxch st(3)
            fsub dword ptr [eax + 8]
            fld dword ptr [esi + 0x34]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(4)
            fsubp st(2), st(0)
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fsubp st(4), st(0)
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x28]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fxch st(2)
            fadd dword ptr [esi + 0x40]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x38]
            fadd dword ptr [esi + 0x44]
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fld dword ptr [esi + 0x48]
            fadd dword ptr [esi + 0x3c]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(2)
            _emit 0xd8
        _emit 0x21
            fxch st(2)
            fsub dword ptr [ecx + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            mov ebx, dword ptr [esp + 0x10]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0042b9ae
            mov ax, word ptr [ebx + 0xe]
            mov word ptr [ebx + 0xe], dx
            mov word ptr [ebx + 0xa], ax
    L0042b9ae:
            mov edi, dword ptr [esp + 0x14]
    L0042b9b2:
            mov ecx, dword ptr [edi + 0x30]
            mov ebp, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [ecx + 0xa]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [esi + 8]
            lea ecx, [eax + edx*8]
            mov eax, dword ptr [ebp + 0xc]
            test eax, eax
            mov dword ptr [esp + 0x14], ecx
            je L0042b9e4
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L0042b9e4
            mov eax, dword ptr [eax]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jne L0042b9ee
    L0042b9e4:
            mov ecx, offset gMatchFloat_0058fa60
            call PDFatalError
    L0042b9ee:
            mov edx, dword ptr [esp + 0x14]
            add ebp, 0x2c
            push ebp
            lea eax, [esp + 0x34]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea ecx, [esp + 0x30]
            call FindNearestVertex
            mov ecx, dword ptr [edi + 0x30]
            mov word ptr [ecx + 0xc], ax
            mov edx, dword ptr [edi + 0x30]
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [edx + 0x10]
            lea eax, [eax + eax*4]
            lea edx, [ecx + eax*8]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x14], edx
            mov eax, dword ptr [eax + 0xc]
            test eax, eax
            je L0042ba4a
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L0042ba4a
            mov eax, dword ptr [eax]
            test eax, eax
            mov dword ptr [esp + 0x40], eax
            jne L0042ba54
    L0042ba4a:
            mov ecx, offset gMatchFloat_0058fa60
            call PDFatalError
    L0042ba54:
            mov ecx, dword ptr [esp + 0x14]
            push ebp
            lea edx, [esp + 0x34]
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x4c]
            add esp, 0xc
            lea ecx, [esp + 0x30]
            call FindNearestVertex
            mov ecx, dword ptr [edi + 0x30]
            mov word ptr [ecx + 0x12], ax
            mov edx, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [ebx + 0x10]
            lea eax, [eax + eax*4]
            lea ecx, [edx + eax*8]
            xor eax, eax
            mov ax, word ptr [ebx + 0xe]
            _emit 0xd9
        _emit 0x01
            lea eax, [eax + eax*4]
            fsub dword ptr [edx + eax*8]
            fld dword ptr [ecx + 4]
            fsub dword ptr [edx + eax*8 + 4]
            lea eax, [edx + eax*8]
            mov edx, dword ptr [esp + 0x44]
            fld dword ptr [ecx + 8]
            fsub dword ptr [eax + 8]
            mov ecx, dword ptr [edi + 0x30]
            fld st(2)
            fmulp st(3), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(3), st(0)
            fld st(0)
            fmul st(0), st(1)
            faddp st(3), st(0)
            fxch st(2)
            fsqrt
            fxch st(2)
            fstp st(0)
            fstp st(0)
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [ecx + 0x1c]
    L0042bad2:
            mov edi, dword ptr [edi + 0x34]
            test edi, edi
            je L0042baf0
            mov eax, dword ptr [edx]
            mov dword ptr [edi + 0x2c], eax
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov ecx, edi
            add edx, 0x24
            push edx
            mov edx, esi
            call SetUpSemiDetachJointStuff
    L0042baf0:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x2c
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
