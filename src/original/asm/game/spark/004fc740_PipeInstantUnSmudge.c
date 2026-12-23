/* Original assembly of PipeInstantUnSmudge. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fc740
void C2_NAKED C2_HOOK_FASTCALL PipeInstantUnSmudge(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0xfb4
            mov eax, dword ptr [gPed_676914]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            cmp eax, ebp
            push edi
            mov dword ptr [esp + 0x1c], ecx
            jne L004fc9a6
            mov edi, dword ptr [ecx + 0xe10]
            xor ebx, ebx
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x10], ebx
            mov esi, dword ptr [edi + 0x18]
            test byte ptr [esi + 0x20], 0x82
            je L004fc9a6
            mov ecx, 0x13
            call ARStartPipingSession
            mov ecx, dword ptr [esi + 0x4c]
            mov dword ptr [esp + 0x18], ebp
            mov dword ptr [esp + 0x14], ebp
            cmp word ptr [ecx + 8], bx
            jbe L004fc876
    L004fc799:
            mov ecx, dword ptr [ecx + 0x18]
            lea eax, [ebp + ebp*8]
            shl eax, 2
            add ecx, eax
            xor edi, edi
            cmp word ptr [ecx + 0x1e], di
            jbe L004fc85c
            lea edx, [esp + ebx*4 + 0x26]
    L004fc7b5:
            mov ecx, dword ptr [ecx + 0x14]
            test dword ptr [ecx + edi*4], 0xff000000
            je L004fc82d
            mov cx, word ptr [esp + 0x18]
            xor ebx, ebx
            mov word ptr [edx - 2], cx
            mov ecx, dword ptr [esi + 0x4c]
            add edx, 4
            mov ecx, dword ptr [ecx + 0x18]
            mov ecx, dword ptr [ecx + eax + 0x14]
            mov bl, byte ptr [ecx + edi*4 + 3]
            neg ebx
            mov word ptr [edx - 4], bx
            mov ecx, dword ptr [esi + 0x4c]
            mov ebx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ecx + 0x18]
            inc ebx
            mov dword ptr [esp + 0x10], ebx
            mov ecx, dword ptr [ecx + eax + 0x14]
            mov dword ptr [ecx + edi*4], 0
            mov cl, byte ptr [esi + 0x20]
            test cl, 0x80
            je L004fc821
            mov ecx, dword ptr [esi + 0x4c]
            mov ecx, dword ptr [ecx + 0x18]
            mov ebp, dword ptr [ecx + eax + 0x18]
            xor ecx, ecx
            mov cx, word ptr [ebp + edi*2]
            mov ebp, dword ptr [esi + 8]
            lea ecx, [ecx + ecx*4]
            mov byte ptr [ebp + ecx*8 + 0x14], 0
    L004fc821:
            cmp ebx, 0x3e8
            jge L004fc853
            mov ebp, dword ptr [esp + 0x14]
    L004fc82d:
            mov ecx, dword ptr [esp + 0x18]
            inc edi
            inc ecx
            xor ebx, ebx
            mov dword ptr [esp + 0x18], ecx
            mov ecx, dword ptr [esi + 0x4c]
            mov ecx, dword ptr [ecx + 0x18]
            add ecx, eax
            mov bx, word ptr [ecx + 0x1e]
            cmp edi, ebx
            jl L004fc7b5
            mov ebx, dword ptr [esp + 0x10]
            jmp L004fc85c
    L004fc853:
            mov edx, dword ptr [esi + 0x4c]
            xor ebp, ebp
            mov bp, word ptr [edx + 8]
    L004fc85c:
            mov ecx, dword ptr [esi + 0x4c]
            xor eax, eax
            inc ebp
            mov ax, word ptr [ecx + 8]
            mov dword ptr [esp + 0x14], ebp
            cmp ebp, eax
            jl L004fc799
            mov edi, dword ptr [esp + 0x20]
    L004fc876:
            test ebx, ebx
            je L004fc892
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [esp + 0x24]
            push ecx
            push ebx
            mov cx, word ptr [eax + 0x80]
            xor edx, edx
            call AddSmudgeToPipingSession
    L004fc892:
            cmp edi, edi
            je L004fc9a1
            mov eax, dword ptr [edi + 0x18]
            xor esi, esi
            xor ebp, ebp
            xor ebx, ebx
            mov edx, dword ptr [eax + 0x4c]
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], esi
            cmp word ptr [edx + 8], si
            jbe L004fc985
    L004fc8b8:
            mov edx, dword ptr [edx + 0x18]
            lea ecx, [esi + esi*8]
            shl ecx, 2
            add edx, ecx
            xor edi, edi
            cmp word ptr [edx + 0x1e], di
            jbe L004fc96b
            lea esi, [esp + ebp*4 + 0x26]
    L004fc8d3:
            mov edx, dword ptr [edx + 0x14]
            test dword ptr [edx + edi*4], 0xff000000
            je L004fc940
            mov word ptr [esi - 2], bx
            mov edx, dword ptr [eax + 0x4c]
            add esi, 4
            mov edx, dword ptr [edx + 0x18]
            mov dx, word ptr [edx + ecx + 0x1e]
            neg dx
            mov word ptr [esi - 4], dx
            mov edx, dword ptr [esp + 0x10]
            inc edx
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [eax + 0x4c]
            mov edx, dword ptr [edx + 0x18]
            mov edx, dword ptr [edx + ecx + 0x14]
            mov dword ptr [edx + edi*4], 0
            mov dl, byte ptr [eax + 0x20]
            test dl, 0x80
            je L004fc936
            mov edx, dword ptr [eax + 0x4c]
            mov edx, dword ptr [edx + 0x18]
            mov ebp, dword ptr [edx + ecx + 0x18]
            xor edx, edx
            mov dx, word ptr [ebp + edi*2]
            mov ebp, dword ptr [eax + 8]
            lea edx, [edx + edx*4]
            mov byte ptr [ebp + edx*8 + 0x14], 0
    L004fc936:
            cmp dword ptr [esp + 0x10], 0x3e8
            jge L004fc95e
    L004fc940:
            mov edx, dword ptr [eax + 0x4c]
            xor ebp, ebp
            inc edi
            inc ebx
            mov edx, dword ptr [edx + 0x18]
            add edx, ecx
            mov bp, word ptr [edx + 0x1e]
            cmp edi, ebp
            jl L004fc8d3
            mov esi, dword ptr [esp + 0x14]
            jmp L004fc96b
    L004fc95e:
            mov edx, dword ptr [eax + 0x4c]
            xor esi, esi
            mov edx, dword ptr [edx + 0x18]
            mov si, word ptr [edx + ecx + 0x1e]
    L004fc96b:
            mov edx, dword ptr [eax + 0x4c]
            mov ebp, dword ptr [esp + 0x10]
            xor ecx, ecx
            inc esi
            mov cx, word ptr [edx + 8]
            mov dword ptr [esp + 0x14], esi
            cmp esi, ecx
            jl L004fc8b8
    L004fc985:
            test ebp, ebp
            je L004fc9a1
            mov eax, dword ptr [esp + 0x1c]
            lea edx, [esp + 0x24]
            push edx
            push ebp
            mov cx, word ptr [eax + 0x80]
            xor edx, edx
            call AddSmudgeToPipingSession
    L004fc9a1:
            call AREndPipingSession
    L004fc9a6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xfb4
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
