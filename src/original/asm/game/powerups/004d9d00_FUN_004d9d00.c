/* Original assembly of FUN_004d9d00. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d9d00
void C2_NAKED C2_HOOK_FASTCALL FUN_004d9d00(tPhysics_object* pObject, int pMode) {
    __asm {
            push ebx
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            test dword ptr [esi + 0x1a0], 0xf0000
            je L004d9dec
            call IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells
            test eax, eax
            je L004d9e93
            mov eax, dword ptr [esi + 0x23c]
            xor ebx, ebx
            mov ecx, dword ptr [eax + 0xe4]
            mov edx, dword ptr [ecx]
            test byte ptr [edx + 0x14], 4
            jne L004d9d47
            cmp dword ptr [gCrush_deferred], ebx
            jne L004d9d47
            call SetThisPedPhysicing
    L004d9d47:
            cmp edi, 0xe
            je L004d9d55
            mov dword ptr [esi + 0x68], ebx
            mov dword ptr [esi + 0x6c], ebx
            mov dword ptr [esi + 0x70], ebx
    L004d9d55:
            push 0x3f800000
            push 0x3f333333
            call FRandomBetween
            fld dword ptr [esi + 4]
            fmul qword ptr [gDouble_0058abe0]
            push 0x3f000000
            fdivp st(1), st(0)
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [esi + 4]
            fdivp st(1), st(0)
            push 0x3f000000
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [esi + 4]
            fdivp st(1), st(0)
            mov byte ptr [esi + 0xec], bl
            mov edx, 0x1f4
            fadd dword ptr [esi + 0x74]
            fstp dword ptr [esi + 0x74]
            mov edi, dword ptr [gPed_dismemberfest]
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov dword ptr [gPed_dismemberfest], 1
            mov eax, dword ptr [esi + 0x23c]
            push ecx
            push 0x61
            mov ecx, dword ptr [eax + 0xe4]
            push 0x61
            call SetPedFall
            mov dword ptr [gPed_dismemberfest], edi
            pop edi
            pop esi
            pop ebx
            ret
    L004d9dec:
            xor ebx, ebx
            cmp esi, ebx
            je L004d9e37
            cmp byte ptr [esi + 0x238], 0x10
            jne L004d9e37
            push 0x40800000
            push 0x40400000
            call FRandomBetween
            fld dword ptr [esi + 4]
            fmul qword ptr [gDouble_0058abe0]
            push 0x3fe00000
            fdivp st(1), st(0)
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [esi + 4]
            fdivp st(1), st(0)
            push 0x3fe00000
            jmp L004d9e71
    L004d9e37:
            push 0x40000000
            push 0x3f800000
            call FRandomBetween
            fld dword ptr [esi + 4]
            fmul qword ptr [gDouble_0058abe0]
            push 0x3f000000
            fdivp st(1), st(0)
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [esi + 4]
            fdivp st(1), st(0)
            push 0x3f000000
    L004d9e71:
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [esi + 4]
            fdivp st(1), st(0)
            mov byte ptr [esi + 0xec], bl
            fadd dword ptr [esi + 0x74]
            fstp dword ptr [esi + 0x74]
    L004d9e93:
            pop edi
            pop esi
            pop ebx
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
    }
}
