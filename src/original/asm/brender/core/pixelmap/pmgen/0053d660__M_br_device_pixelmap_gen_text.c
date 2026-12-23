/* Original assembly of _M_br_device_pixelmap_gen_text. pmgen.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053d660
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_gen_text(br_device_pixelmap* self, br_point* point, br_font* font, const char* text, br_uint_32 colour) {
    __asm {
            sub esp, 0x18
            mov edx, dword ptr [esp + 0x20]
            push ebx
            mov ecx, dword ptr [edx]
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x28]
            mov eax, dword ptr [edx + 4]
            push edi
            mov edi, dword ptr [esp + 0x34]
            movsx ebp, word ptr [esi + 0x38]
            add ebp, ecx
            movsx ecx, word ptr [esi + 0x3a]
            add ecx, eax
            xor eax, eax
            mov ax, word ptr [edi + 6]
            mov ebx, eax
            neg ebx
            cmp ecx, ebx
            jle L0053d7f8
            xor ebx, ebx
            mov bx, word ptr [esi + 0x36]
            cmp ecx, ebx
            jge L0053d7f8
            xor ecx, ecx
            mov cx, word ptr [esi + 0x34]
            cmp ebp, ecx
            jge L0053d7f8
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x24], eax
            mov al, byte ptr [edi]
            mov dword ptr [esp + 0x10], ecx
            xor ecx, ecx
            test al, 1
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x1c], ecx
            je L0053d76d
            mov eax, dword ptr [esp + 0x38]
            mov al, byte ptr [eax]
            test al, al
            je L0053d7f8
    L0053d6e5:
            mov ecx, dword ptr [edi + 0xc]
            movsx ebx, al
            movsx ecx, byte ptr [ebx + ecx]
            mov dword ptr [esp + 0x20], ecx
            lea eax, [ecx + 7]
            cdq
            and edx, 7
            add eax, edx
            lea edx, [ebp + ecx]
            sar eax, 3
            test edx, edx
            jle L0053d736
            mov edx, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esi]
            push edx
            lea edx, [esp + 0x1c]
            push edx
            push eax
            mov eax, dword ptr [edi + 0x10]
            xor edx, edx
            mov dx, word ptr [eax + ebx*2]
            mov ebx, dword ptr [edi + 0x14]
            add edx, ebx
            lea eax, [esp + 0x1c]
            push edx
            push eax
            push esi
            call dword ptr [ecx + 0xa8]
            mov ecx, dword ptr [esp + 0x38]
            add esp, 0x18
    L0053d736:
            mov edx, dword ptr [esp + 0x10]
            lea ebp, [ebp + ecx + 1]
            lea eax, [edx + ecx + 1]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x34]
            mov dword ptr [esp + 0x10], eax
            cmp ebp, ecx
            jg L0053d7f8
            mov eax, dword ptr [esp + 0x38]
            inc eax
            mov dword ptr [esp + 0x38], eax
            mov al, byte ptr [eax]
            test al, al
            jne L0053d6e5
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L0053d76d:
            xor ebx, ebx
            mov bx, word ptr [edi + 4]
            mov dword ptr [esp + 0x20], ebx
            lea eax, [ebx + 7]
            cdq
            and edx, 7
            add eax, edx
            mov edx, dword ptr [esp + 0x38]
            sar eax, 3
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x2c], eax
            test cl, cl
            je L0053d7f8
    L0053d791:
            lea edx, [ebp + ebx]
            test edx, edx
            jle L0053d7cf
            mov ebx, dword ptr [esp + 0x3c]
            mov edx, dword ptr [esi]
            push ebx
            lea ebx, [esp + 0x1c]
            push ebx
            push eax
            movsx eax, cl
            mov ecx, dword ptr [edi + 0x10]
            xor ebx, ebx
            mov bx, word ptr [ecx + eax*2]
            mov ecx, dword ptr [edi + 0x14]
            add ebx, ecx
            lea eax, [esp + 0x1c]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa8]
            mov ebx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x44]
            add esp, 0x18
    L0053d7cf:
            mov ecx, dword ptr [esp + 0x10]
            lea ebp, [ebp + ebx + 1]
            lea edx, [ecx + ebx + 1]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x34]
            mov dword ptr [esp + 0x10], edx
            cmp ebp, ecx
            jg L0053d7f8
            mov ecx, dword ptr [esp + 0x38]
            inc ecx
            mov dword ptr [esp + 0x38], ecx
            mov cl, byte ptr [ecx]
            test cl, cl
            jne L0053d791
    L0053d7f8:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x18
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
    }
}
