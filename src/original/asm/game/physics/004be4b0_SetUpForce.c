/* Original assembly of SetUpForce. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004be4b0
void C2_NAKED C2_HOOK_FASTCALL SetUpForce(float* pNormal, float* pScaledVector, const float* pVector1, const float* pVector2, tPhysics_object* pObject) {
    __asm {
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            mov eax, ecx
            push edi
            mov ecx, dword ptr [ebp + 0x19c]
            mov edi, dword ptr [esp + 0x10]
            test ch, 8
            jne L004be51f
            fld dword ptr [edi + 8]
            push esi
            mov esi, dword ptr [esp + 0x10]
            push ebx
            lea ebx, [ebp + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(1)
            fmulp st(2), st(0)
            mov ecx, 3
            fmul dword ptr [edi + 4]
            fsubp st(1), st(0)
            fstp dword ptr [eax]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 8]
            fmul dword ptr [edi]
            fxch st(1)
            fmul dword ptr [esi]
            fsubp st(1), st(0)
            fstp dword ptr [eax + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [edi + 4]
            fmul dword ptr [esi]
            fxch st(1)
            fmul dword ptr [edi]
            fsubp st(1), st(0)
            fstp dword ptr [eax + 8]
    L004be50b:
            fld dword ptr [eax]
            fdiv dword ptr [ebx]
            add ebx, 4
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L004be50b
            pop ebx
            pop esi
            jmp L004be529
    L004be51f:
            xor ecx, ecx
            mov dword ptr [eax], ecx
            mov dword ptr [eax + 4], ecx
            mov dword ptr [eax + 8], ecx
    L004be529:
            fld dword ptr [ebp + 4]
            fdivr qword ptr [gDOUBLE_0058a780]
            fld dword ptr [edi]
            fmul st(0), st(1)
            fstp dword ptr [edx]
            fld dword ptr [edi + 4]
            fmul st(0), st(1)
            fstp dword ptr [edx + 4]
            fld dword ptr [edi + 8]
            fmul st(0), st(1)
            pop edi
            pop ebp
            fstp dword ptr [edx + 8]
            fstp st(0)
            ret 0xc
            nop
    }
}
