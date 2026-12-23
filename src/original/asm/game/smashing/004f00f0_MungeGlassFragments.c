/* Original assembly of MungeGlassFragments. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f00f0
void C2_NAKED C2_HOOK_FASTCALL MungeGlassFragments(void) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            xor ecx, ecx
            call MungeGlassFragments2
            call GetTotalTime
            mov ebp, eax
            mov esi, offset gRepair_animations+0x4
            xor ebx, ebx
    L004f0109:
            mov edi, dword ptr [esi - 4]
            cmp edi, ebx
            je L004f013e
            mov edx, dword ptr [esi]
            mov eax, ebp
            sub eax, edx
            cmp eax, 0x96
            jb L004f013e
            mov eax, dword ptr [edi + 0x4c]
            cmp eax, ebx
            je L004f0136
            mov ecx, dword ptr [esi + 4]
            dec eax
            push eax
            mov edx, edi
            call ActuallyRepairSmash
            add dword ptr [esi], 0x96
    L004f0136:
            cmp dword ptr [edi + 0x4c], ebx
            jne L004f013e
            mov dword ptr [esi - 4], ebx
    L004f013e:
            add esi, 0xc
            cmp esi, offset gDecals
            jl L004f0109
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            nop
            nop
    }
}
