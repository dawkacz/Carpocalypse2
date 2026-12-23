/* Original assembly of InternalPrepareObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b99e0
void C2_NAKED C2_HOOK_FASTCALL InternalPrepareObject(tPhysics_object* pObject) {
    __asm {
    L004b99e0:
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            fld dword ptr [esi + 4]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x40
            je L004b9a1b
            push 0x3c23d70a
            push 0x3c23d70a
            lea eax, [esi + 8]
            push 0x3c23d70a
            push eax
            mov dword ptr [esi + 4], 0x3c23d70a
            call BrVector3SetFloat
            add esp, 0x10
    L004b9a1b:
            mov edi, dword ptr [esi + 0x19c]
            mov cl, byte ptr [esi + 0xec]
            and edi, 0xffffedff
            lea ebp, [esi + 0x8c]
            mov dword ptr [esi + 0x19c], edi
            lea edi, [esi + 0x68]
            push ebp
            lea edx, [esi + 0x1a8]
            mov byte ptr [esi + 0x1de], 0
            xor ebx, ebx
            push edi
            mov byte ptr [esi + 0x1dd], 0
            push edx
            mov byte ptr [esi + 0x1dc], 0
            mov dword ptr [esi + 0x1e4], ebx
            mov dword ptr [esi + 0x21c], 0x3f800000
            mov dword ptr [esi + 0x1d8], esi
            mov dword ptr [esi + 0x218], ebx
            mov byte ptr [esi + 0x1e0], cl
            call BrMatrix34TApplyV
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esi + 0x6c]
            mov edx, dword ptr [esi + 0x70]
            mov edi, dword ptr [esi + 0x228]
            mov dword ptr [esi + 0x1b4], eax
            mov eax, dword ptr [esi + 0x74]
            mov dword ptr [esi + 0x1b8], ecx
            mov ecx, dword ptr [esi + 0x78]
            mov dword ptr [esi + 0x1bc], edx
            mov edx, dword ptr [esi + 0x7c]
            add esp, 0xc
            cmp edi, ebx
            mov dword ptr [esi + 0x1cc], eax
            mov dword ptr [esi + 0x1d0], ecx
            mov dword ptr [esi + 0x1d4], edx
            je L004b9ad1
            mov al, byte ptr [edi + 0xec]
            mov byte ptr [esi + 0xec], al
    L004b9ad1:
            mov cl, byte ptr [esi + 0xec]
            test cl, cl
            jne L004b9b29
            mov al, byte ptr [esi + 0x1df]
            test al, al
            je L004b9b29
            fld dword ptr [esi + 0x21c]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fxch st(3)
            fmul dword ptr [gMatchFloat_0058a778]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a778]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a778]
            fxch st(3)
            fmul dword ptr [gMatchFloat_0058a778]
            fxch st(1)
            fstp dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esi + 0xc]
            fxch st(1)
            fstp dword ptr [esi + 0x10]
            fstp dword ptr [esi + 0x21c]
    L004b9b29:
            mov eax, dword ptr [esi + 0xf0]
            xor edx, edx
            cmp eax, 2
            setne dl
            test dl, cl
            je L004b9b82
            mov eax, dword ptr [esi]
            push ebp
            add eax, 0x2c
            push eax
            call BrMatrix34Copy
            mov edi, dword ptr [esi + 0x224]
            add esp, 8
            cmp edi, ebx
            je L004b9b65
    L004b9b54:
            mov ecx, edi
            call L004b99e0
            mov edi, dword ptr [edi + 0x220]
            cmp edi, ebx
            jne L004b9b54
    L004b9b65:
            cmp dword ptr [esi + 0x228], ebx
            jne L004b9cd0
            xor edx, edx
            mov ecx, esi
            call MergeBoundsIntoParent
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004b9b82:
            cmp eax, 2
            jne L004b9c70
            mov eax, dword ptr [esi]
            mov dword ptr [esi + 0x230], edi
            lea ebx, [esi + 0xb0]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esi + 0xb4]
            fxch st(1)
            _emit 0xd8
        _emit 0x23
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esi + 0xb8]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fmul st(0), st(2)
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gDOUBLE_0058a780]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004b9bfe
            mov ecx, offset gMatchFloat_0065d01c
            call PhysicsWarning
            mov ecx, dword ptr [esi]
            add ecx, 0x2c
            push ecx
            push ebp
            call BrMatrix34Copy
            add esp, 8
    L004b9bfe:
            mov ebp, dword ptr [esi]
            mov dword ptr [esp + 0x10], 3
            add ebp, 0x50
    L004b9c0b:
            xor ecx, ecx
            mov edi, ebp
            mov edx, ebx
    L004b9c11:
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x1f
            fnstsw ax
            test ah, 0x40
            je L004b9c3d
            inc ecx
            add edx, 4
            add edi, 4
            cmp ecx, 3
            jl L004b9c11
            mov eax, dword ptr [esp + 0x10]
            sub ebp, 0xc
            dec eax
            sub ebx, 0xc
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jge L004b9c0b
            jmp L004b9c44
    L004b9c3d:
            mov byte ptr [esi + 0xec], 0
    L004b9c44:
            mov edi, dword ptr [esi + 0x224]
            test edi, edi
            je L004b9cc7
    L004b9c4e:
            mov ecx, edi
            call L004b99e0
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004b9c4e
            xor edx, edx
            mov ecx, esi
            call MergeBoundsIntoParent
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004b9c70:
            cmp eax, 1
            je L004b9c83
            mov edx, dword ptr [esi]
            push ebp
            add edx, 0x2c
            push edx
            call BrMatrix34LPNormalise
            jmp L004b9c95
    L004b9c83:
            mov eax, dword ptr [esi]
            lea ecx, [esi + 0xbc]
            add eax, 0x2c
            push eax
            push ecx
            call BrMatrix34Copy
    L004b9c95:
            mov edi, dword ptr [esi + 0x224]
            add esp, 8
            cmp edi, ebx
            je L004b9cb3
    L004b9ca2:
            mov ecx, edi
            call L004b99e0
            mov edi, dword ptr [edi + 0x220]
            cmp edi, ebx
            jne L004b9ca2
    L004b9cb3:
            cmp dword ptr [esi + 0x228], ebx
            jne L004b9cd0
            push 0x3d23d70a
            mov ecx, esi
            call MoveJointedObject
    L004b9cc7:
            xor edx, edx
            mov ecx, esi
            call MergeBoundsIntoParent
    L004b9cd0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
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
