/* Original assembly of FUN_004bc8e0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bc8e0
void C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004bc8e0(tPhysics_object* pObject, br_scalar pScale) {
    __asm {
            fld dword ptr [esp + 4]
            sub esp, 0xa0
            push ebx
            push esi
            mov esi, ecx
            push edi
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fxch st(3)
            fmul dword ptr [esi + 0x21c]
            fxch st(2)
            fmul dword ptr [esp + 0xb0]
            fxch st(1)
            fmul dword ptr [esp + 0xb0]
            fxch st(3)
            fmul dword ptr [esp + 0xb0]
            fxch st(1)
            fstp dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x1e4]
            fxch st(2)
            fstp dword ptr [esi + 0xc]
            fxch st(1)
            fstp dword ptr [esi + 0x10]
            test eax, eax
            fstp dword ptr [esi + 0x21c]
            je L004bc98a
            mov eax, dword ptr [eax + 4]
            fld dword ptr [esp + 0xb0]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fxch st(3)
            fmul dword ptr [eax + 0x21c]
            fxch st(2)
            fmul dword ptr [esp + 0xb0]
            fxch st(1)
            fmul dword ptr [esp + 0xb0]
            fxch st(3)
            fmul dword ptr [esp + 0xb0]
            fxch st(1)
            fstp dword ptr [eax + 8]
            fxch st(2)
            fstp dword ptr [eax + 0xc]
            fxch st(1)
            fstp dword ptr [eax + 0x10]
            fstp dword ptr [eax + 0x21c]
            call FUN_004b8cf0
    L004bc98a:
            mov ecx, dword ptr [esi + 0x218]
            mov eax, esi
            test ecx, ecx
            jne L004bc9ac
    L004bc996:
            mov ecx, dword ptr [eax + 0x228]
            test ecx, ecx
            je L004bc9ac
            mov eax, ecx
            mov ecx, dword ptr [eax + 0x218]
            test ecx, ecx
            je L004bc996
    L004bc9ac:
            mov esi, dword ptr [eax + 0x218]
            test esi, esi
            je L004bc9f8
            mov eax, dword ptr [esi]
            xor edx, edx
            test eax, eax
            jle L004bc9da
            xor eax, eax
            lea ecx, [esp + 0xc]
    L004bc9c4:
            mov ebx, dword ptr [esi + 4]
            mov edi, eax
            add edi, ebx
            inc edx
            mov dword ptr [ecx], edi
            mov edi, dword ptr [esi]
            add eax, 0x60
            add ecx, 4
            cmp edx, edi
            jl L004bc9c4
    L004bc9da:
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x18]
            lea eax, [esp + 0xc]
            push edx
            push eax
            call FUN_004bf490
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esi + 0x14]
            push ecx
            mov ecx, dword ptr [esi + 0x18]
            call MatrixProcess
    L004bc9f8:
            pop edi
            pop esi
            pop ebx
            add esp, 0xa0
            ret 4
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
