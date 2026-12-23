/* Original assembly of CalcMapCheckpoint. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004968f0
void C2_NAKED C2_HOOK_FASTCALL CalcMapCheckpoint(br_pixelmap* pMap, int pCheckpoint, tU32 pTime, int pTarget) {
    __asm {
            lea eax, [edx + edx*2]
            sub esp, 0xc
            shl eax, 3
            sub eax, edx
            push esi
            push offset gCurrent_race+0xed4
            lea edx, [esp + 8]
            lea eax, [eax + eax*2]
            lea esi, [eax*4 + gCurrent_race+0x21c]
            lea ecx, [esi + 0x100]
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            add esp, 0xc
            mov dword ptr [esi + 0x10c], eax
            mov dword ptr [esi + 0x110], ecx
            pop esi
            add esp, 0xc
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
