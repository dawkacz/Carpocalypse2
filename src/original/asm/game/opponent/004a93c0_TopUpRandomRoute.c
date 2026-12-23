/* Original assembly of TopUpRandomRoute. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a93c0
void C2_NAKED C2_HOOK_FASTCALL TopUpRandomRoute(tOpponent_spec* pOpponent_spec, int pSections_to_add) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            test edi, edi
            jne L004a93db
            mov ecx, offset gMatchFloat_0065a5c4
            call PDEnterDebugger
            test edi, edi
    L004a93db:
            jl L004a93eb
            mov eax, dword ptr [esi + 0x7c]
            add eax, edi
            cmp eax, 0xc
            mov dword ptr [esp + 0x10], eax
            jl L004a93f3
    L004a93eb:
            mov dword ptr [esp + 0x10], 0xc
    L004a93f3:
            mov eax, dword ptr [esi + 0x7c]
            mov ecx, dword ptr [esp + 0x10]
            cmp eax, ecx
            jge L004a953f
            mov ebx, dword ptr [gProgram_state+0x5ec4]
    L004a9408:
            mov dx, word ptr [esi + eax*4 + 0x7c]
            mov cl, byte ptr [esi + eax*4 + 0x7e]
            movsx eax, dx
            mov byte ptr [esp + 0x20], cl
            and ecx, 0xff
            lea eax, [eax + eax*4]
            lea ecx, [ecx + eax*2]
            mov di, word ptr [ebx + ecx*2]
            mov ecx, dword ptr [gProgram_state+0x5ec0]
            movsx eax, di
            shl eax, 5
            add ecx, eax
            mov al, byte ptr [ecx + 0x1c]
            cmp al, 1
            jbe L004a94fc
            xor ebp, ebp
            and eax, 0xff
            mov dword ptr [esp + 0x18], ebp
            jle L004a94b8
            add ecx, 0xc
            lea ebp, [esp + 0x24]
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x1c], eax
    L004a945d:
            mov eax, dword ptr [esp + 0x14]
            mov cx, word ptr [eax]
            cmp cx, dx
            je L004a949e
            movsx eax, cx
            lea eax, [eax + eax*4]
            cmp byte ptr [ebx + eax*4 + 0x11], 0
            lea eax, [ebx + eax*4]
            je L004a947f
            cmp di, word ptr [eax + 2]
            je L004a949e
    L004a947f:
            test byte ptr [esi + 0xb0], 0x20
            jne L004a948e
            cmp byte ptr [eax + 0x10], 2
            je L004a949e
    L004a948e:
            mov word ptr [ebp], cx
            mov ecx, dword ptr [esp + 0x18]
            inc ecx
            add ebp, 2
            mov dword ptr [esp + 0x18], ecx
    L004a949e:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 2
            dec eax
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x1c], eax
            jne L004a945d
            mov ebp, dword ptr [esp + 0x18]
    L004a94b8:
            cmp ebp, 1
            jle L004a94e4
            lea edx, [ebp - 1]
            xor ecx, ecx
            call IRandomBetween
            mov ax, word ptr [esp + eax*2 + 0x24]
            mov ebx, dword ptr [gProgram_state+0x5ec4]
            movsx ecx, ax
            lea edx, [ecx + ecx*4]
            xor ecx, ecx
            cmp di, word ptr [ebx + edx*4 + 2]
            setne cl
            jmp L004a9509
    L004a94e4:
            jne L004a94fc
            mov eax, dword ptr [esp + 0x24]
            movsx ecx, ax
            lea edx, [ecx + ecx*4]
            xor ecx, ecx
            cmp di, word ptr [ebx + edx*4 + 2]
            setne cl
            jmp L004a9509
    L004a94fc:
            mov eax, edx
            mov dl, byte ptr [esp + 0x20]
            xor ecx, ecx
            test dl, dl
            sete cl
    L004a9509:
            mov edx, dword ptr [esi + 0x7c]
            cmp edx, 0xc
            jge L004a9530
            mov word ptr [esi + edx*4 + 0x80], ax
            mov eax, dword ptr [esi + 0x7c]
            mov byte ptr [esi + eax*4 + 0x82], cl
            mov eax, dword ptr [esi + 0x7c]
            inc eax
            mov dword ptr [esi + 0x7c], eax
            mov ebx, dword ptr [gProgram_state+0x5ec4]
    L004a9530:
            mov eax, dword ptr [esi + 0x7c]
            mov ecx, dword ptr [esp + 0x10]
            cmp eax, ecx
            jl L004a9408
    L004a953f:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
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
    }
}
