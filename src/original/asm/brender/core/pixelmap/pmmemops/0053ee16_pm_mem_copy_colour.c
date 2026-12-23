/* Original assembly of pm_mem_copy_colour. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053ee16
void C2_NAKED C2_HOOK_CDECL pm_mem_copy_colour(br_uint_8* dst, br_uint_32 dst_qual, br_uint_8* src, br_uint_32 src_qual, br_uint_32 nbpixels, br_uint_32 bpp) {
    __asm {
            push ebp
            mov ebp, esp
            add esp, -4
            push ebx
            push ecx
            push edx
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
            mov eax, dword ptr [ebp + 0x1c]
            mov ecx, 8
            mul dword ptr [ebp + 0x18]
            sub ecx, edi
            and ecx, 7
            je L0053ee56
            sub eax, ecx
            jle L0053eefd
            rep movsb
    L0053ee56:
            mov ebx, eax
            and eax, 7
            shr ebx, 3
            je L0053eeed
            mov ecx, ebx
            and ebx, 0x1f
            shr ecx, 5
            je L0053eedb
            add esi, 0x80
            add edi, 0x80
    L0053ee7a:
            mov edx, 4
    L0053ee7f:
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
            jne L0053ee7f
            add esi, 0xe0
            add edi, 0xe0
            dec ecx
            jne L0053ee7a
            sub esi, 0x80
            sub edi, 0x80
    L0053eedb:
            test ebx, ebx
            je L0053eeed
    L0053eedf:
            _emit 0xdf
        _emit 0x2e
            _emit 0x26
        _emit 0xdf
        _emit 0x3f
            add esi, 8
            add edi, 8
            dec ebx
            jne L0053eedf
    L0053eeed:
            mov ecx, eax
            rep movsb
            fldcw word ptr [ebp - 2]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053eefd:
            add ecx, eax
            rep movsb
            fldcw word ptr [ebp - 2]
            pop es
            pop ds
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
