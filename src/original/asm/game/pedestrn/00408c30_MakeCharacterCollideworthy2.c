/* Original assembly of MakeCharacterCollideworthy2. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00408c30
int C2_NAKED C2_HOOK_FASTCALL MakeCharacterCollideworthy2(tPed_character_instance* pCharacter, int pArg2, undefined4 pArg3, int pArg4) {
    __asm {
            sub esp, 0x1c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebp, edx
            mov eax, dword ptr [esi + 0x14]
            test al, 1
            je L00408c46
            test ebp, ebp
            je L00408c4e
    L00408c46:
            test al, 2
            je L00408c5d
            test ebp, ebp
            je L00408c5d
    L00408c4e:
            mov eax, 0x17
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 8
    L00408c5d:
            mov al, byte ptr [esi + 4]
            test al, al
            jge L00408caa
            mov eax, dword ptr [esi]
            xor ecx, ecx
            xor edx, edx
            mov edi, dword ptr [eax + 0x28]
            mov cl, byte ptr [edi + 0x2a]
            mov eax, dword ptr [edi + 0x30]
            test ecx, ecx
            jle L00408c84
    L00408c77:
            cmp byte ptr [eax], 0
            je L00408c84
            inc edx
            add eax, 8
            cmp edx, ecx
            jl L00408c77
    L00408c84:
            cmp edx, ecx
            jne L00408c8f
            mov eax, 1
            jmp L00408c96
    L00408c8f:
            mov ecx, esi
            call MakeCharacterRenderable2
    L00408c96:
            cmp eax, 1
            jne L00408caa
            mov eax, 0x15
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 8
    L00408caa:
            mov ecx, dword ptr [esi]
            mov edi, dword ptr [esp + 0x34]
            test ebp, ebp
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x10], edx
            je L00408eb2
            test edi, edi
            jge L00408ce5
            mov ebp, dword ptr [edx + 0x34]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            xor eax, eax
            test ecx, ecx
            jle L00408ced
    L00408cd5:
            cmp byte ptr [ebp], 0
            je L00408ced
            inc eax
            add ebp, 8
            cmp eax, ecx
            jl L00408cd5
            jmp L00408ced
    L00408ce5:
            mov ecx, dword ptr [edx + 0x34]
            mov eax, edi
            lea ebp, [ecx + edi*8]
    L00408ced:
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            cmp eax, ecx
            je L00408eae
            mov dword ptr [esi + 0x14], 2
            mov byte ptr [esi + 5], al
            mov byte ptr [ebp], 1
            mov al, byte ptr [edx + 0x29]
            xor edi, edi
            mov dword ptr [esp + 0x1c], 1
            test al, al
            mov dword ptr [esp + 0x20], edi
            jbe L00408e90
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x18], edi
    L00408d29:
            mov eax, dword ptr [ebp + 4]
            mov eax, dword ptr [eax + edi*4]
            mov ecx, dword ptr [eax + 0x20]
            test ecx, ecx
            je L00408e6c
            mov ecx, dword ptr [eax + 0x19c]
            and ch, 0xfb
            mov dword ptr [eax + 0x19c], ecx
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [ecx + 0x2c]
            mov ecx, dword ptr [esp + 0x34]
            mov ecx, dword ptr [eax + ecx + 0x38]
            test ecx, ecx
            je L00408d6c
            mov edx, 0xdb
            call ClonePhysicsJoint
            mov edx, dword ptr [esp + 0x10]
            jmp L00408d6e
    L00408d6c:
            mov eax, ecx
    L00408d6e:
            mov ecx, dword ptr [ebp + 4]
            mov ecx, dword ptr [ecx + edi*4]
            mov dword ptr [ecx + 0x188], eax
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x29]
            xor eax, eax
            mov edx, ecx
            test edx, edx
            jle L00408db7
            mov ecx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ecx + 0x3c]
            add ecx, 0x28
    L00408d91:
            movsx ebx, byte ptr [ecx]
            cmp ebx, edi
            je L00408da2
            inc eax
            add ecx, 0x34
            cmp eax, edx
            jl L00408d91
            jmp L00408db7
    L00408da2:
            lea eax, [eax + eax*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax + 0x2c]
            lea edx, [ecx + edx*4 + 0x2c]
            mov dword ptr [esp + 0x24], edx
    L00408db7:
            mov edx, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x18]
            movsx eax, byte ptr [esi + 4]
            mov ecx, dword ptr [edx + 0x30]
            mov edx, dword ptr [edx + 0x3c]
            mov eax, dword ptr [ecx + eax*8 + 4]
            cmp byte ptr [edx + ebx + 0x28], 0
            mov eax, dword ptr [eax + edi*4]
            mov ecx, dword ptr [eax + 0x18]
            jl L00408deb
            mov edx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x34]
            mov edx, dword ptr [edx + 0x2c]
            lea edx, [edx + ebx + 0x20]
            jmp L00408ded
    L00408deb:
            xor edx, edx
    L00408ded:
            test ecx, ecx
            je L00408df6
            add ecx, 0x34
            jmp L00408df8
    L00408df6:
            xor ecx, ecx
    L00408df8:
            mov ebx, dword ptr [esp + 0x24]
            push ebx
            push edx
            mov edx, dword ptr [esp + 0x24]
            push edi
            push edx
            mov edx, dword ptr [esp + 0x40]
            push edx
            xor edx, edx
            cmp edi, 1
            setg dl
            inc edx
            push edx
            push 0
            push ecx
            push eax
            mov eax, dword ptr [ebp + 4]
            mov ecx, esi
            mov edx, dword ptr [eax + edi*4]
            call MakeCharacterPhysics
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            je L00408e4d
            mov ecx, dword ptr [ebp + 4]
            mov edx, dword ptr [ecx + edi*4]
            mov eax, dword ptr [edx + 0x188]
            test eax, eax
            je L00408e68
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [eax + 4], ecx
            jmp L00408e68
    L00408e4d:
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [esp + 0x20], 1
            mov eax, dword ptr [edx + edi*4]
            fld dword ptr [eax + 8]
            fmul dword ptr [gMatchFloat_00589394]
            fstp dword ptr [esp + 0x28]
    L00408e68:
            mov edx, dword ptr [esp + 0x10]
    L00408e6c:
            mov ecx, dword ptr [esp + 0x34]
            mov ebx, dword ptr [esp + 0x18]
            add ecx, 0x3c
            inc edi
            mov dword ptr [esp + 0x34], ecx
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x29]
            add ebx, 0x34
            cmp edi, ecx
            mov dword ptr [esp + 0x18], ebx
            jl L00408d29
    L00408e90:
            mov edx, dword ptr [ebp + 4]
            push 1
            push 1
            mov eax, dword ptr [edx]
            push eax
            call PHILSetObjectProperty
            add esp, 0xc
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 8
    L00408eae:
            mov ecx, dword ptr [esp + 0x14]
    L00408eb2:
            test edi, edi
            jge L00408ee4
            mov edi, dword ptr [edx + 0x38]
            xor eax, eax
            mov al, byte ptr [edx + 0x2b]
            xor ebx, ebx
            test eax, eax
            jle L00408ed1
    L00408ec4:
            cmp byte ptr [edi], 0
            je L00408ed1
            inc ebx
            add edi, 8
            cmp ebx, eax
            jl L00408ec4
    L00408ed1:
            cmp ebx, eax
            jne L00408eec
            mov eax, 0x15
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 8
    L00408ee4:
            mov eax, dword ptr [edx + 0x38]
            mov ebx, edi
            lea edi, [eax + edi*8]
    L00408eec:
            mov ebp, dword ptr [esp + 0x30]
            push 0
            push 0
            push 0
            mov edx, dword ptr [edx + 0x30]
            push 1
            push ebp
            lea eax, [ecx + 0x54]
            push 0
            add ecx, 0x34
            push eax
            push ecx
            movsx ecx, byte ptr [esi + 4]
            mov eax, dword ptr [edx + ecx*8 + 4]
            mov edx, dword ptr [edi + 4]
            mov ecx, dword ptr [eax]
            push ecx
            mov ecx, esi
            call MakeCharacterPhysics
            test eax, eax
            jne L00408f2e
            mov eax, 0x15
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 8
    L00408f2e:
            mov dword ptr [esi + 0x14], 1
            mov byte ptr [esi + 5], bl
            mov byte ptr [edi], 1
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L00409019
            mov al, byte ptr [esi + 6]
            test al, al
            jge L00408f7b
            mov edx, dword ptr [esi]
            xor eax, eax
            mov edi, dword ptr [edx + 0x28]
            xor edx, edx
            mov dl, byte ptr [edi + 0x2c]
            mov ecx, dword ptr [edi + 0x34]
            test edx, edx
            jle L00408f6d
    L00408f60:
            cmp byte ptr [ecx], 0
            je L00408f6d
            inc eax
            add ecx, 8
            cmp eax, edx
            jl L00408f60
    L00408f6d:
            cmp eax, edx
            je L00409019
            mov byte ptr [esi + 6], al
            mov byte ptr [ecx], 1
    L00408f7b:
            mov eax, dword ptr [esp + 0x10]
            mov ebx, 1
            cmp byte ptr [eax + 0x29], bl
            jbe L00409019
    L00408f8d:
            mov eax, dword ptr [ebx*4 + gPow2_array]
            mov ecx, dword ptr [esi + 0xc]
            test eax, ecx
            je L00409007
            test dword ptr [esi + 0x10], eax
            jne L00409007
            mov ecx, dword ptr [esi]
            push 0
            movsx edx, byte ptr [esi + 6]
            mov eax, dword ptr [ecx + 0x28]
            push 0
            push 0
            push 1
            mov ecx, dword ptr [eax + 0x34]
            mov eax, dword ptr [eax + 0x30]
            push ebp
            push 3
            lea edi, [ecx + edx*8]
            push 0
            movsx edx, byte ptr [esi + 4]
            mov ecx, dword ptr [eax + edx*8 + 4]
            mov eax, dword ptr [ecx + ebx*4]
            mov ecx, esi
            mov edx, dword ptr [eax + 0x18]
            add edx, 0x34
            push edx
            push eax
            mov eax, dword ptr [edi + 4]
            mov edx, dword ptr [eax + ebx*4]
            call MakeCharacterPhysics
            test eax, eax
            je L00408fed
            mov ecx, dword ptr [edi + 4]
            mov eax, dword ptr [ecx + ebx*4]
            xor ecx, ecx
            jmp L00408ff1
    L00408fed:
            xor ecx, ecx
            xor eax, eax
    L00408ff1:
            cmp eax, ecx
            je L00409007
            mov dword ptr [eax + 0x68], ecx
            mov dword ptr [eax + 0x6c], ecx
            mov dword ptr [eax + 0x70], ecx
            mov dword ptr [eax + 0x74], ecx
            mov dword ptr [eax + 0x78], ecx
            mov dword ptr [eax + 0x7c], ecx
    L00409007:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            inc ebx
            mov dl, byte ptr [eax + 0x29]
            cmp ebx, edx
            jl L00408f8d
    L00409019:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x1c
            ret 8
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
