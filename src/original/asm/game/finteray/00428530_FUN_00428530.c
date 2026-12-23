/* Original assembly of FUN_00428530. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00428530
int C2_NAKED C2_HOOK_FASTCALL FUN_00428530(tPhysics_object* pObject1, tPhysics_object* pObject2, tPhysics_shape* pCorner_shape, tPhysics_shape* pShape, const br_vector3* pVertices, int pEdge_count, tCollision_contact* pRecords, int pRecord_count, undefined4 pArg9, tU8* pEdge_visibility) {
    __asm {
            mov eax, dword ptr [esp + 8]
            sub esp, 0x44
            mov eax, dword ptr [eax]
            push ebp
            push esi
            sub eax, 2
            mov esi, edx
            mov ebp, ecx
            je L00428791
            mov eax, dword ptr [esp + 0x5c]
            push edi
            xor edi, edi
            test eax, eax
            jle L00428784
            mov ecx, dword ptr [esp + 0x5c]
            push ebx
            mov dword ptr [esp + 0x14], ecx
    L00428560:
            mov edx, dword ptr [esp + 0x74]
            cmp byte ptr [edi + edx], 0
            jne L0042876b
            lea eax, [esp + 0x60]
            lea edx, [esp + 0x30]
            push eax
            push edx
            mov edx, dword ptr [esp + 0x64]
            lea eax, [esp + 0x44]
            push eax
            push edx
            lea edx, [ecx + 0xc]
            call ShapeRayCastWithSphere
            mov ebx, eax
            test ebx, ebx
            je L0042876b
            cmp ebx, -1
            jne L004285c7
            mov eax, dword ptr [esp + 0x74]
            mov byte ptr [edi + eax], 0xff
            mov edx, dword ptr [ebp + 0x19c]
            mov eax, 0x200
            or edx, eax
            mov dword ptr [ebp + 0x19c], edx
            mov ecx, dword ptr [esi + 0x19c]
            or ecx, eax
            mov dword ptr [esi + 0x19c], ecx
            jmp L0042876b
    L004285c7:
            mov edx, dword ptr [esp + 0x58]
            push edi
            lea ecx, [esp + 0x4c]
            call GetShapePoint
            test bl, 0x40
            je L0042861d
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            add ecx, 0x2c
            lea eax, [esp + 0x18]
            push ecx
            push edx
            push eax
            mov dword ptr [esp + 0x6c], 0x3f866666
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x24]
            fchs
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fchs
            fstp dword ptr [esp + 0x2c]
            add esp, 0xc
            jmp L0042873b
    L0042861d:
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            add ecx, 0x2c
            lea eax, [esp + 0x18]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ecx, [esi + 0x8c]
            lea edx, [esp + 0x30]
            lea eax, [esp + 0x24]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(5)
            fchs
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fchs
            fxch st(2)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x2c]
            fxch st(5)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fxch st(4)
            fmul st(0), st(2)
            fxch st(4)
            fadd dword ptr [esp + 0x30]
            fxch st(1)
            fadd dword ptr [esp + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            add esp, 0xc
            fstp st(1)
            fld st(0)
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            fld st(4)
            fmul st(0), st(5)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fxch st(1)
            fxch st(3)
            fxch st(1)
            fnstsw ax
            test ah, 0x41
            jne L0042871b
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L0042873b
    L0042871b:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L0042873b:
            mov ecx, dword ptr [esp + 0x6c]
            push 0
            push 0
            push 5
            push esi
            push ebp
            lea edx, [esp + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x78]
            lea eax, [esp + 0x54]
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x8c]
            lea edx, [esp + 0x6c]
            call AddObjectObjectForce
            mov dword ptr [esp + 0x6c], eax
    L0042876b:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x64]
            inc edi
            add ecx, 0x18
            cmp edi, eax
            mov dword ptr [esp + 0x14], ecx
            jl L00428560
            pop ebx
    L00428784:
            mov eax, dword ptr [esp + 0x68]
            pop edi
            pop esi
            pop ebp
            add esp, 0x44
            ret 0x20
    L00428791:
            mov eax, dword ptr [esp + 0x64]
            pop esi
            pop ebp
            add esp, 0x44
            ret 0x20
            nop
            nop
            nop
    }
}
