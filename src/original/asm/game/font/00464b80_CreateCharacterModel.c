/* Original assembly of CreateCharacterModel. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00464b80
C2_NAKED br_model* C2_HOOK_FASTCALL CreateCharacterModel(int width, int height, int texture_id_x, int texture_id_y, const char* pageName) {
    __asm {
            sub esp, 8
            push esi
            push edi
            push 2
            mov edi, edx
            push 4
            mov dword ptr [esp + 0x10], ecx
            push offset gMatchString_0059b044
            mov dword ptr [esp + 0x18], edi
            call BrModelAllocate
            mov esi, eax
            add esp, 0xc
            test esi, esi
            jne L00464bb8
            mov eax, dword ptr [esp + 0x1c]
            push eax
            push 0xb7
            call FatalError
            add esp, 8
    L00464bb8:
            mov ecx, dword ptr [esi + 0xc]
            mov eax, 1
            fild dword ptr [esp + 8]
            mov word ptr [ecx], 0
            mov edx, dword ptr [esi + 0xc]
            neg edi
            mov word ptr [edx + 2], ax
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x1c], edi
            push esi
            mov word ptr [ecx + 4], 2
            mov edx, dword ptr [esi + 0xc]
            mov word ptr [edx + 0x28], ax
            mov eax, dword ptr [esi + 0xc]
            mov word ptr [eax + 0x2a], 3
            mov ecx, dword ptr [esi + 0xc]
            mov word ptr [ecx + 0x2c], 2
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx], 0
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 4], 0
            mov ecx, dword ptr [esi + 8]
            mov eax, 0xbf99999a
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [esi + 8]
            fst dword ptr [edx + 0x28]
            mov ecx, dword ptr [esi + 8]
            fild dword ptr [esp + 0x20]
            mov dword ptr [ecx + 0x2c], 0
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x30], eax
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x50], 0
            mov edx, dword ptr [esi + 8]
            fst dword ptr [edx + 0x54]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            mov dword ptr [ecx + 0x58], eax
            mov edx, dword ptr [esi + 8]
            fstp dword ptr [edx + 0x78]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [ecx + 0x7c]
            mov edx, dword ptr [esi + 8]
            fmul dword ptr [gMatchFloat_0058a040]
            mov dword ptr [edx + 0x80], eax
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [esp + 0x20]
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058a040]
            fild dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_0058a040]
            fild dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_0058a040]
            fst dword ptr [esp + 0x18]
            fld st(1)
            fstp dword ptr [eax + 0xc]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [ecx + 0x10]
            mov edx, dword ptr [esi + 8]
            fld st(1)
            fadd dword ptr [esp + 0x20]
            fst dword ptr [esp + 0x20]
            fstp dword ptr [edx + 0x34]
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [eax + 0x38]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [ecx + 0x5c]
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x18]
            fst dword ptr [edx + 0x60]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x84], ecx
            mov edx, dword ptr [esi + 8]
            fstp dword ptr [edx + 0x88]
            or byte ptr [esi + 0x20], 0x80
            call BrModelAdd
            add esp, 4
            mov eax, esi
            pop edi
            pop esi
            add esp, 8
            ret 0xc
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
