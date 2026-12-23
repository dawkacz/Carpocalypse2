/* Original assembly of FullyDetachSnappedBits. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00431310
int C2_NAKED C2_HOOK_FASTCALL FullyDetachSnappedBits(tCollision_contact* pContacts, float* pImpulses, int pCount) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            mov ebp, ecx
            xor ebx, ebx
            mov ecx, dword ptr [esp + 0x20]
            push esi
            test ecx, ecx
            push edi
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x20], ebp
            jle L004314a1
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [gNet_mode]
            add ebp, 4
    L0043133c:
            cmp dword ptr [ebp + 0x58], 0xb
            jne L0043143d
            mov esi, dword ptr [ebp]
            test esi, esi
            je L0043143d
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L0043143d
            cmp byte ptr [esi + 0x238], 1
            jne L0043143d
            mov eax, dword ptr [esi + 0x228]
            test eax, eax
            je L0043143d
            mov edi, dword ptr [eax + 0x23c]
            test edi, edi
            je L0043143d
            cmp byte ptr [eax + 0x238], 1
            jne L0043143d
            test edi, edi
            je L0043143d
            cmp dword ptr [edi + 0xc], 5
            jle L0043143d
            mov eax, dword ptr [edi + 0x1b4]
            test eax, eax
            jne L0043143d
            mov eax, dword ptr [esi]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L0043143d
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L0043143d
            mov eax, dword ptr [eax + 0x30]
            test eax, eax
            je L0043143d
            cmp byte ptr [eax + 0x20], 0
            je L0043143d
            fld dword ptr [esi + 4]
            mov eax, dword ptr [esp + 0x10]
            fmul dword ptr [gTorque_to_snap_per_tonne]
            fld dword ptr [eax]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            jne L0043143d
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [ebp + 0x30]
            fld dword ptr [eax + 0x40]
            fld dword ptr [ebp + 0x28]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ebp + 0x2c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x3c]
            faddp st(1), st(0)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L0043143d
            test edx, edx
            je L00431460
            cmp edx, 2
            jne L0043143d
            mov edx, esi
            mov ecx, edi
            call SendFullyDetachBit
            mov edx, dword ptr [gNet_mode]
            mov ecx, dword ptr [esp + 0x28]
    L0043143d:
            mov edi, dword ptr [esp + 0x10]
            inc ebx
            add edi, 4
            add ebp, 0x60
            cmp ebx, ecx
            mov dword ptr [esp + 0x10], edi
            jl L0043133c
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
    L00431460:
            mov edx, dword ptr [esp + 0x14]
            lea eax, [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push 1
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x28], ebx
            call ScaleCollisionImpulses
            mov edx, esi
            mov ecx, edi
            call FullyDetachBit
            mov ecx, dword ptr [edi + 0x18d4]
            call MungeDetachLists
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
    L004314a1:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x14
            ret 4
            nop
            nop
            nop
    }
}
