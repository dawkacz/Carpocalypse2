/* Original assembly of MoveJointedObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b7510
void C2_NAKED C2_HOOK_FAKE_THISCALL MoveJointedObject(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time) {
    __asm {
            sub esp, 0x3c8
            xor edx, edx
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            call FUN_004b9650
            mov esi, eax
            test esi, esi
            je L004b771d
            lea eax, [esi + 0xc]
            imul eax, esi
            lea ebx, [eax*8 + 0x1c]
            mov ecx, ebx
            call GetPhysicsScratchPointer
            mov ecx, ebx
            mov edi, eax
            call IncreasePhysicsScratchPointer
            mov edx, esi
            lea ecx, [esi + esi*2]
            imul edx, esi
            lea eax, [edi + 0x1c]
            mov dword ptr [edi], esi
            shl ecx, 5
            add ecx, eax
            mov esi, eax
            mov dword ptr [edi + 0x14], ecx
            mov dword ptr [edi + 4], eax
            lea ecx, [ecx + edx*4]
            mov edx, esi
            mov dword ptr [edi + 0x18], ecx
            mov ecx, ebp
            call FUN_004b8350
            mov ebx, eax
            mov dword ptr [ebp + 0x218], edi
            test ebx, ebx
            jle L004b7590
            lea eax, [esp + 0x18]
            mov ecx, ebx
    L004b7585:
            mov dword ptr [eax], esi
            add esi, 0x60
            add eax, 4
            dec ecx
            jne L004b7585
    L004b7590:
            mov ecx, dword ptr [edi + 0x18]
            lea edx, [esp + 0x18]
            push ebx
            push edx
            mov edx, ebx
            call FUN_004bf490
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0xb8]
            push ebx
            call FUN_004b77b0
            mov edx, dword ptr [edi + 0x14]
            lea eax, [esp + 0x248]
            push ebx
            lea ecx, [esp + 0xbc]
            push eax
            push ecx
            mov ecx, dword ptr [edi + 0x18]
            call FUN_004c53b0
            fld dword ptr [esp + 0x3dc]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x40
            jne L004b7799
            test ebp, ebp
            mov esi, ebp
            mov dword ptr [esp + 0x14], 0
            je L004b7659
    L004b75f3:
            fld dword ptr [gFLOAT_0058a768]
            lea eax, [esi + 8]
            mov ecx, 3
    L004b7601:
            fld dword ptr [eax + 0x60]
            fld dword ptr [eax + 0x6c]
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esi + 4]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add eax, 4
            dec ecx
            faddp st(2), st(0)
            fstp st(0)
            jne L004b7601
            fstp dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x224]
            call PhysicsObjectsWeightedSquareSum
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x14]
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x14]
            jne L004b75f3
    L004b7659:
            xor esi, esi
            test ebx, ebx
            jle L004b7675
    L004b765f:
            mov edx, dword ptr [esp + esi*4 + 0x248]
            mov ecx, dword ptr [esp + esi*4 + 0x18]
            push edx
            call FUN_004b7960
            inc esi
            cmp esi, ebx
            jl L004b765f
    L004b7675:
            test ebp, ebp
            mov esi, ebp
            mov dword ptr [esp + 0x10], 0
            je L004b76e9
    L004b7683:
            fld dword ptr [gFLOAT_0058a768]
            lea eax, [esi + 8]
            mov ecx, 3
    L004b7691:
            fld dword ptr [eax + 0x60]
            fld dword ptr [eax + 0x6c]
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esi + 4]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add eax, 4
            dec ecx
            faddp st(2), st(0)
            fstp st(0)
            jne L004b7691
            fstp dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0x224]
            call PhysicsObjectsWeightedSquareSum
            fld dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x10]
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x10]
            jne L004b7683
    L004b76e9:
            fld dword ptr [esp + 0x3dc]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x41
            jne L004b7799
            mov eax, dword ptr [esp + 0x3dc]
            mov ecx, ebp
            push eax
            call FUN_004b8ee0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c8
            ret 4
    L004b771d:
            mov eax, dword ptr [ebp + 0x224]
            test eax, eax
            je L004b7743
            mov ecx, dword ptr [esp + 0x3dc]
            push ecx
            mov ecx, ebp
            call FUN_004b8ee0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c8
            ret 4
    L004b7743:
            fld dword ptr [ebp + 0x68]
            mov eax, dword ptr [ebp]
            mov edx, dword ptr [esp + 0x3dc]
            fmul dword ptr [esp + 0x3dc]
            fld dword ptr [ebp + 0x6c]
            fxch st(1)
            fadd dword ptr [eax + 0x50]
            fld dword ptr [ebp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x3dc]
            fxch st(1)
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [ebp]
            push edx
            fxch st(1)
            fxch st(1)
            fadd dword ptr [eax + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x3e0]
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [ebp]
            mov ecx, ebp
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            call RotateObject
    L004b7799:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c8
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
    }
}
