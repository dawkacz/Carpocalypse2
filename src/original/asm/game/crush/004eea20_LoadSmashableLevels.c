/* Original assembly of LoadSmashableLevels. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eea20
void C2_NAKED C2_HOOK_FASTCALL LoadSmashableLevels(FILE* pF, tSmashable_level** pSmashable_levels, int* pCount_smashable_levels, int pIs_texture_change, tBrender_storage* pBrender_storage) {
    __asm {
            sub esp, 0x114
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            mov edi, ecx
            lea edx, [esp + 0x24]
            call GetAString
            mov ecx, edi
            call GetAnInt
            inc eax
            mov ebx, dword ptr [esp + 0x128]
            push 0x9d
            lea ecx, [eax + eax*4]
            mov dword ptr [ebx], eax
            lea edx, [eax + ecx*2]
            shl edx, 4
            add edx, eax
            shl edx, 2
            push edx
            call BrMemAllocate
            add esp, 8
            mov dword ptr [esi], eax
            lea eax, [esp + 0x24]
            push eax
            call BrMapFind
            mov ecx, dword ptr [esi]
            xor ebp, ebp
            add esp, 4
            mov dword ptr [ecx], eax
            mov edx, dword ptr [esi]
            cmp dword ptr [edx], ebp
            jne L004eea8e
            lea eax, [esp + 0x24]
            push eax
            push 0x77
            call FatalError
            add esp, 8
    L004eea8e:
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [ecx + 0x24], ebp
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x10], ebp
            mov esi, dword ptr [esi]
            mov eax, dword ptr [ebx]
            add esi, 0x2c4
            dec eax
            test eax, eax
            jle L004eed5c
    L004eeaaf:
            mov ecx, edi
            call GetAScalar
            fstp dword ptr [esi + 0x10]
            mov ecx, edi
            call GetAnInt
            mov dword ptr [esi + 0x2bc], eax
            mov eax, dword ptr [esp + 0x12c]
            test eax, eax
            je L004eeae5
            push 3
            mov edx, offset gSmashable_collision_type_names
            mov ecx, edi
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x2c0], eax
    L004eeae5:
            mov ecx, edi
            call GetAnInt
            xor ebx, ebx
            mov dword ptr [esi + 0x14], eax
            test eax, eax
            jle L004eeb1b
            lea ebp, [esi + 0x18]
    L004eeaf8:
            mov ecx, edi
            call GetAnInt
            mov ecx, dword ptr [esp + 0x130]
            mov edx, eax
            call LoadSingleSound
            mov dword ptr [ebp], eax
            mov eax, dword ptr [esi + 0x14]
            inc ebx
            add ebp, 4
            cmp ebx, eax
            jl L004eeaf8
    L004eeb1b:
            lea ecx, [esi + 0x24]
            lea edx, [esi + 0x28]
            push ecx
            mov ecx, edi
            call ReadShrapnelSpec
            lea ebx, [esi + 0x238]
            mov ecx, edi
            mov edx, ebx
            call ReadExplosion
            lea edx, [ebx + 8]
            mov ecx, edi
            call ReadSpillData
            mov ecx, edi
            call GetAnInt
            test eax, eax
            mov dword ptr [esi + 0x270], eax
            je L004eec23
            shl eax, 6
            push 0x9e
            push eax
            call BrMemAllocate
            mov dword ptr [esi + 0x274], eax
            mov eax, dword ptr [esi + 0x270]
            add esp, 8
            xor ebx, ebx
            test eax, eax
            jle L004eec23
            xor ebp, ebp
    L004eeb80:
            lea edx, [esp + 0x14]
            mov ecx, edi
            push edx
            lea edx, [esp + 0x24]
            call GetPairOfInts
            mov ecx, dword ptr [esi + 0x274]
            mov eax, dword ptr [esp + 0x20]
            push 2
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [ebp + ecx], ax
            mov eax, dword ptr [esp + 0x18]
            mov ecx, edi
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [esi + 0x274]
            shl edx, 3
            mov word ptr [ebp + eax + 2], dx
            mov edx, offset gPosition_type_names
            call GetALineAndInterpretCommand
            mov ecx, dword ptr [esi + 0x274]
            mov dword ptr [ebp + ecx + 4], eax
            mov ecx, edi
            call GetAnInt
            mov edx, dword ptr [esi + 0x274]
            mov ecx, edi
            mov byte ptr [ebp + edx + 8], al
            mov eax, dword ptr [esi + 0x274]
            lea edx, [ebp + eax + 0xc]
            call LoadMinMax
            mov ecx, dword ptr [esi + 0x274]
            lea edx, [ebp + ecx + 0x24]
            mov ecx, edi
            call ReadSmashableInitialSpeed
            mov eax, dword ptr [esi + 0x270]
            inc ebx
            add ebp, 0x40
            cmp ebx, eax
            jl L004eeb80
    L004eec23:
            lea edx, [esi + 0x278]
            mov ecx, edi
            call ReadShrapnelSideEffects
            mov ecx, edi
            call GetAnInt
            test al, 1
            mov dword ptr [esi + 0x284], eax
            je L004eec4e
            mov ecx, edi
            call GetAnInt
            mov dword ptr [esi + 0x280], eax
    L004eec4e:
            mov ecx, edi
            call GetAnInt
            mov edx, offset gRepeatability_names
            mov ecx, edi
            push 4
            mov dword ptr [esi + 0x288], eax
            call GetALineAndInterpretCommand
            test eax, eax
            mov dword ptr [esi + 0x28c], eax
            je L004eeca7
            mov ecx, edi
            call GetAScalar
            fstp dword ptr [esi + 0x290]
            mov ecx, edi
            call GetAScalar
            fstp dword ptr [esi + 0x294]
            mov ecx, edi
            call GetAnInt
            mov ecx, edi
            mov dword ptr [esi + 0x298], eax
            call GetAnInt
            mov dword ptr [esi + 0x29c], eax
    L004eeca7:
            mov ecx, edi
            call GetAnInt
            xor ebp, ebp
            mov byte ptr [esi + 0x2a4], al
            test al, al
            jbe L004eecf1
            lea ebx, [esi + 0x2a6]
    L004eecc0:
            lea edx, [esp + 0x1c]
            mov ecx, edi
            push edx
            lea edx, [esp + 0x1c]
            call GetPairOfInts
            xor edx, edx
            inc ebp
            mov ax, word ptr [esp + 0x18]
            mov cx, word ptr [esp + 0x1c]
            mov word ptr [ebx + 2], ax
            mov word ptr [ebx], cx
            mov dl, byte ptr [esi + 0x2a4]
            add ebx, 4
            cmp ebp, edx
            jl L004eecc0
    L004eecf1:
            mov ecx, edi
            call GetAnInt
            xor ebp, ebp
            mov dword ptr [esi + 0xc], eax
            test eax, eax
            jle L004eed3b
            mov ebx, esi
    L004eed03:
            lea edx, [esp + 0x24]
            mov ecx, edi
            call GetAString
            lea eax, [esp + 0x24]
            push eax
            call BrMapFind
            add esp, 4
            mov dword ptr [ebx], eax
            test eax, eax
            jne L004eed30
            lea ecx, [esp + 0x24]
            push ecx
            push 0x77
            call FatalError
            add esp, 8
    L004eed30:
            mov eax, dword ptr [esi + 0xc]
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L004eed03
    L004eed3b:
            mov edx, dword ptr [esp + 0x128]
            mov eax, dword ptr [esp + 0x10]
            inc eax
            add esi, 0x2c4
            mov ecx, dword ptr [edx]
            mov dword ptr [esp + 0x10], eax
            dec ecx
            cmp eax, ecx
            jl L004eeaaf
    L004eed5c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x114
            ret 0xc
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
