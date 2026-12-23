/* Original assembly of FUN_00422fe0. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00422fe0
int C2_NAKED C2_HOOK_FASTCALL FUN_00422fe0(tCollision_contact* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal) {
    __asm {
            sub esp, 0x20
            mov dword ptr [esp], edx
            push ebx
            mov edx, dword ptr [esp + 0x38]
            push ebp
            push esi
            push edi
            mov eax, dword ptr [edx + 0x228]
            test eax, eax
            jne L00423131
            mov edi, dword ptr [edx + 0x18c]
            test edi, edi
            je L00423131
            cmp dword ptr [edi], 0
            je L00423131
            fld dword ptr [edx + 0x30]
            fld dword ptr [edx + 0x38]
            fld dword ptr [edx + 0x24]
            fld dword ptr [edx + 0x2c]
            fld dword ptr [edx + 0x34]
            fld dword ptr [edx + 0x28]
            fxch st(5)
            fsub dword ptr [edi + 8]
            xor esi, esi
            fstp dword ptr [esp + 0x24]
            fsub dword ptr [edi + 0xc]
            fxch st(2)
            fsub dword ptr [edi + 8]
            fxch st(4)
            fsub dword ptr [edi + 0xc]
            fxch st(3)
            fsub dword ptr [edi + 0x10]
            fxch st(1)
            fsub dword ptr [edi + 0x10]
            fld dword ptr [gFLOAT_00589978]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x44]
    L00423070:
            fld dword ptr [esp + esi + 0x18]
            fld dword ptr [esp + esi + 0x24]
            fabs
            fxch st(1)
            fld st(1)
            fxch st(1)
            fabs
            fstp dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            jne L00423097
            fstp st(0)
            fld dword ptr [esp + 0x14]
    L00423097:
            fcom dword ptr [esp + 0x44]
            fnstsw ax
            test ah, 0x41
            jne L004230a8
            fstp dword ptr [esp + 0x44]
            jmp L004230aa
    L004230a8:
            fstp st(0)
    L004230aa:
            add esi, 4
            cmp esi, 0xc
            jl L00423070
            mov eax, dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [edi + 8]
            fld dword ptr [esp + 0x44]
            fsub qword ptr [gDouble_00589980]
            fxch st(1)
            fabs
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            fcomp dword ptr [esp + 0x44]
            fsub dword ptr [edi + 0xc]
            fxch st(1)
            fsub dword ptr [edi + 0x10]
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x20]
            je L0042312f
            fabs
            fcom dword ptr [esp + 0x44]
            fnstsw ax
            test ah, 1
            je L0042312f
            fld dword ptr [edx + 0x34]
            fsub dword ptr [edx + 0x28]
            fxch st(1)
            fadd st(0), st(0)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00423131
            fld dword ptr [esp + 0x20]
            fabs
            fcomp dword ptr [esp + 0x44]
            fnstsw ax
            test ah, 1
            je L00423131
            mov eax, dword ptr [esp + 0x40]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x20
    L0042312f:
            fstp st(0)
    L00423131:
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x40]
            test ebp, ebp
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            fsub dword ptr [edx + 0x14]
            fxch st(1)
            fsub dword ptr [edx + 0x18]
            fxch st(2)
            fsub dword ptr [edx + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            mov edi, 0
            fstp dword ptr [esp + 0x2c]
            jle L0042321b
            lea esi, [ecx + 0x18]
    L00423170:
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi - 4]
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x40]
            fstp st(1)
            fcomp qword ptr [gDouble_00589988]
            fnstsw ax
            test ah, 1
            je L0042320f
            mov eax, dword ptr [esp + 0x38]
            fld dword ptr [eax + 8]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [eax + 4]
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [esi + 0x18]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom qword ptr [gDouble_00589970]
            fnstsw ax
            test ah, 0x41
            jne L004231fe
            fld dword ptr [esp + 0x40]
            fcomp qword ptr [gDouble_00589990]
            fnstsw ax
            test ah, 1
            jne L0042330a
    L004231fe:
            fcomp qword ptr [gDouble_00589998]
            fnstsw ax
            test ah, 1
            jne L004232fe
    L0042320f:
            inc edi
            add esi, 0x60
            cmp edi, ebp
            jl L00423170
    L0042321b:
            cmp ebp, 4
            jge L0042322f
            lea eax, [ebp + ebp*2]
            shl eax, 5
            inc ebp
            mov dword ptr [eax + ecx], 0x40000000
    L0042322f:
            xor esi, esi
            mov ebx, ecx
            test ebp, ebp
            jle L004232fe
    L0042323b:
            fld dword ptr [esp + 0x34]
            _emit 0xd8
        _emit 0x1b
            fnstsw ax
            test ah, 1
            jne L0042325c
            inc esi
            add ebx, 0x60
            cmp esi, ebp
            jl L0042323b
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x20
    L0042325c:
            cmp ebp, 3
            mov eax, 3
            jg L00423268
            mov eax, ebp
    L00423268:
            cmp eax, esi
            jl L00423294
            lea edi, [eax + eax*2]
            sub eax, esi
            shl edi, 5
            add edi, ecx
            inc eax
            mov dword ptr [esp + 0x40], eax
    L0042327b:
            lea eax, [edi - 0x60]
            mov ecx, 0x18
            mov esi, eax
            rep movsd
            mov edi, eax
            mov eax, dword ptr [esp + 0x40]
            dec eax
            mov dword ptr [esp + 0x40], eax
            jne L0042327b
    L00423294:
            fld dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x4c]
            mov eax, dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x1b
            mov dword ptr [ebx + 4], edx
            mov dword ptr [ebx + 8], 0
            mov dword ptr [ebx + 0xc], ecx
            mov ecx, dword ptr [eax]
            mov dword ptr [ebx + 0x2c], ecx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [ebx + 0x30], ecx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [ebx + 0x34], eax
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x50]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [edx + 0x14]
            test ecx, ecx
            fstp dword ptr [ebx + 0x14]
            fld dword ptr [eax + 4]
            fsub dword ptr [edx + 0x18]
            fstp dword ptr [ebx + 0x18]
            fld dword ptr [eax + 8]
            fsub dword ptr [edx + 0x1c]
            fstp dword ptr [ebx + 0x1c]
            je L004232f7
            mov edx, dword ptr [ecx]
            mov dword ptr [ebx + 0x20], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ebx + 0x24], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [ebx + 0x28], ecx
    L004232f7:
            mov edx, dword ptr [esp + 0x48]
            mov dword ptr [ebx + 0x5c], edx
    L004232fe:
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x20
    L0042330a:
            pop edi
            mov eax, ebp
            pop esi
            pop ebp
            fstp st(0)
            pop ebx
            add esp, 0x20
            ret 0x20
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
