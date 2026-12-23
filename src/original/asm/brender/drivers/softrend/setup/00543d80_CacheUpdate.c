/* Original assembly of CacheUpdate. setup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543d80
br_error C2_NAKED C2_HOOK_STDCALL CacheUpdate(br_soft_renderer* self) {
    __asm {
            mov eax, dword ptr [rend+0x50]
            push esi
            mov esi, dword ptr [esp + 8]
            push edi
            test eax, eax
            jne L00543da6
            mov eax, dword ptr [rend+0x54]
            test eax, eax
            jne L00543da6
            mov eax, dword ptr [esi + 0x788]
            test eax, eax
            jne L00543eaa
    L00543da6:
            mov eax, dword ptr [rend+0x4c]
            mov edx, 0
            mov ecx, dword ptr [eax + 0x1c]
            mov eax, ecx
            and ecx, 0x30
            or cl, 0xc0
            and al, 0x8f
            shr ecx, 4
            or eax, ecx
            je L00543dd6
            mov ecx, 0x670720
    L00543dc9:
            test al, 1
            je L00543dcf
            or edx, dword ptr [ecx]
    L00543dcf:
            add ecx, 4
            shr eax, 1
            jne L00543dc9
    L00543dd6:
            mov eax, dword ptr [esi + 0x794]
            lea ecx, [esi + 0x5e4]
            push 0x10
            lea edi, [esi + 0x5a4]
            mov dword ptr [esi + 0x5a0], edx
            mov edx, dword ptr [eax]
            push ecx
            push edi
            push eax
            call dword ptr [edx + 0x78]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x604]
            fld dword ptr [esi + 0x4c]
            fmul dword ptr [esi + 0x604]
            fld dword ptr [esi + 0x50]
            fxch st(1)
            fstp dword ptr [esi + 0x76c]
            fmul dword ptr [esi + 0x608]
            fld dword ptr [esi + 0x54]
            fxch st(1)
            fstp dword ptr [esi + 0x770]
            fmul dword ptr [esi + 0x604]
            fld dword ptr [esi + 0x58]
            fxch st(1)
            fstp dword ptr [esi + 0x774]
            fmul dword ptr [esi + 0x608]
            fxch st(1)
            fmulp st(3), st(0)
            add esp, 0x10
            lea eax, [esi + 0x728]
            fstp dword ptr [esi + 0x778]
            fxch st(1)
            fadd dword ptr [esi + 0x5c4]
            fxch st(1)
            fmul dword ptr [esi + 0x608]
            fxch st(1)
            fstp dword ptr [esi + 0x77c]
            fadd dword ptr [esi + 0x5c8]
            fstp dword ptr [esi + 0x780]
            mov ecx, dword ptr [rend+0x4c]
            mov edx, dword ptr [ecx + 0x1c]
            push edx
            push eax
            push esi
            call GenerateSurfaceFunctions
            mov dword ptr [esi + 0x724], eax
            mov eax, dword ptr [rend+0x4c]
            lea edx, [esi + 0x74c]
            mov ecx, dword ptr [eax + 0x18]
            push ecx
            push edx
            push esi
            call GenerateSurfaceFunctions
            mov dword ptr [esi + 0x748], eax
    L00543eaa:
            pop edi
            xor eax, eax
            pop esi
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
            nop
            nop
            nop
    }
}
