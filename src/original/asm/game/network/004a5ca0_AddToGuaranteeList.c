/* Original assembly of AddToGuaranteeList. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a5ca0
void C2_NAKED C2_HOOK_FASTCALL AddToGuaranteeList(tNet_message* pMessage, void* pAddress, tPlayer_ID pPlayer, void* pNotifyFail) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ebx, 0xff
            mov ebp, edx
            cmp word ptr [edi + 0x14], bx
            je L004a5cbd
            mov ecx, offset gMatchData_0065a30c
            call PDFatalError
    L004a5cbd:
            cmp dword ptr [gNext_guarantee], 0xc8
            jl L004a5d46
            mov eax, offset gGuarantee_list
            mov esi, 0xa
    L004a5cd3:
            mov ecx, dword ptr [eax]
            add eax, 0x34
            cmp eax, offset gGuarantee_list+0x208
            mov byte ptr [ecx + 0x19], bl
            jl L004a5cd3
            mov edx, dword ptr [gGuarantee_list+0x1d4]
            mov eax, dword ptr [gGuarantee_list+0x208]
            cmp edx, eax
            jne L004a5d0a
            mov eax, offset gGuarantee_list+0x208
    L004a5cf6:
            cmp eax, offset gAdd_proc
            jge L004a5d0a
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [eax + 0x34]
            add eax, 0x34
            inc esi
            cmp ecx, edx
            je L004a5cf6
    L004a5d0a:
            lea edx, [esi + esi*2]
            mov ecx, 0x28a0
            lea eax, [esi + edx*4]
            shl eax, 2
            sub ecx, eax
            lea edx, [eax + gGuarantee_list]
            push ecx
            push edx
            push offset gGuarantee_list
            call memmove
            mov eax, dword ptr [gNext_guarantee]
            add esp, 0xc
            sub eax, esi
            cmp eax, 0xc8
            mov dword ptr [gNext_guarantee], eax
            jge L004a5e15
    L004a5d46:
            mov cx, word ptr [gGuarantee_number]
            xor eax, eax
            mov al, byte ptr [edi + 0x18]
            mov esi, 1
            mov word ptr [eax + edi + 0x1a], cx
            mov eax, dword ptr [gNext_guarantee]
            mov cx, word ptr [gGuarantee_number]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            shl eax, 2
            mov word ptr [eax + gGuarantee_list+0x2c], cx
            inc cx
            mov word ptr [gGuarantee_number], cx
            jne L004a5d8a
            mov word ptr [gGuarantee_number], si
    L004a5d8a:
            mov dword ptr [eax + gGuarantee_list], edi
            call PDGetTotalTime
            mov edx, dword ptr [gNext_guarantee]
            lea ecx, [edx + edx*2]
            lea ecx, [edx + ecx*4]
            shl ecx, 2
            mov dword ptr [ecx + gGuarantee_list+0x4], eax
            add eax, 0x64
            mov dword ptr [ecx + gGuarantee_list+0x8], eax
            xor eax, eax
            cmp ebp, eax
            mov dword ptr [ecx + gGuarantee_list+0xc], 0x64
            je L004a5dee
            mov ebx, dword ptr [ebp]
            lea edi, [ecx + gGuarantee_list+0x14]
            mov dword ptr [ecx + gGuarantee_list+0x14], ebx
            mov ebx, dword ptr [ebp + 4]
            mov dword ptr [edi + 4], ebx
            mov ebx, dword ptr [ebp + 8]
            mov dword ptr [edi + 8], ebx
            mov bx, word ptr [ebp + 0xc]
            mov word ptr [edi + 0xc], bx
            mov dword ptr [ecx + gGuarantee_list+0x30], esi
            jmp L004a5df4
    L004a5dee:
            mov dword ptr [ecx + gGuarantee_list+0x30], eax
    L004a5df4:
            mov esi, dword ptr [esp + 0x14]
            inc edx
            mov dword ptr [ecx + gGuarantee_list+0x24], esi
            mov esi, dword ptr [esp + 0x18]
            mov dword ptr [ecx + gGuarantee_list+0x28], esi
            mov dword ptr [ecx + gGuarantee_list+0x10], eax
            mov dword ptr [gNext_guarantee], edx
    L004a5e15:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
            nop
            nop
            nop
            nop
    }
}
