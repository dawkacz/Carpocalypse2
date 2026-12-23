/* Original assembly of AddSmudgeToPipingSession. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c6ea0
void C2_NAKED C2_HOOK_FASTCALL AddSmudgeToPipingSession(tU16 pCar_ID, int pModel_index, int pVertex_count, tSmudged_vertex* pCoordinates) {
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [gSmudge_space]
            test esi, esi
            mov word ptr [esp + 4], cx
            je L004c6f12
            mov ecx, dword ptr [esp + 0xc]
            push edi
            cmp ecx, 0x258
            jle L004c6ec3
            mov ecx, 0x258
    L004c6ec3:
            lea eax, [ecx*4]
            mov word ptr [esi], cx
            mov ecx, dword ptr [gSmudge_space]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [ecx + 4], edx
            mov edx, dword ptr [gSmudge_space]
            mov ecx, eax
            add eax, 8
            lea edi, [edx + 8]
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov edx, dword ptr [esp + 8]
            and ecx, 3
            push eax
            rep movsb
            mov eax, dword ptr [gSmudge_space]
            and edx, 0xffff
            push eax
            mov ecx, 0x13
            call ARAddDataToSession
            pop edi
    L004c6f12:
            pop esi
            pop ecx
            ret 8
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
