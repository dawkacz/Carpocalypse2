/* Original assembly of CalcRaceRoute. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004aae20
void C2_NAKED C2_HOOK_FASTCALL CalcRaceRoute(tOpponent_spec *pOpponent_spec) {
    __asm {
            sub esp, 0x40
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov eax, dword ptr [esi + 0x7c]
            cmp eax, 0xc
            jl L004aae4f
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065aa40
            call DoNotDprintf_opponent
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret
    L004aae4f:
            xor edi, edi
            mov bl, 1
            cmp eax, edi
            jne L004aaee0
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065a9f4
            call DoNotDprintf_opponent
            add esp, 8
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x28]
            mov byte ptr [esi + 0xb8], 0
            push edx
            mov edx, dword ptr [esi + 8]
            mov byte ptr [esi + 0xb9], 0
            lea ecx, [esp + 0x38]
            mov edx, dword ptr [edx + 0x10]
            push eax
            push ecx
            add edx, 0x50
            xor ecx, ecx
            call FindNearestGeneralSection
            cmp ax, di
            jl L004ab0f4
            mov ecx, dword ptr [esi + 0x7c]
            cmp ecx, 0xc
            jge L004aaec9
            mov word ptr [esi + ecx*4 + 0x80], ax
            mov ecx, dword ptr [esi + 0x7c]
            mov byte ptr [esi + ecx*4 + 0x82], bl
            mov ecx, dword ptr [esi + 0x7c]
            inc ecx
            mov dword ptr [esi + 0x7c], ecx
    L004aaec9:
            movsx eax, ax
            lea edx, [eax + eax*4]
            mov eax, dword ptr [gProgram_state+0x5ec4]
            cmp byte ptr [eax + edx*4 + 0x10], bl
            jne L004aaee0
            mov byte ptr [esi + 0xb9], bl
    L004aaee0:
            mov ecx, dword ptr [esi + 0x7c]
            cmp ecx, 0xc
            jge L004ab0f4
            jmp L004aaef0
    L004aaeee:
            xor edi, edi
    L004aaef0:
            mov al, byte ptr [esi + 0xb8]
            test al, al
            jne L004ab0f4
            movsx eax, word ptr [esi + ecx*4 + 0x7c]
            mov ebx, dword ptr [gProgram_state+0x5ec0]
            mov dword ptr [esp + 0x10], edi
            lea edx, [eax + eax*4]
            xor eax, eax
            mov al, byte ptr [esi + ecx*4 + 0x7e]
            mov dword ptr [esp + 0x18], edi
            lea edx, [eax + edx*2]
            mov eax, dword ptr [gProgram_state+0x5ec4]
            mov ax, word ptr [eax + edx*2]
            xor edx, edx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x1c], edx
            movsx eax, ax
            mov ebp, eax
            shl ebp, 5
            cmp byte ptr [ebx + ebp + 0x1c], dl
            jbe L004ab002
            shl eax, 4
            mov dword ptr [esp + 0x20], eax
    L004aaf49:
            mov eax, dword ptr [esp + 0x20]
            movsx edx, dx
            add edx, eax
            mov ax, word ptr [ebx + edx*2 + 0xc]
            cmp ax, word ptr [esi + ecx*4 + 0x7c]
            je L004aafe4
            mov ebx, dword ptr [gProgram_state+0x5ec4]
            movsx edx, ax
            lea edx, [edx + edx*4]
            lea edx, [ebx + edx*4]
            cmp byte ptr [edx + 0x10], 1
            jne L004aaf93
            mov bx, word ptr [esp + 0x14]
            cmp bx, word ptr [edx]
            jne L004aaf93
            movsx edx, di
            mov byte ptr [esi + 0xb9], 1
            inc edi
            mov word ptr [esp + edx*2 + 0x40], ax
            jmp L004aafe4
    L004aaf93:
            test di, di
            jne L004aafe4
            mov bx, word ptr [esp + 0x14]
            cmp bx, word ptr [edx]
            jne L004aafb5
            mov edx, dword ptr [esp + 0x10]
            movsx ebx, dx
            inc edx
            mov word ptr [esp + ebx*2 + 0x40], ax
            mov dword ptr [esp + 0x10], edx
            jmp L004aafe4
    L004aafb5:
            test di, di
            jne L004aafe4
            cmp word ptr [esp + 0x10], di
            jne L004aafe4
            mov bl, byte ptr [edx + 0x11]
            test bl, bl
            je L004aafd3
            mov bx, word ptr [esp + 0x14]
            cmp bx, word ptr [edx + 2]
            je L004aafe4
    L004aafd3:
            mov edx, dword ptr [esp + 0x18]
            movsx ebx, dx
            inc edx
            mov word ptr [esp + ebx*2 + 0x40], ax
            mov dword ptr [esp + 0x18], edx
    L004aafe4:
            mov ebx, dword ptr [gProgram_state+0x5ec0]
            mov edx, dword ptr [esp + 0x1c]
            inc edx
            movzx ax, byte ptr [ebx + ebp + 0x1c]
            cmp dx, ax
            mov dword ptr [esp + 0x1c], edx
            jl L004aaf49
    L004ab002:
            test di, di
            je L004ab03b
            movsx edx, di
            dec edx
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [esi + 0x7c]
            mov ax, word ptr [esp + eax*2 + 0x40]
            cmp ecx, 0xc
            jge L004ab0e8
            mov word ptr [esi + ecx*4 + 0x80], ax
            mov ecx, dword ptr [esi + 0x7c]
            mov byte ptr [esi + ecx*4 + 0x82], 1
            jmp L004ab0e5
    L004ab03b:
            mov eax, dword ptr [esp + 0x10]
            test ax, ax
            je L004ab075
            movsx edx, ax
            dec edx
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [esi + 0x7c]
            mov ax, word ptr [esp + eax*2 + 0x40]
            cmp ecx, 0xc
            jge L004ab0e8
            mov word ptr [esi + ecx*4 + 0x80], ax
            mov edx, dword ptr [esi + 0x7c]
            mov byte ptr [esi + edx*4 + 0x82], 1
            jmp L004ab0e5
    L004ab075:
            mov eax, dword ptr [esp + 0x18]
            test ax, ax
            je L004ab0ab
            movsx edx, ax
            dec edx
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [esi + 0x7c]
            mov ax, word ptr [esp + eax*2 + 0x40]
            cmp ecx, 0xc
            jge L004ab0e8
            mov word ptr [esi + ecx*4 + 0x80], ax
            mov eax, dword ptr [esi + 0x7c]
            mov byte ptr [esi + eax*4 + 0x82], 0
            jmp L004ab0e5
    L004ab0ab:
            mov al, byte ptr [esi + 0xb9]
            test al, al
            je L004ab0be
            mov byte ptr [esi + 0xb8], 1
            jmp L004ab0e8
    L004ab0be:
            mov bl, byte ptr [esi + ecx*4 + 0x7e]
            mov dx, word ptr [esi + ecx*4 + 0x7c]
            xor eax, eax
            test bl, bl
            sete al
            cmp ecx, 0xc
            jge L004ab0e8
            mov word ptr [esi + ecx*4 + 0x80], dx
            mov ecx, dword ptr [esi + 0x7c]
            mov byte ptr [esi + ecx*4 + 0x82], al
    L004ab0e5:
            inc dword ptr [esi + 0x7c]
    L004ab0e8:
            mov ecx, dword ptr [esi + 0x7c]
            cmp ecx, 0xc
            jl L004aaeee
    L004ab0f4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret
            nop
            nop
            nop
            nop
    }
}
