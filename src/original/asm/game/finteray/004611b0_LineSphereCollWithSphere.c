/* Original assembly of LineSphereCollWithSphere. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x004611b0
int C2_NAKED C2_HOOK_FASTCALL LineSphereCollWithSphere(const br_vector3* pStart, const br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            mov eax, dword ptr [esp + 0x10]
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x18]
            push edi
            mov edi, dword ptr [esp + 0x14]
            push eax
            push esi
            push ebx
            mov ebp, edx
            push edi
            call LineSphereColl
            xor ecx, ecx
            cmp eax, ecx
            jne L00461304
            fld dword ptr [edi + 4]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [edi + 8]
            fsub dword ptr [ebp + 4]
            mov edx, dword ptr [esi]
            mov dword ptr [esp + 0x14], edx
            fstp dword ptr [esi + 4]
            fld dword ptr [edi + 0xc]
            fsub dword ptr [ebp + 8]
            fld dword ptr [esi + 4]
            fstp dword ptr [esp + 0x1c]
            fst dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esi + 8]
            fld dword ptr [edi + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [gFLOAT_00589ff4]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_00589ff8]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fsubr dword ptr [edi + 0x10]
            fxch st(1)
            fstp st(2)
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00461260
            fstp st(0)
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L00461260:
            fcomp dword ptr [edi + 0x10]
            fnstsw ax
            test ah, 1
            je L00461273
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L00461273:
            fld dword ptr [esp + 0x1c]
            fsqrt
            fcom dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 0x41
            jne L004612ae
            fdivr qword ptr [gDouble_00589fe8]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            fstp st(0)
            jmp L004612bc
    L004612ae:
            fstp st(0)
            mov dword ptr [esi], 0x3f800000
            mov dword ptr [esi + 4], ecx
            mov dword ptr [esi + 8], ecx
    L004612bc:
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x0e
            mov ecx, dword ptr [esp + 0x20]
            mov eax, 2
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [esi + 4]
            _emit 0xd8
        _emit 0x0f
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            fstp dword ptr [ebx + 4]
            fld dword ptr [esi + 8]
            _emit 0xd8
        _emit 0x0f
            fld dword ptr [ebx + 4]
            fxch st(1)
            fstp dword ptr [ebx + 8]
            fxch st(1)
            fadd dword ptr [edi + 4]
            fld dword ptr [ebx + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1b
            fxch st(1)
            fadd dword ptr [edi + 8]
            fstp dword ptr [ebx + 4]
            fadd dword ptr [edi + 0xc]
            fstp dword ptr [ebx + 8]
            mov dword ptr [ecx], 0x3f800000
    L00461304:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
            nop
            nop
            nop
            nop
            nop
    }
}
