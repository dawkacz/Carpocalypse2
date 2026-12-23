/* Original assembly of BrMatrix4Inverse. matrix4.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00536080
br_scalar C2_NAKED C2_HOOK_CDECL BrMatrix4Inverse(br_matrix4* A, const br_matrix4* B) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            push edi
            mov edi, dword ptr [esp + 0x10]
            push edi
            push esi
            call BrMatrix4Adjoint
            add esp, 8
            push edi
            call BrMatrix4Determinant
            fld st(0)
            fabs
            fcomp dword ptr [gMatchFloat_0058b940]
            add esp, 4
            fnstsw ax
            test ah, 1
            je L005360b9
            fstp st(0)
            fld dword ptr [gMatchData_0058b944]
            pop edi
            pop esi
            ret
    L005360b9:
            fld st(0)
            fdivr qword ptr [gMatchDouble_0058b948]
            mov eax, esi
            mov edx, 4
    L005360c8:
            mov ecx, 4
    L005360cd:
            _emit 0xd9
        _emit 0x00
            fmul st(0), st(1)
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L005360cd
            dec edx
            jne L005360c8
            pop edi
            pop esi
            fstp st(0)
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
    }
}
