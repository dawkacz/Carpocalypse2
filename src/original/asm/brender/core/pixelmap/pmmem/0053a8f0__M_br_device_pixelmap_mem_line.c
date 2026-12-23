/* Original assembly of _M_br_device_pixelmap_mem_line. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053a8f0
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_line(br_device_pixelmap* self, br_point* s, br_point* e, br_uint_32 colour) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            sub esp, 0x2c
            mov ecx, dword ptr [esp + 0x34]
            lea edx, [esp + 0x1c]
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x3c]
            push edi
            push esi
            push eax
            push ecx
            lea eax, [esp + 0x40]
            push edx
            push eax
            call PixelmapLineClip
            add esp, 0x14
            test eax, eax
            je L0053bcb5
            mov edx, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x34]
            xor ecx, ecx
            xor edi, edi
            mov cl, byte ptr [esi + 0x2c]
            mov ebp, dword ptr [esp + 0x30]
            mov di, word ptr [ecx*8 + pmTypeInfo]
            mov ecx, 0
            shr edi, 3
            sub edx, ebx
            setns cl
            dec ecx
            and ecx, 0xfffffffe
            inc ecx
            mov eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x18], eax
            sub ebp, edx
            mov edx, 0
            setns dl
            dec edx
            and edx, 0xfffffffe
            inc edx
            mov dword ptr [esp + 0x40], edx
            imul edx, ebp
            test eax, eax
            mov dword ptr [esp + 0x20], edx
            jne L0053a9be
            test edx, edx
            jne L0053a9be
            mov edx, dword ptr [esp + 0x4c]
            mov eax, dword ptr [esi + 0xc]
            push edx
            push edi
            movsx edx, word ptr [esi + 0x28]
            xor ecx, ecx
            push eax
            mov cx, word ptr [esi + 0x32]
            mov eax, dword ptr [esp + 0x44]
            add ecx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x30]
            imul ecx, edx
            add eax, ebx
            imul eax, edi
            mov edi, dword ptr [esi + 8]
            add ecx, eax
            add ecx, edi
            push ecx
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053a9be:
            sub ecx, dword ptr [esp + 0x40]
            neg ecx
            sbb ecx, ecx
            and ecx, 0xfffffffe
            inc ecx
            cmp edx, eax
            mov dword ptr [esp + 0x10], ecx
            jle L0053aa12
            mov ecx, dword ptr [esp + 0x38]
            mov ebp, dword ptr [esp + 0x2c]
            xor ebx, ecx
            xor eax, edx
            xor ecx, ebx
            xor edx, eax
            mov dword ptr [esp + 0x38], ecx
            xor ebx, ecx
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x34], ebx
            xor ebp, ecx
            mov dword ptr [esp + 0x20], edx
            xor ecx, ebp
            mov dword ptr [esp + 0x44], 1
            xor ebp, ecx
            xor eax, edx
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x18], eax
            jmp L0053aa1e
    L0053aa12:
            mov ebp, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x44], 0
    L0053aa1e:
            cmp ebx, ebp
            jle L0053aa38
            mov ecx, dword ptr [esp + 0x2c]
            mov ebp, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x48], ebx
            mov ebx, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x40], ecx
            jmp L0053aa4c
    L0053aa38:
            mov edx, dword ptr [esp + 0x2c]
            mov ebp, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x40], ebx
            mov ebx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x48], edx
    L0053aa4c:
            lea ecx, [eax - 1]
            mov eax, ecx
            cdq
            and edx, 3
            add eax, edx
            sar eax, 2
            mov dword ptr [esp + 0x24], eax
            mov eax, ecx
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 3
            xor eax, edx
            sub eax, edx
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053aa97
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x40]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebp
            mov cx, word ptr [esi + 0x30]
            jmp L0053aab4
    L0053aa97:
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebp
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x40]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053aab4:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053aafa
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053ab17
    L0053aafa:
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053ab17:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x28]
            add eax, eax
            add esp, 0x10
            mov dword ptr [esp + 0x1c], eax
            sub eax, edx
            shl eax, 1
            mov dword ptr [esp + 0x28], eax
            jns L0053b22f
            mov ecx, dword ptr [esp + 0x1c]
            lea eax, [ecx + ecx]
            mov ecx, edx
            mov dword ptr [esp + 0x20], eax
            sub eax, ecx
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], eax
            test ecx, ecx
            jle L0053aefe
            mov dword ptr [esp + 0x24], ecx
    L0053ab75:
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x48]
            inc ecx
            dec edx
            test eax, eax
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x48], edx
            jge L0053ad38
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053abb2
            xor edx, edx
            mov eax, ecx
            mov dx, word ptr [esi + 0x32]
            movsx ecx, word ptr [esi + 0x28]
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053abc9
    L0053abb2:
            xor edx, edx
            mov eax, ebp
            mov dx, word ptr [esi + 0x32]
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053abc9:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053ac19
            mov eax, dword ptr [esp + 0x40]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            movsx edx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053ac42
    L0053ac19:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x40]
            mov ax, word ptr [esi + 0x32]
            inc ecx
            mov edx, eax
            mov eax, ebp
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053ac42:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053ac81
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053ac9e
    L0053ac81:
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053ac9e:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053acee
            mov eax, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            dec eax
            movsx edx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x48], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebx
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053ad17
    L0053acee:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x48]
            mov ax, word ptr [esi + 0x32]
            dec ecx
            mov edx, eax
            mov eax, ebx
            add eax, edx
            mov dword ptr [esp + 0x48], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053ad17:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x30]
            add esp, 0x10
            jmp L0053aee3
    L0053ad38:
            mov edx, dword ptr [esp + 0x1c]
            cmp eax, edx
            mov eax, dword ptr [esp + 0x44]
            jge L0053bcbf
            test eax, eax
            je L0053ad67
            xor edx, edx
            mov eax, ecx
            mov dx, word ptr [esi + 0x32]
            movsx ecx, word ptr [esi + 0x28]
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053ad7e
    L0053ad67:
            xor edx, edx
            mov eax, ebp
            mov dx, word ptr [esi + 0x32]
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053ad7e:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053add4
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x40]
            movsx edx, word ptr [esi + 0x28]
            add ebp, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053ae03
    L0053add4:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x40]
            mov edx, eax
            mov eax, ebp
            inc ecx
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053ae03:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053ae42
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053ae5f
    L0053ae42:
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053ae5f:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053ae9a
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x10]
            dec eax
            sub ebx, ecx
            mov dword ptr [esp + 0x48], eax
            jmp L0053be14
    L0053ae9a:
            sub ebx, dword ptr [esp + 0x10]
    L0053ae9e:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x48]
            mov ax, word ptr [esi + 0x32]
            dec ecx
            mov edx, eax
            mov eax, ebx
            add eax, edx
            mov dword ptr [esp + 0x48], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053aec7:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x38]
            add esp, 0x10
    L0053aee3:
            mov ecx, dword ptr [esp + 0x18]
            add ecx, eax
            mov eax, dword ptr [esp + 0x24]
            dec eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x24], eax
            mov eax, ecx
            jne L0053ab75
    L0053aefe:
            mov ecx, dword ptr [esp + 0x14]
            test ecx, ecx
            je L0053bcb5
            test eax, eax
            jge L0053b071
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053af43
            mov eax, dword ptr [esp + 0x40]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            movsx edx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053af6c
    L0053af43:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x40]
            mov ax, word ptr [esi + 0x32]
            inc ecx
            mov edx, eax
            mov eax, ebp
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053af6c:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x24]
            add esp, 0x10
            cmp eax, 1
            jle L0053affa
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053afbe
            mov ecx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            movsx edx, word ptr [esi + 0x28]
            lea eax, [ecx + eax + 1]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            add ebp, ecx
            mov ecx, dword ptr [esi + 8]
            imul ebp, edi
            add eax, ebp
            add eax, ecx
            jmp L0053afe7
    L0053afbe:
            movsx eax, word ptr [esi + 0x28]
            xor edx, edx
            xor ecx, ecx
            mov dx, word ptr [esi + 0x32]
            mov cx, word ptr [esi + 0x30]
            add ebp, edx
            mov edx, dword ptr [esp + 0x40]
            imul ebp, eax
            lea eax, [edx + ecx + 1]
            imul eax, edi
            add ebp, eax
            mov eax, dword ptr [esi + 8]
            add ebp, eax
            mov eax, ebp
    L0053afe7:
            mov ecx, dword ptr [esp + 0x4c]
            mov edx, dword ptr [esi + 0xc]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
    L0053affa:
            cmp dword ptr [esp + 0x14], 2
            jle L0053bcb5
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b03e
            mov ecx, dword ptr [esp + 0x48]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            movsx edx, word ptr [esi + 0x28]
            lea eax, [ecx + eax - 1]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            add ebx, ecx
            mov ecx, dword ptr [esi + 8]
            imul ebx, edi
            add eax, ebx
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            jmp L0053bca7
    L0053b03e:
            movsx eax, word ptr [esi + 0x28]
            xor edx, edx
            xor ecx, ecx
            mov dx, word ptr [esi + 0x32]
            mov cx, word ptr [esi + 0x30]
            add ebx, edx
            mov edx, dword ptr [esp + 0x48]
            imul ebx, eax
            lea eax, [edx + ecx - 1]
            mov ecx, dword ptr [esp + 0x4c]
            imul eax, edi
            add ebx, eax
            mov eax, dword ptr [esi + 8]
            add ebx, eax
            push ecx
            mov eax, ebx
            jmp L0053bca7
    L0053b071:
            mov ecx, dword ptr [esp + 0x1c]
            cmp eax, ecx
            mov eax, dword ptr [esp + 0x44]
            jge L0053b0c3
            test eax, eax
            je L0053b0ad
            mov eax, dword ptr [esp + 0x40]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            movsx edx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b983
    L0053b0ad:
            mov ecx, dword ptr [esp + 0x40]
            inc ecx
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov dword ptr [esp + 0x40], ecx
            mov edx, eax
            jmp L0053b96b
    L0053b0c3:
            test eax, eax
            je L0053b0ef
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x40]
            movsx ecx, word ptr [esi + 0x28]
            add ebp, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            inc eax
            mov dword ptr [esp + 0x40], eax
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053b115
    L0053b0ef:
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x40]
            mov eax, ebp
            add eax, edx
            inc ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dword ptr [esp + 0x40], ecx
            mov dx, word ptr [esi + 0x30]
    L0053b115:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x24]
            add esp, 0x10
            cmp eax, 1
            jle L0053b1aa
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b16e
            mov ecx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            movsx edx, word ptr [esi + 0x28]
            lea eax, [ecx + eax + 1]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            add ebp, ecx
            mov ecx, dword ptr [esi + 8]
            imul ebp, edi
            add eax, ebp
            add eax, ecx
            jmp L0053b197
    L0053b16e:
            movsx eax, word ptr [esi + 0x28]
            xor edx, edx
            xor ecx, ecx
            mov dx, word ptr [esi + 0x32]
            mov cx, word ptr [esi + 0x30]
            add ebp, edx
            mov edx, dword ptr [esp + 0x40]
            imul ebp, eax
            lea eax, [edx + ecx + 1]
            imul eax, edi
            add ebp, eax
            mov eax, dword ptr [esi + 8]
            add ebp, eax
            mov eax, ebp
    L0053b197:
            mov ecx, dword ptr [esp + 0x4c]
            mov edx, dword ptr [esi + 0xc]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
    L0053b1aa:
            cmp dword ptr [esp + 0x14], 2
            jle L0053bcb5
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b1e5
            mov ebp, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x48]
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [esi + 0x30]
            mov cx, word ptr [esi + 0x32]
            sub ebx, ebp
            add ebx, eax
            lea eax, [edx + ecx - 1]
            movsx ecx, word ptr [esi + 0x28]
            imul ebx, edi
            imul eax, ecx
            jmp L0053b20b
    L0053b1e5:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            sub ebx, eax
            movsx eax, word ptr [esi + 0x28]
            xor ecx, ecx
            add ebx, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, dword ptr [esp + 0x48]
            imul ebx, eax
            lea eax, [edx + ecx - 1]
            imul eax, edi
    L0053b20b:
            mov ecx, dword ptr [esp + 0x4c]
            mov edx, dword ptr [esi + 0xc]
            add ebx, eax
            mov eax, dword ptr [esi + 8]
            push ecx
            add ebx, eax
            push edi
            push edx
            push ebx
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053b22f:
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x18]
            sub eax, edx
            shl eax, 1
            mov ecx, eax
            mov dword ptr [esp + 0x1c], ecx
            lea eax, [ecx + ecx]
            mov dword ptr [esp + 0x20], eax
            add eax, edx
            mov edx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], eax
            test edx, edx
            jle L0053b797
            mov dword ptr [esp + 0x24], edx
            jmp L0053b264
    L0053b260:
            mov eax, dword ptr [esp + 0x18]
    L0053b264:
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x48]
            inc ecx
            dec edx
            test eax, eax
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x48], edx
            jle L0053b455
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b2a9
            mov edx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, edx
            mov edx, eax
            mov eax, ecx
            movsx ecx, word ptr [esi + 0x28]
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053b2c6
    L0053b2a9:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            add ebp, eax
            mov eax, ebp
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053b2c6:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b31c
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x40]
            movsx edx, word ptr [esi + 0x28]
            add ebp, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b34b
    L0053b31c:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x40]
            mov edx, eax
            mov eax, ebp
            inc ecx
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b34b:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            mov eax, dword ptr [esp + 0x10]
            je L0053b390
            movsx edx, word ptr [esi + 0x28]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053b3af
    L0053b390:
            movsx edx, word ptr [esi + 0x28]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053b3af:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b405
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x48]
            movsx edx, word ptr [esi + 0x28]
            sub ebx, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            dec eax
            mov dword ptr [esp + 0x48], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebx
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b434
    L0053b405:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            sub ebx, ecx
            mov ecx, dword ptr [esp + 0x48]
            mov edx, eax
            mov eax, ebx
            dec ecx
            add eax, edx
            mov dword ptr [esp + 0x48], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b434:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x30]
            add esp, 0x10
            jmp L0053b776
    L0053b455:
            mov edx, dword ptr [esp + 0x1c]
            cmp eax, edx
            mov eax, dword ptr [esp + 0x44]
            jge L0053b5c0
            test eax, eax
            je L0053b484
            xor edx, edx
            mov eax, ecx
            mov dx, word ptr [esi + 0x32]
            movsx ecx, word ptr [esi + 0x28]
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053b49b
    L0053b484:
            xor edx, edx
            mov eax, ebp
            mov dx, word ptr [esi + 0x32]
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053b49b:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b4f1
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x40]
            movsx edx, word ptr [esi + 0x28]
            add ebp, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b520
    L0053b4f1:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x40]
            mov edx, eax
            mov eax, ebp
            inc ecx
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b520:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b55f
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053b57c
    L0053b55f:
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053b57c:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b5b7
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x10]
            dec eax
            sub ebx, ecx
            mov dword ptr [esp + 0x48], eax
            jmp L0053b711
    L0053b5b7:
            sub ebx, dword ptr [esp + 0x10]
            jmp L0053b731
    L0053b5c0:
            test eax, eax
            je L0053b5e7
            mov edx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, edx
            mov edx, eax
            mov eax, ecx
            movsx ecx, word ptr [esi + 0x28]
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053b604
    L0053b5e7:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            add ebp, eax
            mov eax, ebp
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053b604:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b654
            mov eax, dword ptr [esp + 0x40]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            movsx edx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b67d
    L0053b654:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x40]
            mov ax, word ptr [esi + 0x32]
            inc ecx
            mov edx, eax
            mov eax, ebp
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b67d:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            mov eax, dword ptr [esp + 0x10]
            je L0053b6c2
            movsx edx, word ptr [esi + 0x28]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053b6e1
    L0053b6c2:
            movsx edx, word ptr [esi + 0x28]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053b6e1:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053b731
            mov eax, dword ptr [esp + 0x48]
            dec eax
            mov dword ptr [esp + 0x48], eax
    L0053b711:
            movsx edx, word ptr [esi + 0x28]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            add eax, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            mov edx, ebx
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b75a
    L0053b731:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x48]
            mov ax, word ptr [esi + 0x32]
            dec ecx
            mov edx, eax
            mov eax, ebx
            add eax, edx
            mov dword ptr [esp + 0x48], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b75a:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x38]
            add esp, 0x10
    L0053b776:
            mov ecx, dword ptr [esp + 0x18]
            add ecx, eax
            mov eax, dword ptr [esp + 0x24]
            dec eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x24], eax
            jne L0053b260
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x18]
    L0053b797:
            mov edx, dword ptr [esp + 0x14]
            test edx, edx
            je L0053bcb5
            test eax, eax
            jle L0053b92a
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b7e2
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x40]
            movsx edx, word ptr [esi + 0x28]
            add ebp, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053b811
    L0053b7e2:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x40]
            mov edx, eax
            mov eax, ebp
            inc ecx
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b811:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x24]
            add esp, 0x10
            cmp eax, 1
            jle L0053b8a5
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b864
            mov eax, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            add eax, ebp
            xor edx, edx
            add eax, ecx
            mov dx, word ptr [esi + 0x32]
            mov ecx, dword ptr [esp + 0x40]
            imul eax, edi
            lea edx, [ecx + edx + 1]
            movsx ecx, word ptr [esi + 0x28]
            imul edx, ecx
            add eax, edx
            jmp L0053b88d
    L0053b864:
            mov edx, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            lea eax, [edx + ebp]
            movsx edx, word ptr [esi + 0x28]
            add eax, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            mov edx, dword ptr [esp + 0x40]
            lea ecx, [edx + ecx + 1]
            imul ecx, edi
            add eax, ecx
    L0053b88d:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esp + 0x4c]
            add eax, ecx
            mov ecx, dword ptr [esi + 0xc]
            push edx
            push edi
            push ecx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
    L0053b8a5:
            cmp dword ptr [esp + 0x14], 2
            jle L0053bcb5
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b8e0
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x48]
            sub ebx, eax
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebx, edx
            imul ebx, edi
            lea edx, [ecx + eax - 1]
            movsx eax, word ptr [esi + 0x28]
            imul edx, eax
            jmp L0053b906
    L0053b8e0:
            mov ebp, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            sub ebx, ebp
            movsx edx, word ptr [esi + 0x28]
            xor eax, eax
            add ebx, ecx
            mov ax, word ptr [esi + 0x30]
            mov ecx, dword ptr [esp + 0x48]
            imul ebx, edx
            lea edx, [ecx + eax - 1]
            imul edx, edi
    L0053b906:
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0xc]
            add ebx, edx
            add ebx, eax
            mov eax, dword ptr [esp + 0x4c]
            push eax
            push edi
            push ecx
            push ebx
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053b92a:
            cmp eax, ecx
            mov eax, dword ptr [esp + 0x44]
            jge L0053bab4
            test eax, eax
            je L0053b95c
            mov eax, dword ptr [esp + 0x40]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            inc eax
            movsx ecx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x40], eax
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053b97c
    L0053b95c:
            mov ecx, dword ptr [esp + 0x40]
            inc ecx
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            mov dword ptr [esp + 0x40], ecx
    L0053b96b:
            mov eax, ebp
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053b97c:
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053b983:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x24]
            add esp, 0x10
            cmp eax, 1
            jle L0053ba17
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053b9d6
            mov eax, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            add eax, ebp
            xor edx, edx
            add eax, ecx
            mov dx, word ptr [esi + 0x32]
            mov ecx, dword ptr [esp + 0x40]
            imul eax, edi
            lea edx, [ecx + edx + 1]
            movsx ecx, word ptr [esi + 0x28]
            imul edx, ecx
            add eax, edx
            jmp L0053b9ff
    L0053b9d6:
            mov edx, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            lea eax, [edx + ebp]
            movsx edx, word ptr [esi + 0x28]
            add eax, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            mov edx, dword ptr [esp + 0x40]
            lea ecx, [edx + ecx + 1]
            imul ecx, edi
            add eax, ecx
    L0053b9ff:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esp + 0x4c]
            add eax, ecx
            mov ecx, dword ptr [esi + 0xc]
            push edx
            push edi
            push ecx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
    L0053ba17:
            cmp dword ptr [esp + 0x14], 2
            jle L0053bcb5
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053ba6e
            mov eax, dword ptr [esp + 0x48]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            movsx ecx, word ptr [esi + 0x28]
            lea eax, [eax + edx - 1]
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            imul eax, ecx
            add ebx, edx
            mov ecx, dword ptr [esi + 8]
            imul ebx, edi
            mov edx, dword ptr [esp + 0x4c]
            add eax, ebx
            add eax, ecx
            mov ecx, dword ptr [esi + 0xc]
            push edx
            push edi
            push ecx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053ba6e:
            movsx ecx, word ptr [esi + 0x28]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [esi + 0x32]
            mov dx, word ptr [esi + 0x30]
            add ebx, eax
            mov eax, dword ptr [esp + 0x48]
            imul ebx, ecx
            lea ecx, [eax + edx - 1]
            mov eax, dword ptr [esi + 8]
            imul ecx, edi
            mov edx, dword ptr [esp + 0x4c]
            add ebx, ecx
            mov ecx, dword ptr [esi + 0xc]
            add ebx, eax
            push edx
            mov eax, ebx
            push edi
            push ecx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053bab4:
            test eax, eax
            je L0053bae0
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x40]
            movsx ecx, word ptr [esi + 0x28]
            add ebp, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            inc eax
            mov dword ptr [esp + 0x40], eax
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053bb06
    L0053bae0:
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x40]
            mov eax, ebp
            add eax, edx
            inc ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dword ptr [esp + 0x40], ecx
            mov dx, word ptr [esi + 0x30]
    L0053bb06:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x24]
            add esp, 0x10
            cmp eax, 1
            jle L0053bb9d
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0053bb5f
            mov ecx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            movsx edx, word ptr [esi + 0x28]
            lea eax, [ecx + eax + 1]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            add ebp, ecx
            mov ecx, dword ptr [esi + 8]
            imul ebp, edi
            add eax, ebp
            add eax, ecx
            jmp L0053bb88
    L0053bb5f:
            movsx eax, word ptr [esi + 0x28]
            xor edx, edx
            xor ecx, ecx
            mov dx, word ptr [esi + 0x32]
            mov cx, word ptr [esi + 0x30]
            add ebp, edx
            mov edx, dword ptr [esp + 0x40]
            imul ebp, eax
            lea eax, [edx + ecx + 1]
            imul eax, edi
            add ebp, eax
            mov eax, dword ptr [esi + 8]
            add ebp, eax
            mov eax, ebp
    L0053bb88:
            mov ebp, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esi + 0xc]
            push ebp
            push edi
            push ecx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
            jmp L0053bba1
    L0053bb9d:
            mov ebp, dword ptr [esp + 0x4c]
    L0053bba1:
            cmp dword ptr [esp + 0x14], 2
            jle L0053bcb5
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x18]
            cmp eax, edx
            mov eax, dword ptr [esp + 0x44]
            jle L0053bc50
            test eax, eax
            je L0053bc0a
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x48]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x30]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            add ebx, eax
            imul ebx, edi
            lea eax, [edx + ecx - 1]
            push ebp
            movsx ecx, word ptr [esi + 0x28]
            imul eax, ecx
            mov ecx, dword ptr [esi + 0xc]
            add ebx, eax
            mov eax, dword ptr [esi + 8]
            push edi
            add ebx, eax
            push ecx
            push ebx
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053bc0a:
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            sub ebx, ecx
            movsx eax, word ptr [esi + 0x28]
            xor ecx, ecx
            add ebx, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, dword ptr [esp + 0x48]
            imul ebx, eax
            lea eax, [edx + ecx - 1]
            mov ecx, dword ptr [esi + 0xc]
            imul eax, edi
            add ebx, eax
            mov eax, dword ptr [esi + 8]
            push ebp
            add ebx, eax
            push edi
            push ecx
            push ebx
            call pm_mem_set_colour
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0053bc50:
            test eax, eax
            je L0053bc7d
            mov eax, dword ptr [esp + 0x48]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            movsx ecx, word ptr [esi + 0x28]
            lea eax, [eax + edx - 1]
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            imul eax, ecx
            add ebx, edx
            mov ecx, dword ptr [esi + 8]
            imul ebx, edi
            add eax, ebx
            add eax, ecx
            jmp L0053bca6
    L0053bc7d:
            movsx ecx, word ptr [esi + 0x28]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [esi + 0x32]
            mov dx, word ptr [esi + 0x30]
            add ebx, eax
            mov eax, dword ptr [esp + 0x48]
            imul ebx, ecx
            lea ecx, [eax + edx - 1]
            mov eax, dword ptr [esi + 8]
            imul ecx, edi
            add ebx, ecx
            add ebx, eax
            mov eax, ebx
    L0053bca6:
            push ebp
    L0053bca7:
            mov edx, dword ptr [esi + 0xc]
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            add esp, 0x10
    L0053bcb5:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x2c
            ret
    L0053bcbf:
            test eax, eax
            je L0053bce6
            mov edx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add ebp, edx
            mov edx, eax
            mov eax, ecx
            movsx ecx, word ptr [esi + 0x28]
            add eax, edx
            imul eax, ecx
            xor edx, edx
            mov ecx, ebp
            mov dx, word ptr [esi + 0x30]
            jmp L0053bd03
    L0053bce6:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            add ebp, eax
            mov eax, ebp
            add eax, edx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
    L0053bd03:
            add ecx, edx
            mov edx, dword ptr [esi + 0xc]
            imul ecx, edi
            add eax, ecx
            mov ecx, dword ptr [esi + 8]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053bd53
            mov eax, dword ptr [esp + 0x40]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            inc eax
            movsx edx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x40], eax
            add eax, ecx
            xor ecx, ecx
            imul eax, edx
            mov cx, word ptr [esi + 0x30]
            mov edx, ebp
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053bd7c
    L0053bd53:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x40]
            mov ax, word ptr [esi + 0x32]
            inc ecx
            mov edx, eax
            mov eax, ebp
            add eax, edx
            mov dword ptr [esp + 0x40], ecx
            movsx edx, word ptr [esi + 0x28]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add ecx, edx
            imul ecx, edi
            add eax, ecx
    L0053bd7c:
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            mov eax, dword ptr [esp + 0x10]
            je L0053bdc1
            movsx edx, word ptr [esi + 0x28]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x48]
            add eax, ecx
            imul eax, edx
            xor ecx, ecx
            mov edx, ebx
            mov cx, word ptr [esi + 0x30]
            jmp L0053bde0
    L0053bdc1:
            movsx edx, word ptr [esi + 0x28]
            sub ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ecx, eax
            mov eax, ebx
            add eax, ecx
            imul eax, edx
            mov edx, dword ptr [esp + 0x48]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
    L0053bde0:
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            imul edx, edi
            add eax, edx
            mov edx, dword ptr [esi + 0xc]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            push edi
            push edx
            push eax
            call pm_mem_set_colour
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x10
            test eax, eax
            je L0053ae9e
            mov eax, dword ptr [esp + 0x48]
            dec eax
            mov dword ptr [esp + 0x48], eax
    L0053be14:
            movsx edx, word ptr [esi + 0x28]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            add eax, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            imul eax, edx
            mov edx, ebx
            add edx, ecx
            imul edx, edi
            add eax, edx
            jmp L0053aec7
    }
}
