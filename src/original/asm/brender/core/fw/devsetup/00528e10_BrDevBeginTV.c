/* Original assembly of BrDevBeginTV. devsetup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528e10
br_error C2_NAKED C2_HOOK_CDECL BrDevBeginTV(br_pixelmap** ppm, const char* setup_string, br_token_value* setup_tv) {
    __asm {
            sub esp, 0x620
            mov eax, dword ptr [esp + 0x628]
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            push 0x200
            jne L00528e49
            lea eax, [esp + 0x234]
            push eax
            push 0x1a5
            call BrSystemConfigQueryString
            add esp, 0xc
            jmp L00528e62
    L00528e49:
            lea ecx, [esp + 0x234]
            push eax
            push ecx
            call BrStrNCpy
            add esp, 0xc
            mov byte ptr [esp + 0x42f], 0
    L00528e62:
            mov cl, byte ptr [esp + 0x230]
            lea edi, [esp + 0x230]
            test cl, cl
            mov dword ptr [esp + 0x14], edi
            je L00528e8a
            mov al, cl
    L00528e7a:
            cmp al, 0x2c
            je L00528e86
            mov al, byte ptr [edi + 1]
            inc edi
            test al, al
            jne L00528e7a
    L00528e86:
            mov dword ptr [esp + 0x14], edi
    L00528e8a:
            cmp byte ptr [edi], 0
            je L00528e9e
            mov byte ptr [edi], 0
            mov cl, byte ptr [esp + 0x230]
            inc edi
            mov dword ptr [esp + 0x14], edi
    L00528e9e:
            movsx edx, cl
            lea ebp, [esp + 0x230]
            push edx
            mov dword ptr [esp + 0x24], ebp
            call BrIsSpace
            add esp, 4
            test eax, eax
            je L00528ecf
    L00528eb9:
            movsx eax, byte ptr [ebp + 1]
            inc ebp
            push eax
            call BrIsSpace
            add esp, 4
            test eax, eax
            jne L00528eb9
            mov dword ptr [esp + 0x20], ebp
    L00528ecf:
            push ebp
            call BrStrLen
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            je L00528f18
            lea edi, [ebx + ebp]
            movsx ecx, byte ptr [edi - 1]
            lea esi, [edi - 1]
            push ecx
            call BrIsSpace
            add esp, 4
            test eax, eax
            je L00528f0e
    L00528ef5:
            dec ebx
            dec edi
            mov byte ptr [esi], 0
            movsx edx, byte ptr [edi - 1]
            lea esi, [edi - 1]
            push edx
            call BrIsSpace
            add esp, 4
            test eax, eax
            jne L00528ef5
    L00528f0e:
            mov esi, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x14]
            jmp L00528f1c
    L00528f18:
            mov esi, dword ptr [esp + 0x10]
    L00528f1c:
            test ebx, ebx
            je L0052915e
            cmp ebx, 1
            jne L00528f33
            cmp byte ptr [ebp], 0x2a
            je L0052915e
    L00528f33:
            lea eax, [esp + 0x1c]
            push ebp
            push eax
            call BrDevFind
            add esp, 8
            test eax, eax
            je L0052907c
            lea ecx, [esp + 0x430]
            push 0x200
            push ecx
            push 0x1a6
            mov dword ptr [esp + 0x30], 0
            call BrSystemConfigQueryString
            add esp, 0xc
            test eax, eax
            jne L00529061
            mov al, byte ptr [esp + 0x430]
            lea esi, [esp + 0x430]
            test al, al
            mov dword ptr [esp + 0x18], esi
            je L00529061
    L00528f8d:
            mov al, byte ptr [esi]
            mov ebx, esi
            test al, al
            je L00528fa5
    L00528f95:
            cmp al, 0x2c
            je L00528fa5
            cmp al, 0x3b
            je L00528fa5
            mov al, byte ptr [ebx + 1]
            inc ebx
            test al, al
            jne L00528f95
    L00528fa5:
            cmp byte ptr [ebx], 0x2c
            jne L00528fae
            mov byte ptr [ebx], 0
            inc ebx
    L00528fae:
            mov al, byte ptr [ebx]
            mov edi, ebx
            test al, al
            je L00528fc2
    L00528fb6:
            cmp al, 0x3b
            je L00528fc2
            mov al, byte ptr [edi + 1]
            inc edi
            test al, al
            jne L00528fb6
    L00528fc2:
            cmp byte ptr [edi], 0
            je L00528fcb
            mov byte ptr [edi], 0
            inc edi
    L00528fcb:
            movsx edx, byte ptr [esi]
            push edx
            call BrIsSpace
            add esp, 4
            test eax, eax
            je L00528ff1
    L00528fdb:
            movsx eax, byte ptr [esi + 1]
            inc esi
            push eax
            call BrIsSpace
            add esp, 4
            test eax, eax
            jne L00528fdb
            mov dword ptr [esp + 0x18], esi
    L00528ff1:
            push esi
            call BrStrLen
            add esp, 4
            test eax, eax
            je L00529039
            mov ecx, dword ptr [esp + 0x18]
            lea ebp, [eax + ecx]
            movsx edx, byte ptr [ebp - 1]
            lea esi, [ebp - 1]
            push edx
            call BrIsSpace
            add esp, 4
            test eax, eax
            je L00529031
    L00529019:
            dec ebp
            mov byte ptr [esi], 0
            movsx eax, byte ptr [ebp - 1]
            lea esi, [ebp - 1]
            push eax
            call BrIsSpace
            add esp, 4
            test eax, eax
            jne L00529019
    L00529031:
            mov ebp, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x18]
    L00529039:
            push esi
            push ebp
            call BrStrICmp
            add esp, 8
            test eax, eax
            je L00529059
            mov al, byte ptr [edi]
            mov esi, edi
            test al, al
            mov dword ptr [esp + 0x18], esi
            jne L00528f8d
            jmp L0052905d
    L00529059:
            mov dword ptr [esp + 0x24], ebx
    L0052905d:
            mov edi, dword ptr [esp + 0x14]
    L00529061:
            mov ecx, dword ptr [esp + 0x24]
            lea edx, [esp + 0x1c]
            push ecx
            push ebp
            push edx
            call BrDevAdd
            add esp, 0xc
            test eax, eax
            jne L00529256
    L0052907c:
            cmp byte ptr [edi], 0
            je L005290a0
            push edi
            lea eax, [esp + 0x34]
            push 0x200
            push eax
            call BrStringToTokenValue
            add esp, 0xc
            test eax, eax
            jne L005290a0
            lea ecx, [esp + 0x30]
            mov dword ptr [esp + 0x10], ecx
    L005290a0:
            mov eax, dword ptr [esp + 0x63c]
            test eax, eax
            je L00529130
            mov ecx, dword ptr [esp + 0x10]
            test ecx, ecx
            jne L005290bd
            mov dword ptr [esp + 0x10], eax
            jmp L00529130
    L005290bd:
            mov ecx, dword ptr [eax]
            xor ebx, ebx
            cmp ecx, ebx
            mov ebp, eax
            je L00529128
    L005290c7:
            mov eax, dword ptr [esp + 0x30]
            xor edx, edx
            cmp eax, ebx
            je L005290e7
            mov esi, dword ptr [ebp]
            lea ecx, [esp + 0x30]
    L005290d8:
            cmp eax, esi
            je L005290e7
            mov eax, dword ptr [ecx + 8]
            add ecx, 8
            inc edx
            cmp eax, ebx
            jne L005290d8
    L005290e7:
            lea edi, [edx*8]
            mov eax, dword ptr [esp + edi + 0x30]
            lea esi, [esp + edi + 0x30]
            cmp eax, ebx
            jne L00529115
            inc edx
            cmp edx, 0x40
            jne L0052910d
            push offset gMatchFloat_00666d28
            call BrFailure
            add esp, 4
    L0052910d:
            mov dword ptr [esp + edi + 0x38], ebx
            mov dword ptr [esp + edi + 0x3c], ebx
    L00529115:
            mov edx, dword ptr [ebp]
            mov eax, dword ptr [ebp + 4]
            add ebp, 8
            mov dword ptr [esi], edx
            mov dword ptr [esi + 4], eax
            cmp dword ptr [ebp], ebx
            jne L005290c7
    L00529128:
            lea ecx, [esp + 0x30]
            mov dword ptr [esp + 0x10], ecx
    L00529130:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x1c]
            push ecx
            push 0
            mov edx, dword ptr [eax]
            lea ecx, [esp + 0x30]
            push 0x27
            push ecx
            push eax
            call dword ptr [edx + 0x60]
            add esp, 0x14
            test eax, eax
            je L00529227
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x620
            ret
    L0052915e:
            cmp byte ptr [edi], 0
            je L0052917e
            push edi
            lea edx, [esp + 0x34]
            push 0x200
            push edx
            call BrStringToTokenValue
            add esp, 0xc
            test eax, eax
            jne L0052917e
            lea esi, [esp + 0x30]
    L0052917e:
            mov eax, dword ptr [esp + 0x63c]
            test eax, eax
            je L00529206
            test esi, esi
            jne L00529191
            mov esi, eax
            jmp L00529206
    L00529191:
            mov ecx, dword ptr [eax]
            xor ebx, ebx
            cmp ecx, ebx
            mov ebp, eax
            je L005291fc
    L0052919b:
            mov eax, dword ptr [esp + 0x30]
            xor edx, edx
            cmp eax, ebx
            je L005291bb
            mov esi, dword ptr [ebp]
            lea ecx, [esp + 0x30]
    L005291ac:
            cmp eax, esi
            je L005291bb
            mov eax, dword ptr [ecx + 8]
            add ecx, 8
            inc edx
            cmp eax, ebx
            jne L005291ac
    L005291bb:
            lea edi, [edx*8]
            mov eax, dword ptr [esp + edi + 0x30]
            lea esi, [esp + edi + 0x30]
            cmp eax, ebx
            jne L005291e9
            inc edx
            cmp edx, 0x40
            jne L005291e1
            push offset gMatchFloat_00666d0c
            call BrFailure
            add esp, 4
    L005291e1:
            mov dword ptr [esp + edi + 0x38], ebx
            mov dword ptr [esp + edi + 0x3c], ebx
    L005291e9:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [ebp + 4]
            add ebp, 8
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            cmp dword ptr [ebp], ebx
            jne L0052919b
    L005291fc:
            lea edx, [esp + 0x30]
            mov dword ptr [esp + 0x10], edx
            mov esi, edx
    L00529206:
            push esi
            push 0
            lea eax, [esp + 0x30]
            push 0x27
            push eax
            call BrDevContainedFind
            add esp, 0x10
            test eax, eax
            je L0052922b
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x620
            ret
    L00529227:
            mov esi, dword ptr [esp + 0x10]
    L0052922b:
            mov eax, dword ptr [esp + 0x28]
            lea edx, [esp + 0x2c]
            push esi
            push edx
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x70]
            add esp, 0xc
            test eax, eax
            jne L00529256
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x634]
            mov dword ptr [last_begin_screen], eax
            mov dword ptr [ecx], eax
            xor eax, eax
    L00529256:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x620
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
            nop
    }
}
