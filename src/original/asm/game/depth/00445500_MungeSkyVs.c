/* Original assembly of MungeSkyVs. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00445500
void C2_NAKED C2_HOOK_FASTCALL MungeSkyVs(br_model* pModel, br_material* pMaterial) {
    __asm {
            sub esp, 0xc
            push edi
            mov edi, edx
            mov dword ptr [esp + 0xc], edi
            mov eax, dword ptr [edi + 0x40]
            test eax, eax
            je L0044560f
            mov edx, dword ptr [edi + 0x20]
            push esi
            push ebp
            push ebx
            test edx, 0x20000
            je L00445540
            xor edx, edx
            mov dx, word ptr [eax + 0x36]
            mov dword ptr [esp + 0x10], edx
            add edx, -2
            fild dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], edx
            fdivr qword ptr [gMatchDouble_00589cb8]
            jmp L00445550
    L00445540:
            fld dword ptr [gMatchData_00589cc0]
            xor edx, edx
            mov dx, word ptr [eax + 0x36]
            mov dword ptr [esp + 0x10], edx
    L00445550:
            fld dword ptr [gMatchFloat_00589cc4]
            fsub st(0), st(1)
            xor eax, eax
            mov edx, 0xc
    L0044555f:
            mov esi, dword ptr [ecx + 8]
            add eax, 0x28
            dec edx
            fst dword ptr [eax + esi - 0x18]
            jne L0044555f
            fstp st(0)
            mov dl, 0x50
            mov eax, 0x50
    L00445575:
            mov esi, dword ptr [ecx + 8]
            lea eax, [eax + eax*4]
            inc dl
            fst dword ptr [esi + eax*8 + 0x10]
            mov byte ptr [esp + 0x14], dl
            mov eax, dword ptr [esp + 0x14]
            and eax, 0xff
            cmp eax, 0x58
            jl L00445575
            fild dword ptr [esp + 0x10]
            mov dl, 0xc
            mov dword ptr [esp + 0x10], 0x11
            jmp L004455a7
    L004455a3:
            mov edi, dword ptr [esp + 0x18]
    L004455a7:
            fild dword ptr [esp + 0x10]
            mov edi, dword ptr [edi + 0x40]
            xor ebx, ebx
            mov eax, edx
            mov bx, word ptr [edi + 0x36]
            and eax, 0xff
            fmul st(0), st(1)
            mov dword ptr [esp + 0x14], ebx
            mov edi, dword ptr [ecx + 8]
            lea esi, [eax + eax*4]
            mov ebx, 3
            fmul dword ptr [gMatchFloat_00589cc8]
            shl esi, 3
            inc eax
            fidiv dword ptr [esp + 0x14]
            lea eax, [eax + eax*4]
            shl eax, 3
            fsubr st(0), st(2)
            fstp dword ptr [esi + edi + 0x10]
    L004455e6:
            mov edi, dword ptr [ecx + 8]
            add eax, 0x28
            dec ebx
            mov ebp, dword ptr [edi + esi + 0x10]
            mov dword ptr [eax + edi - 0x18], ebp
            jne L004455e6
            mov esi, dword ptr [esp + 0x10]
            add dl, 4
            dec esi
            cmp dl, 0x50
            mov dword ptr [esp + 0x10], esi
            jb L004455a3
            fstp st(0)
            pop ebx
            pop ebp
            fstp st(0)
            pop esi
    L0044560f:
            pop edi
            add esp, 0xc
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
    }
}
