/* Original assembly of CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004518e0
int C2_NAKED C2_HOOK_FASTCALL CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing(tDrone_spec* pDrone) {
    __asm {
            sub esp, 0x24
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [ebx + 0x34]
            add ecx, 0x3e8
            cmp eax, ecx
            jbe L00451bbb
            mov edx, dword ptr [ebx + 0xec]
            push edi
            push esi
            mov dword ptr [ebx + 0x34], eax
            push ebp
            lea eax, [esp + 0x1c]
            push edx
            push eax
            lea ebp, [ebx + 0xf8]
            call BrActorToBounds
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gMatchFloat_00589e48]
            mov al, byte ptr [ebx + 0x46]
            add esp, 8
            test al, al
            fstp dword ptr [esp + 0x20]
            je L00451936
            mov edx, dword ptr [ebp + 0x20]
            jmp L0045193a
    L00451936:
            mov edx, dword ptr [esp + 0x18]
    L0045193a:
            mov ecx, 0x136
            xor eax, eax
            mov edi, ebp
            rep stosd
            mov al, byte ptr [ebx + 0x46]
            test al, al
            je L00451953
            mov dword ptr [ebp + 0x20], edx
            xor edi, edi
            jmp L0045198b
    L00451953:
            mov ecx, 0x8b
            call AllocateBoxCollisionShape
            lea edi, [eax + 4]
            mov ecx, 6
            lea esi, [esp + 0x1c]
            mov dword ptr [ebp + 0x20], eax
            rep movsd
            mov edi, dword ptr [ebp + 0x20]
            mov ecx, 6
            add edi, 0x1c
            lea esi, [esp + 0x1c]
            rep movsd
            mov ecx, dword ptr [ebp + 0x20]
            xor edi, edi
            mov dword ptr [ecx + 0x34], edi
            mov byte ptr [ebx + 0x46], 1
    L0045198b:
            mov byte ptr [ebp + 0x238], 0x10
            mov dword ptr [ebp + 0x23c], ebx
            mov edx, dword ptr [ebx + 0xec]
            lea esi, [ebp + 0x8c]
            mov dword ptr [ebp], edx
            mov eax, dword ptr [ebx + 4]
            mov ecx, dword ptr [eax + 0x14]
            mov dword ptr [ebp + 0x14], edi
            mov dword ptr [ebp + 4], ecx
            mov dword ptr [ebp + 0x18], 0x3db851ec
            mov dword ptr [ebp + 0x1c], edi
            mov dword ptr [ebp + 0x54], edi
            mov dword ptr [ebp + 0x58], 0xbd6d7304
            mov dword ptr [ebp + 0x5c], edi
            mov edx, dword ptr [ebx + 0xec]
            add edx, 0x2c
            push edx
            push esi
            call BrMatrix34Copy
            mov eax, dword ptr [gFace_num__car]
            mov ecx, dword ptr [ebp + 0x20]
            add eax, -2
            add esp, 8
            mov word ptr [ebp + 0x178], ax
            mov dword ptr [ebp + 0x1a0], 0x100000
            call FillInShape
            mov ecx, ebp
            call UpdateCollisionObject
            lea edx, [ebp + 0x24]
            lea ecx, [ebp + 0xf4]
            push esi
            call GetNewBoundingBox
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(2)
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [ebp + 4]
            fld st(2)
            fld st(4)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(5)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(3)
            fadd dword ptr [esp + 0x18]
            fxch st(3)
            fadd dword ptr [esp + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589e4c]
            fxch st(1)
            fmul dword ptr [ebp + 4]
            fxch st(1)
            fstp dword ptr [ebp + 0x10]
            fmul dword ptr [gMatchFloat_00589e4c]
            fstp dword ptr [ebp + 0xc]
            fmul dword ptr [ebp + 4]
            fmul dword ptr [gMatchFloat_00589e4c]
            fstp dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 4]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x34]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589e50]
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [ebp + 0x14]
            mov edx, dword ptr [ebx + 4]
            fld dword ptr [edx + 0x38]
            fmul st(0), st(3)
            fmul qword ptr [gMatchDouble_00589e50]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ebp + 0x18]
            mov eax, dword ptr [ebx + 4]
            fld dword ptr [eax + 0x30]
            fmul st(0), st(3)
            fmul qword ptr [gMatchDouble_00589e50]
            fsubp st(1), st(0)
            fstp dword ptr [ebp + 0x1c]
            mov ecx, dword ptr [ebx + 4]
            fxch st(1)
            fstp st(0)
            cmp dword ptr [ecx + 0x10], 2
            fstp st(0)
            jne L00451b03
            mov dword ptr [ebp + 0x60], 0xbf400000
    L00451b03:
            mov eax, dword ptr [ebp + 0x19c]
            mov byte ptr [ebp + 0xec], 1
            or al, 0x40
            mov byte ptr [ebp + 0xed], 1
            mov dword ptr [ebp + 0x19c], eax
            mov edx, dword ptr [ebx + 4]
            push edi
            push edi
            mov eax, dword ptr [edx + 0x2c]
            lea ecx, [ebp + 0x68]
            shr eax, 3
            and al, 1
            push edi
            push ecx
            mov byte ptr [ebp + 0x4d4], al
            call BrVector3SetFloat
            add esp, 0x10
            lea edx, [ebp + 0x74]
            push edi
            push edi
            push edi
            push edx
            call BrVector3SetFloat
            add esp, 0x10
            lea eax, [ebp + 0x1c0]
            push edi
            push edi
            push edi
            push eax
            call BrVector3SetFloat
            add esp, 0x10
            lea ecx, [ebp + 0x1a8]
            push edi
            push edi
            push edi
            push ecx
            call BrVector3SetFloat
            mov esi, dword ptr [gList_collision_infos]
            add esp, 0x10
            cmp esi, edi
            je L00451bae
    L00451b7c:
            cmp ebp, esi
            je L00451b8d
            mov edx, esi
            mov ecx, ebp
            call TestObjectOverlap
            test eax, eax
            jne L00451ba4
    L00451b8d:
            mov esi, dword ptr [esi + 0x220]
            cmp esi, edi
            jne L00451b7c
            pop ebp
            pop esi
            mov eax, 1
            pop edi
            pop ebx
            add esp, 0x24
            ret
    L00451ba4:
            pop ebp
            pop esi
            xor eax, eax
            pop edi
            pop ebx
            add esp, 0x24
            ret
    L00451bae:
            pop ebp
            pop esi
            mov eax, 1
            pop edi
            pop ebx
            add esp, 0x24
            ret
    L00451bbb:
            xor eax, eax
            pop ebx
            add esp, 0x24
            ret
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
            nop
            nop
            nop
            nop
    }
}
