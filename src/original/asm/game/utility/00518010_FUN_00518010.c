/* Original assembly of FUN_00518010. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00518010
C2_NAKED tU8* C2_HOOK_FASTCALL FUN_00518010(br_pixelmap* pPixelmap) {
    __asm {
            sub esp, 0x24
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push ebp
            mov ebp, dword ptr [gRender_palette]
            push esi
            push edi
            mov edi, ecx
            test eax, eax
            mov dword ptr [esp + 0x14], edi
            jne L0051805c
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L0051805c
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L0051805c:
            mov ecx, dword ptr [gPalette_changed]
            test ecx, ecx
            je L00518072
            cmp dword ptr [gPalette_source], ebp
            je L00518102
    L00518072:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov ebx, eax
    L00518079:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebp + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L005180ba
            dec ecx
            je L005180a0
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L005180dc
    L005180a0:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            jmp L005180d2
    L005180ba:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 6
            and eax, 0x7c00
            and edx, 0x3e0
    L005180d2:
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            or eax, ecx
    L005180dc:
            mov word ptr [ebx], ax
            add esi, 4
            add ebx, 2
            cmp esi, 0x400
            jl L00518079
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebp
    L00518102:
            mov eax, dword ptr [eax + 8]
            xor ecx, ecx
            mov cx, word ptr [edi + 0x34]
            mov dword ptr [esp + 0x30], eax
            add ecx, 0x3d
            mov eax, 0x84210843
            imul ecx
            add edx, ecx
            push 0xfd
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            lea eax, [edx + edx*4]
            lea esi, [eax + eax*4]
            lea esi, [esi + esi*4 + 2]
            push esi
            call BrMemAllocate
            xor edx, edx
            add esp, 8
            mov dx, word ptr [edi + 0x36]
            mov dword ptr [esp + 0x1c], eax
            imul esi, edx
            push 0xfd
            push esi
            call BrMemAllocate
            mov ebp, eax
            mov ax, word ptr [edi + 0x36]
            add esp, 8
            mov ebx, 2
            mov word ptr [ebp], ax
            cmp word ptr [edi + 0x36], 0
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x20], 0
            jbe L005182a6
            jmp L00518188
    L00518184:
            mov edi, dword ptr [esp + 0x14]
    L00518188:
            movsx edx, word ptr [edi + 0x28]
            mov ecx, dword ptr [esp + 0x20]
            mov esi, dword ptr [edi + 8]
            imul ecx, edx
            mov dl, byte ptr [ecx + esi]
            add ecx, esi
            xor eax, eax
            mov ebp, 2
            test dl, dl
            sete al
            mov esi, eax
            mov eax, dword ptr [esp + 0x1c]
            xor edx, edx
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x10], edx
            lea edi, [eax + 2]
    L005181ba:
            cmp edx, 0x3e
            jge L0051820e
            mov ebx, dword ptr [esp + 0x14]
            xor eax, eax
            mov ax, word ptr [ebx + 0x34]
            mov ebx, dword ptr [esp + 0x10]
            cmp ebx, eax
            je L0051820e
            mov al, byte ptr [ecx]
            xor ebx, ebx
            test al, al
            sete bl
            cmp ebx, esi
            mov byte ptr [esp + 0x24], al
            jne L0051820e
            test esi, esi
            jne L00518201
            mov eax, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x30]
            and eax, 0xff
            add ebp, 2
            add edi, 2
            mov ax, word ptr [ebx + eax*2]
            mov word ptr [edi - 2], ax
    L00518201:
            mov eax, dword ptr [esp + 0x10]
            inc ecx
            inc edx
            inc eax
            mov dword ptr [esp + 0x10], eax
            jmp L005181ba
    L0051820e:
            test esi, esi
            je L00518219
            shl dl, 1
            mov byte ptr [edi - 1], dl
            jmp L0051822b
    L00518219:
            mov al, dl
            mov bl, 0xfe
            mov esi, dword ptr [esp + 0x1c]
            imul bl
            add edx, edx
            sub esi, edx
            mov byte ptr [esi + ebp - 1], al
    L0051822b:
            mov dl, byte ptr [esp + 0x24]
            xor eax, eax
            test dl, dl
            mov ebx, dword ptr [esp + 0x14]
            sete al
            mov esi, eax
            mov eax, dword ptr [esp + 0x18]
            xor edx, edx
            inc eax
            mov dword ptr [esp + 0x18], eax
            xor eax, eax
            mov ax, word ptr [ebx + 0x34]
            mov ebx, dword ptr [esp + 0x10]
            cmp ebx, eax
            je L0051825c
            inc ebp
            inc edi
            jmp L005181ba
    L0051825c:
            mov esi, dword ptr [esp + 0x1c]
            mov cl, byte ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x2c]
            mov byte ptr [esi], cl
            mov ecx, ebp
            mov eax, ecx
            lea edi, [edx + ebx]
            shr ecx, 2
            rep movsd
            mov edx, dword ptr [esp + 0x14]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x20]
            and ecx, 3
            rep movsb
            xor ecx, ecx
            add ebx, ebp
            mov cx, word ptr [edx + 0x36]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x20], eax
            jl L00518184
            mov ebp, dword ptr [esp + 0x2c]
    L005182a6:
            push 0xfd
            push ebx
            call BrMemAllocate
            mov ecx, ebx
            mov dword ptr [esp + 0x38], eax
            mov edi, eax
            mov eax, ecx
            mov esi, ebp
            add esp, 8
            shr ecx, 2
            rep movsd
            mov ecx, eax
            push ebp
            and ecx, 3
            rep movsb
            call BrMemFree
            mov eax, dword ptr [esp + 0x34]
            add esp, 4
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
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
