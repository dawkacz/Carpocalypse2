/* Original assembly of DRPixelmapCopy. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00517d90
void C2_NAKED C2_HOOK_FASTCALL DRPixelmapCopy(br_pixelmap* dst, br_pixelmap* src) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x10], edx
            mov cl, byte ptr [edx + 0x2c]
            mov al, byte ptr [edi + 0x2c]
            cmp al, cl
            je L00517f00
            cmp al, 3
            je L00517f0a
            cmp cl, 3
            jne L00517f0a
            mov eax, dword ptr [g16bit_palette]
            mov ebp, dword ptr [gCurrent_palette]
            test eax, eax
            jne L00517df9
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L00517df9
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L00517df9:
            mov ecx, dword ptr [gPalette_changed]
            test ecx, ecx
            je L00517e0f
            cmp dword ptr [gPalette_source], ebp
            je L00517e9f
    L00517e0f:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov ebx, eax
    L00517e16:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebp + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L00517e57
            dec ecx
            je L00517e3d
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L00517e79
    L00517e3d:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            jmp L00517e6f
    L00517e57:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 6
            and eax, 0x7c00
            and edx, 0x3e0
    L00517e6f:
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            or eax, ecx
    L00517e79:
            mov word ptr [ebx], ax
            add esi, 4
            add ebx, 2
            cmp esi, 0x400
            jl L00517e16
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebp
    L00517e9f:
            mov ebx, dword ptr [eax + 8]
            xor ebp, ebp
            cmp word ptr [edi + 0x36], bp
            jbe L00517f0a
    L00517eaa:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, ebp
            movsx edx, word ptr [ecx + 0x28]
            imul eax, edx
            mov edx, dword ptr [ecx + 8]
            movsx ecx, word ptr [edi + 0x28]
            add eax, edx
            mov edx, ebp
            imul edx, ecx
            mov ecx, dword ptr [edi + 8]
            add edx, ecx
            xor ecx, ecx
            cmp word ptr [edi + 0x34], cx
            jbe L00517eef
            mov esi, edx
    L00517ed4:
            xor edx, edx
            add esi, 2
            mov dl, byte ptr [eax + ecx]
            inc ecx
            mov dx, word ptr [ebx + edx*2]
            mov word ptr [esi - 2], dx
            xor edx, edx
            mov dx, word ptr [edi + 0x34]
            cmp ecx, edx
            jl L00517ed4
    L00517eef:
            xor eax, eax
            inc ebp
            mov ax, word ptr [edi + 0x36]
            cmp ebp, eax
            jl L00517eaa
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00517f00:
            push edx
            push edi
            call BrPixelmapCopy
            add esp, 8
    L00517f0a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
