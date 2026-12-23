/* Original assembly of _M_br_device_pixelmap_mem_copyBits. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053be40
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyBits(br_device_pixelmap* self, br_point* point, br_uint_8* src, br_uint_16 s_stride, br_rectangle* bit_rect, br_uint_32 colour) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0x14]
            sub esp, 0x18
            lea edx, [esp]
            push esi
            mov esi, dword ptr [esp + 0x20]
            push esi
            push eax
            push ecx
            lea eax, [esp + 0x18]
            push edx
            push eax
            call PixelmapCopyBitsClip
            add esp, 0x14
            test eax, eax
            jne L0053be6e
            pop esi
            add esp, 0x18
            ret
    L0053be6e:
            mov eax, dword ptr [esp + 0xc]
            xor ecx, ecx
            mov cl, byte ptr [esi + 0x2c]
            push edi
            xor edx, edx
            push ebp
            mov dx, word ptr [ecx*8 + pmTypeInfo]
            mov ebp, dword ptr [esp + 0x3c]
            push ebx
            mov edi, dword ptr [esp + 0x38]
            shr edx, 3
            push ebp
            mov ebp, dword ptr [esp + 0x28]
            mov ecx, eax
            push edx
            push ebp
            mov ebp, dword ptr [esp + 0x2c]
            and ecx, 7
            and edi, 0xffff
            add ebp, ecx
            and al, 0xf8
            push ebp
            mov ebp, dword ptr [esp + 0x2c]
            imul ebp, edi
            movsx ebx, word ptr [esi + 0x28]
            push ecx
            push edi
            mov edi, dword ptr [esp + 0x4c]
            add ebp, edi
            mov edi, dword ptr [esi + 0xc]
            push ebp
            push ebx
            push edi
            xor edi, edi
            mov di, word ptr [esi + 0x30]
            mov ebp, dword ptr [esp + 0x38]
            add eax, edi
            sub eax, ecx
            mov ecx, dword ptr [esp + 0x34]
            add eax, ecx
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x32]
            add edx, ebp
            imul edx, ebx
            add eax, edx
            mov edx, dword ptr [esi + 8]
            add eax, edx
            push eax
            call pm_mem_copy_bits
            add esp, 0x28
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x18
            ret
            nop
    }
}
