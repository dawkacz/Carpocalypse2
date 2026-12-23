/* Original assembly of MungeBoxObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004da290
C2_NAKED tPhysics_object* C2_HOOK_FAKE_THISCALL MungeBoxObject(br_model* pModel, undefined4 pArg2, float pMass) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            push 0xf6
            push 0x4d8
            mov ebp, ecx
            call BrMemAllocate
            add esp, 8
            mov ecx, 0xf7
            mov ebx, eax
            call AllocateBoxCollisionShape
            lea esi, [ebp + 0x34]
            lea edi, [eax + 4]
            mov ecx, 6
            mov dword ptr [ebx + 0x20], eax
            rep movsd
            mov ecx, dword ptr [ebx + 0x20]
            call FillInShape
            mov al, byte ptr [gCollision_info_uid_counter]
            mov ecx, ebx
            mov byte ptr [ebx + 0x190], al
            mov edx, dword ptr [gCollision_info_uid_counter]
            inc edx
            mov dword ptr [gCollision_info_uid_counter], edx
            call UpdateCollisionObject
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [ebx + 4], ecx
            fld dword ptr [ebp + 0x48]
            fld dword ptr [ebp + 0x44]
            fsub dword ptr [ebp + 0x38]
            fxch st(1)
            fsub dword ptr [ebp + 0x3c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058ac00]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058ac00]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fmul dword ptr [esp + 0x18]
            fmul dword ptr [gFLOAT_0058ac04]
            fstp dword ptr [ebx + 8]
            fstp st(0)
            fld dword ptr [ebp + 0x48]
            fld dword ptr [ebp + 0x40]
            fsub dword ptr [ebp + 0x34]
            fxch st(1)
            fsub dword ptr [ebp + 0x3c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058ac00]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058ac00]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fmul dword ptr [esp + 0x18]
            push 0
            push 0xbd6d7304
            fmul dword ptr [gFLOAT_0058ac04]
            lea edx, [ebx + 0x54]
            push 0
            push edx
            fstp dword ptr [ebx + 0xc]
            fstp st(0)
            fld dword ptr [ebp + 0x40]
            fsub dword ptr [ebp + 0x34]
            fmul dword ptr [gFLOAT_0058ac00]
            fld dword ptr [ebp + 0x44]
            fsub dword ptr [ebp + 0x38]
            fmul dword ptr [gFLOAT_0058ac00]
            fld st(1)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fmul dword ptr [esp + 0x28]
            fmul dword ptr [gFLOAT_0058ac04]
            fstp dword ptr [ebx + 0x10]
            fstp st(0)
            fstp st(0)
            call BrVector3SetFloat
            add esp, 0x10
            push 0
            push 1
            call BrActorAllocate
            add esp, 8
            mov dword ptr [ebx], eax
            lea ecx, [ebx + 0x8c]
            add eax, 0x2c
            push ecx
            push eax
            call BrMatrix34Copy
            mov edx, dword ptr [ebx]
            add esp, 8
            mov dword ptr [edx + 0x18], ebp
            mov eax, dword ptr [gFace_num__car]
            add eax, -2
            pop edi
            mov word ptr [ebx + 0x178], ax
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            pop ecx
            ret 4
            nop
            nop
            nop
            nop
    }
}
