/* Original assembly of LoadTiffPixelmap. loadtif.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00485130
C2_NAKED br_pixelmap* C2_HOOK_FASTCALL LoadTiffPixelmap(const char* path, int flags) {
    __asm {
            sub esp, 0x28
            mov dword ptr [esp + 0x10], edx
            push edi
            mov edx, 0x65723c
            call TIFFOpen
            mov edi, eax
            test edi, edi
            mov dword ptr [esp + 0x10], edi
            jne L00485151
            pop edi
            add esp, 0x28
            ret
    L00485151:
            push esi
            push ebp
            lea eax, [esp + 0x12]
            push ebx
            push eax
            push 0x106
            push edi
            call TIFFGetField
            mov ax, word ptr [esp + 0x22]
            add esp, 0xc
            cmp ax, 2
            jne L0048536b
            lea ecx, [esp + 0x20]
            push ecx
            push 0x101
            push edi
            call TIFFGetField
            add esp, 0xc
            lea edx, [esp + 0x18]
            push edx
            push 0x100
            push edi
            call TIFFGetField
            add esp, 0xc
            lea eax, [esp + 0x10]
            push eax
            push 0x115
            push edi
            call TIFFGetFieldDefaulted
            mov ax, word ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x24]
            sub ax, 3
            add esp, 0xc
            neg ax
            sbb eax, eax
            push 0
            and eax, 0xd
            push 0
            push ecx
            add eax, 5
            push edx
            push eax
            call BrPixelmapAllocate
            mov ebx, eax
            add esp, 0x14
            test ebx, ebx
            mov dword ptr [esp + 0x24], ebx
            je L00485571
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [esp + 0x28], ecx
            mov ecx, edi
            call TIFFScanlineSize
            mov ecx, eax
            call _TIFFmalloc
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x2c], esi
            jne L00485225
            push ebx
            call BrPixelmapFree
            mov ecx, dword ptr [esp + 0x20]
            add esp, 4
            xor ebp, ebp
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L00485225:
            mov eax, dword ptr [esp + 0x20]
            xor ebx, ebx
            test eax, eax
            jbe L00485325
            jmp L00485239
    L00485235:
            mov edi, dword ptr [esp + 0x1c]
    L00485239:
            push 0
            push ebx
            mov edx, esi
            mov ecx, edi
            call TIFFReadScanline
            test eax, eax
            jle L00485325
            cmp word ptr [esp + 0x10], 3
            jne L004852b0
            mov eax, dword ptr [esp + 0x18]
            xor edi, edi
            test eax, eax
            jbe L00485318
            lea ecx, [esi + 2]
    L00485266:
            xor eax, eax
            xor edx, edx
            mov al, byte ptr [ecx - 2]
            mov dl, byte ptr [ecx - 1]
            shr eax, 3
            mov esi, edx
            xor edx, edx
            mov dl, byte ptr [ecx]
            add ecx, 3
            shr esi, 2
            shl eax, 6
            or eax, esi
            mov esi, ebx
            shr edx, 3
            shl eax, 5
            or eax, edx
            mov edx, dword ptr [esp + 0x24]
            movsx edx, word ptr [edx + 0x28]
            imul esi, edx
            mov edx, dword ptr [esp + 0x28]
            shr esi, 1
            add esi, edi
            inc edi
            mov word ptr [edx + esi*2], ax
            mov eax, dword ptr [esp + 0x18]
            cmp edi, eax
            jb L00485266
            jmp L00485314
    L004852b0:
            mov eax, dword ptr [esp + 0x18]
            xor ebp, ebp
            test eax, eax
            jbe L00485318
            lea ecx, [esi + 2]
    L004852bd:
            xor eax, eax
            xor edx, edx
            mov al, byte ptr [ecx - 1]
            mov dl, byte ptr [ecx - 2]
            mov esi, eax
            xor eax, eax
            mov al, byte ptr [ecx]
            add ecx, 4
            mov edi, eax
            xor eax, eax
            mov al, byte ptr [ecx - 3]
            shr eax, 4
            shr edx, 4
            shl eax, 4
            or eax, edx
            mov edx, dword ptr [esp + 0x24]
            shr esi, 4
            movsx edx, word ptr [edx + 0x28]
            shl eax, 4
            or eax, esi
            mov esi, ebx
            imul esi, edx
            mov edx, dword ptr [esp + 0x28]
            shr esi, 1
            shr edi, 4
            shl eax, 4
            add esi, ebp
            or eax, edi
            inc ebp
            mov word ptr [edx + esi*2], ax
            mov eax, dword ptr [esp + 0x18]
            cmp ebp, eax
            jb L004852bd
    L00485314:
            mov esi, dword ptr [esp + 0x2c]
    L00485318:
            mov eax, dword ptr [esp + 0x20]
            inc ebx
            cmp ebx, eax
            jb L00485235
    L00485325:
            mov ecx, esi
            call _TIFFfree
            cmp ebx, dword ptr [esp + 0x20]
            je L00485354
            mov eax, dword ptr [esp + 0x24]
            push eax
            call BrPixelmapFree
            mov ecx, dword ptr [esp + 0x20]
            add esp, 4
            xor ebp, ebp
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L00485354:
            mov ecx, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [esp + 0x24]
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L0048536b:
            cmp ax, 3
            jne L00485571
            lea ecx, [esp + 0x10]
            push ecx
            push 0x101
            push edi
            call TIFFGetField
            add esp, 0xc
            lea edx, [esp + 0x24]
            push edx
            push 0x100
            push edi
            call TIFFGetField
            add esp, 0xc
            lea eax, [esp + 0x2c]
            push eax
            push 0x115
            push edi
            call TIFFGetFieldDefaulted
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x30]
            add esp, 0xc
            push 0
            push 0
            push ecx
            push edx
            push 3
            call BrPixelmapAllocate
            mov ebp, eax
            add esp, 0x14
            test ebp, ebp
            je L00485571
            mov esi, dword ptr [ebp + 8]
            cmp word ptr [esp + 0x2c], 1
            mov dword ptr [esp + 0x28], esi
            jne L0048541a
            mov eax, dword ptr [esp + 0x10]
            xor edi, edi
            test eax, eax
            jbe L004854bf
    L004853ed:
            movsx eax, word ptr [ebp + 0x28]
            mov edx, edi
            mov ecx, dword ptr [esp + 0x1c]
            imul edx, eax
            push 0
            push edi
            add edx, esi
            call TIFFReadScanline
            test eax, eax
            jle L004854bf
            mov eax, dword ptr [esp + 0x10]
            inc edi
            cmp edi, eax
            jb L004853ed
            jmp L004854bf
    L0048541a:
            mov ecx, edi
            call TIFFScanlineSize
            mov ecx, eax
            call _TIFFmalloc
            mov esi, eax
            test esi, esi
            jne L0048544c
            push ebp
            call BrPixelmapFree
            mov ecx, dword ptr [esp + 0x20]
            add esp, 4
            xor ebp, ebp
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L0048544c:
            mov eax, dword ptr [esp + 0x10]
            xor edi, edi
            test eax, eax
            jbe L004854b8
    L00485456:
            mov ecx, dword ptr [esp + 0x1c]
            push 0
            push edi
            mov edx, esi
            call TIFFReadScanline
            test eax, eax
            jle L004854b8
            mov ecx, dword ptr [esp + 0x24]
            xor eax, eax
            test ecx, ecx
            jbe L004854af
    L00485472:
            mov ecx, dword ptr [esp + 0x2c]
            and ecx, 0xffff
            imul ecx, eax
            lea edx, [ecx + esi]
            mov cl, byte ptr [ecx + esi + 1]
            cmp cl, 0x80
            jae L0048548f
            xor ecx, ecx
            jmp L00485493
    L0048548f:
            xor ecx, ecx
            mov cl, byte ptr [edx]
    L00485493:
            movsx edx, word ptr [ebp + 0x28]
            mov ebx, edi
            imul ebx, edx
            mov edx, dword ptr [esp + 0x28]
            add ebx, edx
            inc eax
            mov byte ptr [ebx + eax - 1], cl
            mov ecx, dword ptr [esp + 0x24]
            cmp eax, ecx
            jb L00485472
    L004854af:
            mov eax, dword ptr [esp + 0x10]
            inc edi
            cmp edi, eax
            jb L00485456
    L004854b8:
            mov ecx, esi
            call _TIFFfree
    L004854bf:
            cmp edi, dword ptr [esp + 0x10]
            je L004854e3
            push ebp
            call BrPixelmapFree
            mov ecx, dword ptr [esp + 0x20]
            add esp, 4
            xor ebp, ebp
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L004854e3:
            lea eax, [esp + 0x18]
            lea ecx, [esp + 0x30]
            push eax
            mov eax, dword ptr [esp + 0x20]
            lea edx, [esp + 0x38]
            push ecx
            push edx
            push 0x140
            push eax
            call TIFFGetField
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x2c]
            add esp, 0x14
            push ecx
            mov ecx, dword ptr [esp + 0x38]
            push edx
            mov edx, dword ptr [esp + 0x38]
            call CreatePalettePixelmapFromRGBChannels
            test eax, eax
            mov dword ptr [ebp + 0x10], eax
            jne L00485540
            push ebp
            call BrPixelmapFree
            mov ecx, dword ptr [esp + 0x20]
            add esp, 4
            xor ebp, ebp
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L00485540:
            push offset gMatchString_00657230
            push ebp
            call BrResStrDup
            add esp, 8
            mov dword ptr [ebp + 4], eax
            mov eax, dword ptr [ebp + 0x10]
            push eax
            push ebp
            call BrResAdd
            mov ecx, dword ptr [esp + 0x24]
            add esp, 8
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
            ret
    L00485571:
            mov ecx, dword ptr [esp + 0x1c]
            xor ebp, ebp
            call TIFFClose
            mov eax, ebp
            pop ebx
            pop ebp
            pop esi
            pop edi
            add esp, 0x28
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
    }
}
