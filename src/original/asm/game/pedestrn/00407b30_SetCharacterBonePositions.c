/* Original assembly of SetCharacterBonePositions. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00407b30
void C2_NAKED C2_HOOK_FASTCALL SetCharacterBonePositions(tPed_character_instance* pPed, undefined4 pArg2, undefined4 pArg3) {
    __asm {
            sub esp, 0x4c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x10], edx
            mov cl, byte ptr [esi + 7]
            test cl, cl
            jl L00407e62
            mov eax, dword ptr [esi + 0x14]
            test al, 4
            je L00407b61
            test al, 2
            je L00407b61
            mov eax, dword ptr [esi + 0xe8]
            test eax, eax
            je L00407e62
    L00407b61:
            mov dl, byte ptr [esi + 9]
            mov eax, dword ptr [esi + 0xbc]
            xor ebp, ebp
            and dl, 0xfe
            cmp eax, ebp
            mov byte ptr [esi + 9], dl
            je L00407b89
            xor edx, edx
            mov ecx, esi
            call MorphCharacterBonePositions
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 4
    L00407b89:
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x14], eax
            mov edx, dword ptr [eax + 0x28]
            mov al, byte ptr [esi + 4]
            test al, al
            mov dword ptr [esp + 0x2c], edx
            jl L00407bac
            mov edi, dword ptr [edx + 0x30]
            movsx eax, al
            lea eax, [edi + eax*8]
            mov dword ptr [esp + 0x28], eax
            jmp L00407bb0
    L00407bac:
            mov dword ptr [esp + 0x28], ebp
    L00407bb0:
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [esp + 0x30], ebp
            movsx ecx, cl
            mov ecx, dword ptr [eax + ecx*8 + 4]
            movsx eax, word ptr [esi + 0x1c]
            mov ecx, dword ptr [ecx + 0x4c]
            lea edi, [eax + eax*2]
            lea eax, [eax + edi*4]
            lea ebx, [ecx + eax*4]
            mov al, byte ptr [edx + 0x29]
            test al, al
            mov dword ptr [esp + 0x34], ebx
            jbe L00407e62
            mov dword ptr [esp + 0x24], ebp
            mov dword ptr [esp + 0x20], ebp
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x18], ebp
    L00407bed:
            mov eax, dword ptr [edx + 0x3c]
            mov ecx, dword ptr [esp + 0x18]
            movsx ecx, byte ptr [ecx + eax + 0x28]
            test ecx, ecx
            jl L00407cbf
            mov eax, dword ptr [esi + 0xc]
            lea edi, [ebp*4]
            test dword ptr [edi + gPow2_array], eax
            jne L00407e24
            lea edx, [ecx*4]
            test dword ptr [edx + gPow2_array], eax
            jne L00407e20
            mov eax, dword ptr [esp + 0x10]
            cmp eax, 1
            je L00407e1c
            cmp eax, 2
            je L00407e1c
            mov ebp, dword ptr [esp + 0x28]
            test ebp, ebp
            je L00407e1c
            mov eax, dword ptr [esi + 0xe8]
            test eax, eax
            je L00407c60
            lea ecx, [ecx + ecx*2]
            shl ecx, 4
            add ecx, eax
            jmp L00407c69
    L00407c60:
            mov ecx, dword ptr [ebp + 4]
            mov ecx, dword ptr [ecx + edx]
            add ecx, 0x2c
    L00407c69:
            test eax, eax
            je L00407c76
            mov edx, dword ptr [esp + 0x1c]
            lea ebp, [edx + eax]
            jmp L00407c7f
    L00407c76:
            mov eax, dword ptr [ebp + 4]
            mov ebp, dword ptr [eax + edi]
            add ebp, 0x2c
    L00407c7f:
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [edx + 0x2c]
            mov edx, dword ptr [esp + 0x20]
            lea edi, [eax + edx]
            mov eax, dword ptr [ebx + 0x30]
            mov edx, dword ptr [esp + 0x24]
            add eax, edx
            lea edx, [edi + 0x2c]
            push edx
            add edi, 0x20
            mov dl, byte ptr [eax + 2]
            push edi
            push edx
            mov dl, byte ptr [eax + 1]
            mov al, byte ptr [eax]
            push edx
            lea edx, [esi + 0x8c]
            push eax
            push edx
            push ecx
            mov edx, ebp
            mov ecx, esi
            call SetBoner
            jmp L00407e1c
    L00407cbf:
            cmp dword ptr [esp + 0x10], 3
            je L00407e1c
            test byte ptr [esi + 0x14], 4
            jne L00407e1c
            mov al, byte ptr [esi + 4]
            test al, al
            jge L00407ce0
            lea edi, [esi + 0x2c]
            jmp L00407cfe
    L00407ce0:
            mov edi, dword ptr [esi + 0xe8]
            test edi, edi
            jne L00407cfe
            mov ecx, dword ptr [esi]
            movsx eax, al
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x30]
            mov edx, dword ptr [ecx + eax*8 + 4]
            mov edi, dword ptr [edx]
            add edi, 0x2c
    L00407cfe:
            lea ebp, [edi + 0x24]
            mov eax, ebp
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x38], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x3c], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x40], eax
            mov eax, dword ptr [esp + 0x10]
            cmp eax, 2
            je L00407d31
            lea ecx, [esi + 0x8c]
            push ecx
            push ebx
            push edi
            call BrMatrix34Mul
            add esp, 0xc
    L00407d31:
            mov eax, dword ptr [esp + 0x60]
            test eax, eax
            je L00407e07
            mov eax, dword ptr [gPed_overall_movement_disabled]
            test eax, eax
            jne L00407e07
            movsx eax, byte ptr [esi + 7]
            fld dword ptr [ebx + 0x24]
            mov edx, dword ptr [esp + 0x14]
            lea ebx, [esp + 0x50]
            lea eax, [eax + eax*2]
            mov ecx, dword ptr [edx + 0x30]
            lea edx, [esi + 0x5c]
            shl eax, 2
            push edx
            push ebx
            fld dword ptr [ecx + eax + 8]
            fxch st(1)
            fmulp st(1), st(0)
            lea ecx, [esp + 0x4c]
            mov ebx, dword ptr [esp + 0x3c]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x5c]
            mov edx, dword ptr [ecx + 0x30]
            fld dword ptr [edx + eax + 8]
            fmul dword ptr [ebx + 0x28]
            fstp dword ptr [esp + 0x60]
            mov ecx, dword ptr [ecx + 0x30]
            fld dword ptr [ecx + eax + 8]
            fmul dword ptr [ebx + 0x2c]
            fstp dword ptr [esp + 0x64]
            call BrMatrix34ApplyV
            mov eax, dword ptr [gPed_676914]
            add esp, 0xc
            test eax, eax
            je L00407de4
            call ARGetReplayRate
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 1
            je L00407de4
            fld dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fsub dword ptr [esp + 0x48]
            fstp dword ptr [edi + 0x28]
            fsub dword ptr [esp + 0x4c]
            fstp dword ptr [edi + 0x2c]
            jmp L00407e1c
    L00407de4:
            fld dword ptr [esp + 0x44]
            fadd dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [edi + 0x28]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [edi + 0x2c]
            jmp L00407e1c
    L00407e07:
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esp + 0x40]
            mov dword ptr [ebp], edx
            mov dword ptr [edi + 0x28], eax
            mov dword ptr [edi + 0x2c], ecx
    L00407e1c:
            mov ebp, dword ptr [esp + 0x30]
    L00407e20:
            mov edx, dword ptr [esp + 0x2c]
    L00407e24:
            mov eax, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
            add eax, 0x3c
            add edi, 0x34
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x18], edi
            mov edi, dword ptr [esp + 0x24]
            xor eax, eax
            inc ebp
            mov al, byte ptr [edx + 0x29]
            add ecx, 0x30
            add edi, 3
            cmp ebp, eax
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [esp + 0x24], edi
            jl L00407bed
    L00407e62:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 4
            nop
            nop
            nop
            nop
    }
}
