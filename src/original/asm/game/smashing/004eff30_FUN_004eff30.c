/* Original assembly of FUN_004eff30. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eff30
void C2_NAKED C2_HOOK_FASTCALL FUN_004eff30(tSmash_vertex* pFragment, tU32 pTime, float pDelta_time) {
    __asm {
            sub esp, 0x20
            fld dword ptr [esp + 0x24]
            fmul dword ptr [gFLOAT_0058af5c]
            push ebx
            push esi
            push edi
            mov ebx, edx
            mov esi, ecx
            fst dword ptr [esp + 0x30]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x40
            jne DoFragMovement
            mov al, byte ptr [esi + 0x34]
            xor ecx, ecx
            cmp al, cl
            jne DoFragMovement
            fld dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [gGravity_multiplier]
            fmul st(0), st(2)
            fld dword ptr [esi + 0x20]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul qword ptr [gDOUBLE_0058af60]
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058af68]
            mov eax, dword ptr [esi]
            fld dword ptr [eax + 0x50]
            fld dword ptr [esi + 0x24]
            fmul dword ptr [esp + 0x30]
            fst dword ptr [esp + 0x1c]
            fxch st(3)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058af68]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fmul qword ptr [gDOUBLE_0058af68]
            fld dword ptr [eax + 0x54]
            fxch st(1)
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            fld dword ptr [eax + 0x58]
            fxch st(2)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [eax + 0x58]
            mov edi, dword ptr [esi]
            fmul dword ptr [gGravity_multiplier]
            fld dword ptr [esi + 0x20]
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058af70]
            add edi, 0x2c
            fsubp st(1), st(0)
            fstp dword ptr [esi + 0x20]
            fstp st(0)
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x28]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fstp st(2)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x2c]
            fdiv st(0), st(2)
            fxch st(1)
            fdiv st(0), st(2)
            fld dword ptr [esp + 0x30]
            fmulp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld st(1)
            fabs
            fst dword ptr [esp + 0x30]
            fcomp qword ptr [gDOUBLE_0058af78]
            fstp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 1
            jne L004f00c8
            mov eax, dword ptr [edi + 0x24]
            mov edx, dword ptr [edi + 0x28]
            fmul qword ptr [gDOUBLE_0058af80]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [edi + 0x2c]
            lea eax, [esp + 0x20]
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [edi + 0x24], ecx
            mov dword ptr [edi + 0x28], ecx
            mov dword ptr [edi + 0x2c], ecx
            push eax
            call _ftol
            push eax
            push edi
            call BrMatrix34PostRotate
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [edi + 0x24]
            add esp, 0xc
            fstp dword ptr [edi + 0x28]
            fstp dword ptr [edi + 0x2c]
            jmp DoFragMovement
    L004f00c8:
            fstp st(0)
    }
}
