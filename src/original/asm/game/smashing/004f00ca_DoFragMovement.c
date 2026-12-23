/* Original assembly of DoFragMovement. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f00ca
void C2_NAKED C2_HOOK_FASTCALL DoFragMovement(tSmash_vertex* pFragment, tU32  pTime, float pDelta_time) {
    __asm {
            cmp ebx, dword ptr [esi + 0x10]
            jb L004f00de
            mov eax, dword ptr [esi]
            mov byte ptr [eax + 0x20], 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x20
            ret 4
    L004f00de:
            mov ecx, dword ptr [esi]
            pop edi
            pop esi
            pop ebx
            mov byte ptr [ecx + 0x20], 4
            add esp, 0x20
            ret 4
            nop
            nop
            nop
    }
}
