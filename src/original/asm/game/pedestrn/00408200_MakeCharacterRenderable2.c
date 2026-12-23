/* Original assembly of MakeCharacterRenderable2. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00408200
undefined4 C2_NAKED C2_HOOK_FASTCALL MakeCharacterRenderable2(tPed_character_instance* pCharacter, int pIndex) {
    __asm {
            sub esp, 8
            push esi
            mov esi, ecx
            mov al, byte ptr [esi + 4]
            test al, al
            jl L00408217
            mov eax, 2
            pop esi
            add esp, 8
            ret
    L00408217:
            mov eax, dword ptr [esi]
            push edi
            push ebp
            push ebx
            mov ebx, dword ptr [eax + 0x28]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], ebx
            mov eax, dword ptr [ebx + 0x30]
            lea ebp, [eax + edx*8]
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L0040823a
            mov byte ptr [ebp], 1
    L0040823a:
            test dl, dl
            mov byte ptr [esi + 4], dl
            jge L00408246
            lea eax, [esi + 0x2c]
            jmp L00408264
    L00408246:
            mov eax, dword ptr [esi + 0xe8]
            test eax, eax
            jne L00408264
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [ecx + 0x28]
            movsx ecx, dl
            mov edx, dword ptr [eax + 0x30]
            mov eax, dword ptr [edx + ecx*8 + 4]
            mov eax, dword ptr [eax]
            add eax, 0x2c
    L00408264:
            lea ecx, [esi + 0x2c]
            push ecx
            push eax
            call BrMatrix34Copy
            mov eax, dword ptr [esi + 0xc]
            add esp, 8
            test eax, eax
            je L0040830c
            mov ecx, dword ptr [esi + 0x28]
            test ecx, ecx
            je L00408309
            mov ecx, dword ptr [esp + 0x10]
            mov ebx, 1
            cmp byte ptr [ecx + 0x29], bl
            jbe L004082fa
            mov edi, 0x30
    L0040829a:
            mov edx, dword ptr [ebx*4 + gPow2_array]
            mov eax, dword ptr [esi + 0xc]
            test edx, eax
            je L004082e9
            mov al, byte ptr [esi + 4]
            test al, al
            jge L004082b4
            lea eax, [esi + 0x2c]
            jmp L004082d8
    L004082b4:
            mov ecx, dword ptr [esi + 0xe8]
            test ecx, ecx
            je L004082c3
            lea eax, [edi + ecx]
            jmp L004082d8
    L004082c3:
            mov ecx, dword ptr [esi]
            movsx eax, al
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x30]
            mov edx, dword ptr [ecx + eax*8 + 4]
            mov eax, dword ptr [edx + ebx*4]
            add eax, 0x2c
    L004082d8:
            mov edx, dword ptr [esi + 0x28]
            mov ecx, edi
            add ecx, edx
            push ecx
            push eax
            call BrMatrix34Copy
            add esp, 8
    L004082e9:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            inc ebx
            add edi, 0x30
            mov dl, byte ptr [eax + 0x29]
            cmp ebx, edx
            jl L0040829a
    L004082fa:
            mov ecx, dword ptr [esi + 0x28]
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [ecx], 0
            jmp L0040830c
    L00408309:
            mov dword ptr [esi + 0x10], eax
    L0040830c:
            mov al, byte ptr [ebx + 0x29]
            xor edi, edi
            test al, al
            jbe L0040838e
            xor ebx, ebx
    L00408317:
            mov edx, dword ptr [ebp + 4]
            mov eax, dword ptr [edx + edi*4]
            mov dword ptr [eax + 0x5c], esi
            mov ecx, dword ptr [ebp + 4]
            mov edx, dword ptr [ecx + edi*4]
            mov ecx, ebx
            mov byte ptr [edx + 0x20], 0
            mov edx, dword ptr [esp + 0x14]
            movsx eax, byte ptr [esi + 0xa]
            add ecx, eax
            mov eax, dword ptr [edx + 0x2c]
            mov edx, dword ptr [ebp + 4]
            mov eax, dword ptr [eax + ecx*4]
            mov edx, dword ptr [edx + edi*4]
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [ebp + 4]
            mov eax, dword ptr [ecx + edi*4]
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            je L00408358
            mov byte ptr [eax + 0x12], 1
            jmp L0040835c
    L00408358:
            mov byte ptr [eax + 0x12], 0
    L0040835c:
            mov eax, dword ptr [edi*4 + gPow2_array]
            mov ecx, dword ptr [esi + 0xc]
            test eax, ecx
            je L0040836f
            test dword ptr [esi + 0x10], eax
            jne L0040837d
    L0040836f:
            mov eax, dword ptr [ebp + 4]
            push esi
            mov edx, edi
            mov ecx, dword ptr [eax + edi*4]
            call MakeActorRenderable
    L0040837d:
            mov edx, dword ptr [esp + 0x10]
            xor ecx, ecx
            inc edi
            add ebx, 0xf
            mov cl, byte ptr [edx + 0x29]
            cmp edi, ecx
            jl L00408317
    L0040838e:
            push 0
            xor edx, edx
            mov ecx, esi
            call SetCharacterBonePositions
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 8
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
    }
}
