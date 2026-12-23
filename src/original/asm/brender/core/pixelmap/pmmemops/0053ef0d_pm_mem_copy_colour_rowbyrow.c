/* Original assembly of pm_mem_copy_colour_rowbyrow. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053ef0d
void C2_NAKED C2_HOOK_CDECL pm_mem_copy_colour_rowbyrow(br_uint_8* dest, br_uint_32 dest_qual, br_uint_8* src, br_uint_32 src_qual, br_uint_32 width, br_uint_32 height, br_uint_32 dest_stride, br_uint_32 src_stride, br_uint_32 bpp) {
    __asm {
            push ebp
            mov ebp, esp
            add esp, -0x14
            push ebx
            push esi
            push edi
            push ds
            push es
            fnstcw word ptr [ebp - 2]
            fldcw word ptr [g_endMasks+0x9]
            mov ds, word ptr [ebp + 0x14]
            mov es, word ptr [ebp + 0xc]
            mov esi, dword ptr [ebp + 0x10]
            mov edi, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x28]
            mov ecx, 8
            mul dword ptr [ebp + 0x18]
            sub ecx, edi
            and ecx, 7
            sub eax, ecx
            jle L0053f014
            mov ebx, eax
            and eax, 7
            shr ebx, 3
            mov dword ptr [ebp - 8], ecx
            mov ecx, ebx
            and ebx, 0x1f
            shr ecx, 5
            mov dword ptr [ebp - 0x14], eax
            mov dword ptr [ebp - 0x10], ebx
            mov dword ptr [ebp - 0xc], ecx
            mov eax, dword ptr [ebp + 0x1c]
    L0053ef66:
            push esi
            push edi
            mov ecx, dword ptr [ebp - 8]
            rep movsb
            mov ecx, dword ptr [ebp - 0xc]
            mov ebx, dword ptr [ebp - 0x10]
            test ecx, ecx
            je L0053efe4
            add esi, 0x80
            add edi, 0x80
    L0053ef83:
            mov edx, 4
    L0053ef88:
            fild qword ptr [esi - 0x80]
            fild qword ptr [esi - 0x60]
            fild qword ptr [esi - 0x40]
            fild qword ptr [esi - 0x20]
            _emit 0xdf
        _emit 0x2e
            fild qword ptr [esi + 0x20]
            fild qword ptr [esi + 0x40]
            fild qword ptr [esi + 0x60]
            fxch st(1)
            fistp qword ptr es:[edi + 0x40]
            fistp qword ptr es:[edi + 0x60]
            fistp qword ptr es:[edi + 0x20]
            _emit 0x26
        _emit 0xdf
        _emit 0x3f
            fistp qword ptr es:[edi - 0x20]
            fistp qword ptr es:[edi - 0x40]
            fistp qword ptr es:[edi - 0x60]
            fistp qword ptr es:[edi - 0x80]
            lea esi, [esi + 8]
            lea edi, [edi + 8]
            dec edx
            jne L0053ef88
            add esi, 0xe0
            add edi, 0xe0
            dec ecx
            jne L0053ef83
            sub esi, 0x80
            sub edi, 0x80
    L0053efe4:
            test ebx, ebx
            je L0053eff6
    L0053efe8:
            _emit 0xdf
        _emit 0x2e
            _emit 0x26
        _emit 0xdf
        _emit 0x3f
            add esi, 8
            add edi, 8
            dec ebx
            jne L0053efe8
    L0053eff6:
            mov ecx, dword ptr [ebp - 0x14]
            rep movsb
            pop edi
            pop esi
            add esi, dword ptr [ebp + 0x24]
            add edi, dword ptr [ebp + 0x20]
            dec eax
            jne L0053ef66
    L0053f00a:
            fldcw word ptr [ebp - 2]
            pop es
            pop ds
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053f014:
            add ecx, eax
            mov eax, dword ptr [ebp + 0x1c]
            mov ebx, ecx
    L0053f01b:
            push esi
            push edi
            rep movsb
            pop edi
            pop esi
            add esi, dword ptr [ebp + 0x24]
            add edi, dword ptr [ebp + 0x20]
            mov ecx, ebx
            dec eax
            jne L0053f01b
            jmp L0053f00a
    }
}
