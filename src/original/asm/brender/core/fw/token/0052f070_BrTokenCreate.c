/* Original assembly of BrTokenCreate. token.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052f070
br_token C2_NAKED C2_HOOK_CDECL BrTokenCreate(const char* identifier, br_token type) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            push esi
            push edi
            push ebp
            call BrStrLen
            mov esi, dword ptr [fw+0x418]
            mov ebx, eax
            add esp, 4
            cmp dword ptr [esi], 0
            je L0052f0aa
    L0052f08e:
            mov eax, dword ptr [esi + 8]
            push eax
            push ebp
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052f14a
            mov esi, dword ptr [esi]
            cmp dword ptr [esi], 0
            jne L0052f08e
    L0052f0aa:
            mov ecx, dword ptr [esp + 0x18]
            test ecx, ecx
            jne L0052f162
            mov dword ptr [esp + 0x18], 1
            xor edi, edi
            mov esi, offset tokenTypes+0x8
    L0052f0c5:
            mov eax, dword ptr [esi]
            cmp eax, ebx
            jge L0052f0e2
            mov ecx, dword ptr [esi - 8]
            lea edx, [ebx + ebp]
            push eax
            sub edx, eax
            push ecx
            push edx
            call BrStrNCmp
            add esp, 0xc
            test eax, eax
            je L0052f152
    L0052f0e2:
            add esi, 0xc
            inc edi
            cmp esi, offset gMatchString_0066ac44
            jb L0052f0c5
    L0052f0ee:
            mov ecx, dword ptr [fw+0x438]
            push 0x20
            push 0x18
            push ecx
            call BrResAllocate
            add esp, 0xc
            mov esi, eax
            push ebp
            push esi
            call BrResStrDup
            lea edx, [edi + edi*2]
            mov dword ptr [esi + 8], eax
            mov eax, dword ptr [esp + 0x20]
            add esp, 8
            mov ebp, dword ptr [edx*4 + tokenTypes+0x8]
            mov dword ptr [esi + 0xc], eax
            sub ebx, ebp
            push esi
            mov dword ptr [esi + 0x14], ebx
            mov ecx, dword ptr [fw+0x424]
            mov dword ptr [esi + 0x10], ecx
            mov edi, dword ptr [fw+0x424]
            inc edi
            push offset fw+0x418
            mov dword ptr [fw+0x424], edi
            call BrAddHead
            add esp, 8
    L0052f14a:
            mov eax, dword ptr [esi + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0052f152:
            lea eax, [edi + edi*2]
            mov ecx, dword ptr [eax*4 + tokenTypes+0x4]
            mov dword ptr [esp + 0x18], ecx
            jmp L0052f0ee
    L0052f162:
            xor edi, edi
            mov eax, offset tokenTypes+0x4
    L0052f169:
            cmp dword ptr [eax], ecx
            je L0052f178
            add eax, 0xc
            inc edi
            cmp eax, offset gMatchString_0066ac40
            jb L0052f169
    L0052f178:
            cmp edi, 0x25
            jb L0052f184
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0052f184:
            lea eax, [edi + edi*2]
            shl eax, 2
            mov ecx, dword ptr [eax + tokenTypes+0x8]
            cmp ecx, ebx
            jl L0052f19b
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0052f19b:
            mov edx, dword ptr [eax + tokenTypes]
            lea eax, [ebx + ebp]
            push ecx
            sub eax, ecx
            push edx
            push eax
            call BrStrNCmp
            add esp, 0xc
            test eax, eax
            je L0052f0ee
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
    }
}
