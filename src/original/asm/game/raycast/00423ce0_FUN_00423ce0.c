/* Original assembly of FUN_00423ce0. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00423ce0
int C2_NAKED C2_HOOK_FASTCALL FUN_00423ce0(br_vector3* pStart, br_vector3* pEnd, tPhysics_object* pOwner, br_scalar* pSphere, void* pCollision_list, int pCollision_count, br_vector3* pEdge_start, br_vector3* pEdge_end, void* pCollision_data) {
    __asm {
            sub esp, 0x48
            lea eax, [esp + 0x50]
            push esi
            push 0
            mov esi, dword ptr [esp + 0x58]
            push 0
            push eax
            lea eax, [esp + 0x34]
            push eax
            lea eax, [esp + 0x50]
            push eax
            mov eax, dword ptr [esp + 0x78]
            push esi
            push eax
            mov eax, dword ptr [esp + 0x7c]
            push eax
            call FUN_0045d920
            fld dword ptr [esp + 0x54]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00423ec0
            push edi
            mov edi, dword ptr [esp + 0x54]
            lea edx, [esp + 0x2c]
            lea eax, [esp + 8]
            lea ecx, [edi + 0x8c]
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [edi]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x2c]
            push ecx
            lea eax, [esp + 0x18]
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x64]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            fmul st(0), st(5)
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(3)
            fadd dword ptr [esp + 0x20]
            fxch st(2)
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            add esp, 0xc
            fstp st(3)
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00423dfd
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            jmp L00423e19
    L00423dfd:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            fld dword ptr [gFLOAT_00589978]
            mov dword ptr [esp + 0x40], 0
    L00423e19:
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul st(0), st(4)
            fld dword ptr [esi + 4]
            fxch st(2)
            fmul st(0), st(4)
            fld dword ptr [esi + 8]
            fxch st(4)
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esi + 0xc]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            fadd dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(3)
            fadd dword ptr [esp + 0x24]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x6c]
            mov eax, dword ptr [esp + 0x58]
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 8]
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            push 0
            push ecx
            fstp dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x68]
            push 4
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fchs
            fxch st(1)
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            push edi
            push ecx
            mov ecx, dword ptr [esp + 0x70]
            lea edx, [esp + 0x1c]
            fstp dword ptr [esp + 0x24]
            push 0
            push edx
            lea edx, [esp + 0x3c]
            push eax
            call FUN_00422fe0
            pop edi
            pop esi
            add esp, 0x48
            ret 0x1c
    L00423ec0:
            mov eax, dword ptr [esp + 0x5c]
            pop esi
            add esp, 0x48
            ret 0x1c
            nop
            nop
            nop
            nop
            nop
    }
}
