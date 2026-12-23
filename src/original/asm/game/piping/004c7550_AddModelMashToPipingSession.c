/* Original assembly of AddModelMashToPipingSession. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c7550
void C2_NAKED C2_HOOK_FASTCALL AddModelMashToPipingSession(br_model* pModel, br_vector3* pMash) {
    __asm {
            push ebp
            push esi
            push edi
            mov edi, dword ptr [gCrush_space]
            test edi, edi
            mov ebp, edx
            mov esi, ecx
            je L004c759e
            xor eax, eax
            push ebx
            mov ax, word ptr [esi + 0x10]
            lea eax, [eax + eax*2]
            lea ebx, [eax + eax + 4]
            cmp ebx, 0x4000
            jbe L004c7581
            push 0x7d
            call FatalError
            add esp, 4
    L004c7581:
            push ebp
            mov edx, esi
            lea ecx, [edi + 4]
            mov dword ptr [edi], esi
            call ARCompressModelMash
            or edx, 0xffffffff
            mov ecx, 0x18
            push ebx
            push edi
            call ARAddDataToSession
            pop ebx
    L004c759e:
            pop edi
            pop esi
            pop ebp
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
