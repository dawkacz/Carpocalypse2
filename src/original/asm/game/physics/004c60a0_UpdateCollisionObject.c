/* Original assembly of UpdateCollisionObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c60a0
void C2_NAKED C2_HOOK_FASTCALL UpdateCollisionObject(tPhysics_object* pCollision_info) {
    __asm {
            push ecx
            push ebx
            mov ebx, ecx
            mov eax, dword ptr [ebx + 0x20]
            test eax, eax
            je L004c61b7
            push edi
            push esi
            push ebp
            lea ebp, [ebx + 0x24]
            lea esi, [eax + 4]
            mov ecx, 6
            mov edi, ebp
            rep movsd
            mov edi, dword ptr [eax + 0x34]
            test edi, edi
            je L004c610e
    L004c60c8:
            lea ecx, [ebx + 0x30]
            lea edx, [edi + 0x10]
            mov esi, 3
    L004c60d3:
            fld dword ptr [ecx - 0xc]
            fcomp dword ptr [edx - 0xc]
            fnstsw ax
            test ah, 1
            je L004c60e5
            fld dword ptr [ecx - 0xc]
            jmp L004c60e8
    L004c60e5:
            fld dword ptr [edx - 0xc]
    L004c60e8:
            fstp dword ptr [ecx - 0xc]
            fld dword ptr [ecx]
            fcomp dword ptr [edx]
            fnstsw ax
            test ah, 0x41
            jne L004c60fa
            fld dword ptr [ecx]
            jmp L004c60fc
    L004c60fa:
            fld dword ptr [edx]
    L004c60fc:
            fstp dword ptr [ecx]
            add edx, 4
            add ecx, 4
            dec esi
            jne L004c60d3
            mov edi, dword ptr [edi + 0x34]
            test edi, edi
            jne L004c60c8
    L004c610e:
            lea eax, [ebx + 0x3c]
            mov ecx, 6
            mov esi, ebp
            mov edi, eax
            rep movsd
            fld dword ptr [eax]
            fld dword ptr [ebx + 0x48]
            fld st(1)
            fmulp st(2), st(0)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L004c6146
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004c6146:
            fld dword ptr [ebx + 0x40]
            fld dword ptr [ebx + 0x4c]
            fld st(1)
            fmulp st(2), st(0)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L004c6171
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004c6171:
            fld dword ptr [ebx + 0x44]
            fld dword ptr [ebx + 0x50]
            fld st(1)
            fmulp st(2), st(0)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            je L004c619c
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004c619c:
            fadd st(0), st(1)
            pop ebp
            pop esi
            pop edi
            faddp st(2), st(0)
            fstp st(0)
            fld st(0)
            fsqrt
            fxch st(1)
            fstp dword ptr [ebx + 0x140]
            fstp dword ptr [ebx + 0x13c]
    L004c61b7:
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
