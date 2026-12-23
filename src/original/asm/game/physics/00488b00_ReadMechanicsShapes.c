/* Original assembly of ReadMechanicsShapes. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00488b00
void C2_NAKED C2_HOOK_FASTCALL ReadMechanicsShapes(tPhysics_shape** pShape, FILE* pF) {
    __asm {
            sub esp, 0x454
            push ebp
            mov ebp, edx
            mov dword ptr [esp + 0xc], ecx
            mov ecx, ebp
            call GetAnInt
            test eax, eax
            jle L00488dbd
            push edi
            push esi
            mov esi, dword ptr [esp + 0x10]
            push ebx
            mov dword ptr [esp + 0x10], eax
    L00488b27:
            lea edx, [esp + 0x64]
            mov ecx, ebp
            call GetAString
            mov edx, offset gMatchString_0058f86c
            lea ecx, [esp + 0x64]
            call DRStricmp
            test eax, eax
            jne L00488ba9
            mov ecx, 0xf7
            call AllocateBoxCollisionShape
            mov esi, eax
            lea eax, [esp + 0x24]
            lea ecx, [esp + 0x58]
            push eax
            push ecx
            lea edx, [esp + 0x5c]
            mov ecx, ebp
            call GetThreeFloats
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esi + 4], edx
            mov dword ptr [esi + 8], eax
            lea edx, [esp + 0x4c]
            lea eax, [esp + 0x2c]
            mov dword ptr [esi + 0xc], ecx
            push edx
            push eax
            lea edx, [esp + 0x68]
            mov ecx, ebp
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0x60]
            mov edx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esi + 0x10], ecx
            mov dword ptr [esi + 0x14], edx
            mov dword ptr [esi + 0x18], eax
            jmp L00488d97
    L00488ba9:
            mov edx, offset gMatchString_00657bb4
            lea ecx, [esp + 0x64]
            call DRStricmp
            test eax, eax
            jne L00488c39
            mov ecx, ebp
            call GetAnInt
            mov ebx, eax
            cmp ebx, 0x20
            jle L00488be5
            push ebx
            lea ecx, [esp + 0x68]
            push offset gMatchFloat_00657b7c
            push ecx
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x64]
            call PDFatalError
    L00488be5:
            mov edx, 0xf7
            mov ecx, ebx
            call AllocateShapePolyhedron
            mov esi, eax
            test ebx, ebx
            mov eax, dword ptr [esi + 0x44]
            mov dword ptr [esi + 0x38], ebx
            jle L00488d97
            lea edi, [eax + 8]
    L00488c04:
            lea edx, [esp + 0x3c]
            lea eax, [esp + 0x5c]
            push edx
            push eax
            lea edx, [esp + 0x3c]
            mov ecx, ebp
            call GetThreeFloats
            add edi, 0xc
            dec ebx
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x3c]
            mov dword ptr [edi - 0x14], ecx
            mov dword ptr [edi - 0x10], edx
            mov dword ptr [edi - 0xc], eax
            jne L00488c04
            jmp L00488d97
    L00488c39:
            mov edx, offset gMatchString_00657b74
            lea ecx, [esp + 0x64]
            call DRStricmp
            test eax, eax
            jne L00488c90
            mov ecx, 0xf7
            call AllocateShapeSphere
            mov ecx, ebp
            mov esi, eax
            call GetAScalar
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x44]
            push ecx
            push edx
            fstp dword ptr [esi + 0x38]
            lea edx, [esp + 0x24]
            mov ecx, ebp
            call GetThreeFloats
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x40], ecx
            mov dword ptr [esi + 0x44], edx
            jmp L00488d97
    L00488c90:
            mov edx, offset gMatchString_00657b6c
            lea ecx, [esp + 0x64]
            call DRStricmp
            test eax, eax
            jne L00488d8a
            mov ecx, ebp
            call GetAnInt
            mov edi, eax
            cmp edi, 0x40
            jle L00488cc3
            push offset gMatchFloat_00657b44
            push 0x5d
            call FatalError
            add esp, 8
    L00488cc3:
            test edi, edi
            jle L00488d00
            lea esi, [esp + 0x168]
            mov ebx, edi
    L00488cd0:
            lea eax, [esp + 0x38]
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            lea edx, [esp + 0x30]
            mov ecx, ebp
            call GetThreeFloats
            add esi, 0xc
            dec ebx
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x38]
            mov dword ptr [esi - 0x10], edx
            mov dword ptr [esi - 0xc], eax
            mov dword ptr [esi - 8], ecx
            jne L00488cd0
    L00488d00:
            mov ecx, ebp
            call GetAnInt
            mov ebx, eax
            mov ecx, edi
            push 0xf7
            mov edx, ebx
            mov dword ptr [esp + 0x4c], ebx
            call AllocateWireFrameCollisionShape
            mov esi, eax
            test edi, edi
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [esp + 0x40], eax
            jle L00488d5d
            mov ebx, dword ptr [esp + 0x40]
            lea edx, [esp + 0x164]
            add eax, 8
            lea ecx, [esp + 0x168]
            sub edx, ebx
    L00488d3f:
            mov ebx, dword ptr [ecx - 4]
            add ecx, 0xc
            mov dword ptr [eax - 8], ebx
            mov ebx, dword ptr [ecx - 0xc]
            mov dword ptr [eax - 4], ebx
            mov ebx, dword ptr [edx + eax]
            mov dword ptr [eax], ebx
            add eax, 0xc
            dec edi
            jne L00488d3f
            mov ebx, dword ptr [esp + 0x48]
    L00488d5d:
            mov edi, dword ptr [esi + 0x44]
            test ebx, ebx
            jle L00488d97
    L00488d64:
            lea edx, [esp + 0x14]
            mov ecx, ebp
            push edx
            lea edx, [esp + 0x54]
            call GetPairOfInts
            add edi, 2
            dec ebx
            mov al, byte ptr [esp + 0x50]
            mov byte ptr [edi - 2], al
            mov cl, byte ptr [esp + 0x14]
            mov byte ptr [edi - 1], cl
            jne L00488d64
            jmp L00488d97
    L00488d8a:
            push 0xad
            call FatalError
            add esp, 4
    L00488d97:
            mov ecx, esi
            call FillInShape
            mov edx, dword ptr [esp + 0x18]
            lea eax, [esi + 0x34]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x10]
            dec eax
            mov dword ptr [edx], esi
            mov dword ptr [esp + 0x10], eax
            jne L00488b27
            pop ebx
            pop esi
            pop edi
    L00488dbd:
            pop ebp
            add esp, 0x454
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
    }
}
