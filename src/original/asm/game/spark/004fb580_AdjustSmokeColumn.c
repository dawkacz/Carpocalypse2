/* Original assembly of AdjustSmokeColumn. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fb580
void C2_NAKED C2_HOOK_FASTCALL AdjustSmokeColumn(int pIndex, const tSmoke_column_core* pCore, int pVertex, int pColour) {
    __asm {
            mov eax, dword ptr [gColumn_flags]
            push esi
            mov esi, 1
            push edi
            shl esi, cl
            xor eax, esi
            mov dword ptr [gColumn_flags], eax
            mov eax, ecx
            shl eax, 5
            mov edi, dword ptr [edx]
            sub eax, ecx
            shl eax, 2
            lea ecx, [eax + gSmoke_column]
            mov dword ptr [eax + gSmoke_column], edi
            mov edi, dword ptr [edx + 4]
            mov dword ptr [ecx + 4], edi
            mov edi, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], edi
            mov edx, dword ptr [edx + 0xc]
            mov dword ptr [ecx + 0xc], edx
            mov ecx, dword ptr [esp + 0xc]
            mov dword ptr [eax + gSmoke_column+0x74], ecx
            mov ecx, dword ptr [esp + 0x10]
            mov edx, 0x64
            mov dword ptr [eax + gSmoke_column+0x1c], ecx
            mov dword ptr [eax + gSmoke_column+0x28], edx
            mov dword ptr [eax + gSmoke_column+0x2c], edx
            test ecx, ecx
            mov dword ptr [eax + gSmoke_column+0x30], edx
            jne L004fb623
            mov ecx, dword ptr [gColumn_flags]
            mov eax, dword ptr [eax + gSmoke_column+0x24]
            test ecx, esi
            je L004fb613
            mov ecx, dword ptr [gNon_track_actor]
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
            pop edi
            pop esi
            ret 8
    L004fb613:
            cmp word ptr [eax + 0x10], 0
            je L004fb623
            push eax
            call BrActorRemove
            add esp, 4
    L004fb623:
            pop edi
            pop esi
            ret 8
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
