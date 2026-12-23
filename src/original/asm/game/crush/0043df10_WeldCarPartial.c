/* Original assembly of WeldCarPartial. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043df10
void C2_NAKED C2_HOOK_FASTCALL WeldCarPartial(tCar_spec* pCar) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, ecx
            push esi
            push edi
            mov edi, dword ptr [ebx + 0x18d4]
            test edi, edi
            je L0043dfbd
            mov esi, dword ptr [ebx + 8]
            push 0x3f800000
            add esi, 0x484
            push 0xbf800000
            mov edx, esi
            lea ecx, [esp + 0x14]
            call ExpandVector3
            mov cx, word ptr [esi + 6]
            push 0x40200000
            push 0xc0200000
            call DRU16ToScalar
            fstp dword ptr [esp + 0x18]
            mov al, byte ptr [edi + 0x4b8]
            test al, al
            je L0043dfb0
            fld dword ptr [edi + 0x548]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 0x40
            je L0043dfa9
            fld dword ptr [edi + 0x54c]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x40
            je L0043dfa9
            fld dword ptr [edi + 0x550]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x40
            je L0043dfa9
            fld dword ptr [edi + 0x554]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x40
            jne L0043dfbd
    L0043dfa9:
            mov ecx, ebx
            call WeldCar
    L0043dfb0:
            push 0
            lea edx, [esp + 0x10]
            mov ecx, ebx
            call FUN_0042e2e0
    L0043dfbd:
            pop edi
            pop esi
            pop ebx
            add esp, 0x10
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
