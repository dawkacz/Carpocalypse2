/* Original assembly of SetTintedPolySize. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d8bb0
void C2_NAKED C2_HOOK_FASTCALL SetTintedPolySize(int pTintedIndex, int x0, int y0, int width, int height) {
    __asm {
            sub esp, 0x1c
            cmp ecx, -1
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, edx
            je L004d8cdb
            lea eax, [ecx + ecx*4]
            shl eax, 6
            add eax, ecx
            lea eax, [eax + eax*4]
            shl eax, 4
            cmp dword ptr [eax + gTintedPolys+0x38], 3
            jne L004d8be2
            mov esi, 4
            mov ebx, esi
            jmp L004d8be9
    L004d8be2:
            mov esi, 1
            mov ebx, esi
    L004d8be9:
            mov ecx, dword ptr [eax + gTintedPolys+0x8]
            test ecx, ecx
            mov dword ptr [esp + 0x28], ecx
            je L004d8cdb
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [ecx + 8]
            cdq
            idiv esi
            mov edi, eax
            mov eax, dword ptr [esp + 0x38]
            cdq
            idiv ebx
            lea edx, [ebx + 1]
            test edx, edx
            mov dword ptr [esp + 0x14], eax
            jle L004d8ccc
            mov ebx, dword ptr [esp + 0x30]
            lea eax, [esi + 1]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x24], eax
            neg esi
            neg ebx
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [esp + 0x20], esi
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x18], edx
    L004d8c44:
            test eax, eax
            jle L004d8caf
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x38]
            fild dword ptr [esp + 0x30]
            fild dword ptr [esp + 0x34]
            fxch st(2)
            fdivp st(3), st(0)
            fxch st(2)
            xor edx, edx
            mov esi, eax
            mov dword ptr [esp + 0x30], edx
    L004d8c66:
            fild dword ptr [esp + 0x30]
            fld st(3)
            fxch st(1)
            fdiv st(0), st(3)
            lea eax, [ebp + edx]
            mov dword ptr [ecx + 8], 0xbf828f5c
            mov dword ptr [esp + 0x1c], eax
            add edx, edi
            add ecx, 0x28
            dec esi
            mov dword ptr [esp + 0x30], edx
            fild dword ptr [esp + 0x1c]
            fld st(3)
            fxch st(1)
            fstp dword ptr [ecx - 0x28]
            fxch st(2)
            fstp dword ptr [ecx - 0x24]
            fstp dword ptr [ecx - 0x1c]
            fstp dword ptr [ecx - 0x18]
            jne L004d8c66
            mov esi, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x24]
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L004d8caf:
            mov edx, dword ptr [esp + 0x14]
            add ebx, esi
            add dword ptr [esp + 0x10], edx
            mov edx, dword ptr [esp + 0x18]
            dec edx
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x18], edx
            jne L004d8c44
    L004d8ccc:
            mov eax, dword ptr [esp + 0x28]
            push 0x40
            push eax
            call BrModelUpdate
            add esp, 8
    L004d8cdb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0xc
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
