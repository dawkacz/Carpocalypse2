/* Original assembly of CalcActorGlobalPos. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00515b80
void C2_NAKED C2_HOOK_FASTCALL CalcActorGlobalPos(br_vector3* pResult, br_actor* pActor) {
    __asm {
            sub esp, 0xc
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            test edi, edi
            mov dword ptr [esi], 0
            mov dword ptr [esi + 4], 0
            mov dword ptr [esi + 8], 0
            je L00515c0b
    L00515ba1:
            cmp edi, dword ptr [gNon_track_actor]
            je L00515c0b
            mov ecx, dword ptr [edi + 0x2c]
            lea eax, [edi + 0x2c]
            cmp ecx, 0x3f800000
            jne L00515bcf
            fld dword ptr [edi + 0x50]
            fadd dword ptr [esi]
            fstp dword ptr [esi]
            fld dword ptr [edi + 0x54]
            fadd dword ptr [esi + 4]
            fstp dword ptr [esi + 4]
            fld dword ptr [edi + 0x58]
            fadd dword ptr [esi + 8]
            jmp L00515c01
    L00515bcf:
            push eax
            lea eax, [esp + 0xc]
            push esi
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [esi]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi]
            fxch st(1)
            fstp dword ptr [esi + 4]
            add esp, 0xc
    L00515c01:
            fstp dword ptr [esi + 8]
            mov edi, dword ptr [edi + 0xc]
            test edi, edi
            jne L00515ba1
    L00515c0b:
            pop edi
            pop esi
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
            nop
            nop
            nop
    }
}
