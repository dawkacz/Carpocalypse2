/* Original assembly of MungeIndexedOilsHeightAboveGround. oil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a6e20
void C2_NAKED C2_HOOK_FASTCALL MungeIndexedOilsHeightAboveGround(int pIndex) {
    __asm {
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            mov edx, dword ptr [eax*4 + gOily_spills]
            lea eax, [eax*4 + gOily_spills]
            add edx, 0x50
            lea ecx, [eax + 0x34]
            mov eax, dword ptr [eax + 0x34]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            ret
    }
}
