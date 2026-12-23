/* Original assembly of ReadShrapnelSideEffects. shrapnel.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ef550
void C2_NAKED C2_HOOK_FASTCALL ReadShrapnelSideEffects(FILE* pF, tShrapnel_side_effects* pShrapnel_side_effects) {
    __asm {
            sub esp, 0x110
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebp, edx
            mov dword ptr [esp + 0xc], esi
            call GetAnInt
            xor ebx, ebx
            mov dword ptr [ebp], eax
            cmp eax, ebx
            je L004ef826
            lea ecx, [eax + eax*8]
            push 0x9e
            lea edx, [eax + ecx*2]
            shl edx, 2
            push edx
            call BrMemAllocate
            mov dword ptr [ebp + 4], eax
            mov eax, dword ptr [ebp]
            add esp, 8
            cmp eax, ebx
            mov dword ptr [esp + 0x10], ebx
            jle L004ef826
            push edi
            jmp L004ef5a3
    L004ef59f:
            mov esi, dword ptr [esp + 0x10]
    L004ef5a3:
            lea eax, [esp + 0x1c]
            lea edx, [esp + 0x18]
            push eax
            mov ecx, esi
            call GetPairOfInts
            mov edx, dword ptr [ebp + 4]
            mov eax, dword ptr [esp + 0x18]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov word ptr [ebx + edx], cx
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [ebp + 4]
            lea edx, [esp + 0x20]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [ebx + ecx + 2], ax
            mov ecx, esi
            call GetAString
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, dword ptr [ebp + 4]
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebx + edx + 8]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov edi, 0x65a788
            lea esi, [esp + 0x20]
    L004ef61e:
            mov cl, byte ptr [esi]
            mov dl, byte ptr [edi]
            mov al, cl
            cmp cl, dl
            jne L004ef646
            test al, al
            je L004ef642
            mov dl, byte ptr [esi + 1]
            mov cl, byte ptr [edi + 1]
            mov al, dl
            cmp dl, cl
            jne L004ef646
            add esi, 2
            add edi, 2
            test al, al
            jne L004ef61e
    L004ef642:
            xor eax, eax
            jmp L004ef64b
    L004ef646:
            sbb eax, eax
            sbb eax, -1
    L004ef64b:
            test eax, eax
            jne L004ef65f
            mov eax, dword ptr [ebp + 4]
            mov dword ptr [ebx + eax + 0x28], 0
            jmp L004ef7c4
    L004ef65f:
            cmp byte ptr [esp + 0x20], 0x2a
            jne L004ef6f9
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, 0x65fe80
            repne scasb
            not ecx
            lea eax, [esp + 0x20]
            dec ecx
            sub eax, 4
            add ecx, eax
            call DRStricmp
            test eax, eax
            jne L004ef69f
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [ebx + ecx + 0x28], 1
            jmp L004ef7c4
    L004ef69f:
            cmp byte ptr [esp + 0x20], 0x2a
            jne L004ef6f9
            lea esi, [esp + 0x20]
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            sub esi, 4
            mov edx, 0x65596c
            repne scasb
            not ecx
            dec ecx
            add ecx, esi
            call DRStricmp
            test eax, eax
            je L004ef6e9
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, 0x594e9c
            repne scasb
            not ecx
            dec ecx
            add ecx, esi
            call DRStricmp
            test eax, eax
            jne L004ef6f9
    L004ef6e9:
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [ebx + edx + 0x28], 2
            jmp L004ef7c4
    L004ef6f9:
            mov edx, offset gMatchData_006600a0
            lea ecx, [esp + 0x20]
            call DRStricmp
            test eax, eax
            jne L004ef71b
            mov eax, dword ptr [ebp + 4]
            mov dword ptr [ebx + eax + 0x28], 3
            jmp L004ef7c4
    L004ef71b:
            cmp byte ptr [esp + 0x20], 0x26
            jne L004ef73e
            mov al, byte ptr [esp + 0x21]
            cmp al, 0x30
            jl L004ef73e
            cmp al, 0x39
            jg L004ef73e
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [ebx + ecx + 0x28], 6
            jmp L004ef7c4
    L004ef73e:
            lea esi, [esp + 0x20]
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            sub esi, 4
            mov edx, 0x65fe80
            repne scasb
            not ecx
            dec ecx
            add ecx, esi
            call DRStricmp
            test eax, eax
            jne L004ef770
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [ebx + edx + 0x28], 4
            jmp L004ef7c4
    L004ef770:
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, 0x65596c
            repne scasb
            not ecx
            dec ecx
            add ecx, esi
            call DRStricmp
            test eax, eax
            je L004ef7b9
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, 0x594e9c
            repne scasb
            not ecx
            dec ecx
            add ecx, esi
            call DRStricmp
            test eax, eax
            je L004ef7b9
            mov eax, dword ptr [ebp + 4]
            mov dword ptr [ebx + eax + 0x28], 0
            jmp L004ef7c4
    L004ef7b9:
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [ebx + ecx + 0x28], 5
    L004ef7c4:
            mov esi, dword ptr [esp + 0x10]
            push 2
            mov edx, offset gPosition_type_names
            mov ecx, esi
            call GetALineAndInterpretCommand
            mov edx, dword ptr [ebp + 4]
            mov ecx, esi
            mov dword ptr [ebx + edx + 4], eax
            mov eax, dword ptr [ebp + 4]
            lea edx, [ebx + eax + 0x2c]
            call LoadMinMax
            mov edx, offset gSmash_side_effect_direction_names
            mov ecx, esi
            push 3
            call GetALineAndInterpretCommand
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [ebx + ecx + 0x44], eax
            mov ecx, esi
            call GetAScalar
            mov edx, dword ptr [ebp + 4]
            mov eax, dword ptr [esp + 0x14]
            inc eax
            fstp dword ptr [ebx + edx + 0x48]
            mov ecx, dword ptr [ebp]
            add ebx, 0x4c
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004ef59f
            pop edi
    L004ef826:
            pop esi
            pop ebp
            pop ebx
            add esp, 0x110
            ret
    }
}
