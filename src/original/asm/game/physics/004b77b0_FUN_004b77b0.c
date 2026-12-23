/* Original assembly of FUN_004b77b0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b77b0
void C2_NAKED C2_HOOK_FASTCALL FUN_004b77b0(float* pDestination, tPhysics_joint_data** pJoint_data, int pCount) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0xc
            test eax, eax
            jle L004b7953
            push edi
            push esi
            mov esi, ecx
            push ebx
            sub esi, edx
            mov edi, eax
            mov ebx, 0xb
    L004b77cd:
            mov eax, dword ptr [edx]
            mov ecx, dword ptr [eax + 0x5c]
            cmp ecx, ebx
            mov ecx, dword ptr [eax + 4]
            jne L004b782e
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x34]
            fld dword ptr [ecx + 0x74]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x2c]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + edx]
            mov eax, dword ptr [edx]
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004b7946
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ecx + 0x7c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x40]
            faddp st(1), st(0)
            fadd dword ptr [esi + edx]
            fstp dword ptr [esi + edx]
            jmp L004b7946
    L004b782e:
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x1c]
            fmul dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x18]
            fmul dword ptr [ecx + 0x7c]
            fsubp st(1), st(0)
            fadd dword ptr [ecx + 0x1a8]
            fstp dword ptr [esp + 0xc]
            fld dword ptr [eax + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [ecx + 0x74]
            fmulp st(5), st(0)
            fxch st(4)
            fsubp st(1), st(0)
            fld dword ptr [ecx + 0x74]
            fxch st(1)
            fadd dword ptr [ecx + 0x1ac]
            fstp dword ptr [esp + 0x10]
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fadd dword ptr [ecx + 0x1b0]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + edx]
            mov eax, dword ptr [edx]
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004b7946
            fld dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [ecx + 0x7c]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [eax + 0x20]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            fadd dword ptr [ecx + 0x1a8]
            fld dword ptr [ecx + 0x74]
            fmulp st(3), st(0)
            fstp dword ptr [esp + 0xc]
            fld dword ptr [eax + 0x24]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [ecx + 0x74]
            fmulp st(2), st(0)
            fadd dword ptr [ecx + 0x1ac]
            fld dword ptr [eax + 0x20]
            fmul dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fsubp st(4), st(0)
            fld dword ptr [eax + 0x40]
            fxch st(4)
            fadd dword ptr [ecx + 0x1b0]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esi + edx]
            fstp dword ptr [esi + edx]
            fstp st(0)
    L004b7946:
            add edx, 4
            dec edi
            jne L004b77cd
            pop ebx
            pop esi
            pop edi
    L004b7953:
            add esp, 0xc
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
