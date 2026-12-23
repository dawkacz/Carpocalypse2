/* Original assembly of FopRead_OLD_FACES. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523670
int C2_NAKED C2_HOOK_STDCALL FopRead_OLD_FACES(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    __asm {
            push ecx
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push ebp
            push esi
            mov eax, dword ptr [ebx + 4]
            push edi
            push 0
            push offset br_old_face_F
            push ebx
            call dword ptr [eax + 0x24]
            mov ecx, eax
            xor edx, edx
            mov eax, dword ptr [esp + 0x20]
            div ecx
            lea edx, [esp + 0x18]
            push edx
            push 6
            mov edi, eax
            call DfPop
            mov esi, eax
            lea eax, [esp + 0x10]
            push eax
            push 5
            call DfPop
            mov ebp, eax
            mov ecx, dword ptr [esp + 0x18]
            push ecx
            push esi
            push 6
            call DfPush
            mov eax, dword ptr [v1db+0x4b4]
            lea edx, [edi + edi*4]
            shl edx, 3
            push 5
            push edx
            push eax
            call BrResAllocate
            add esp, 0xc
            mov esi, eax
            push edi
            push esi
            push offset br_old_face_F
            push ebx
            call DfStructReadArray
            xor eax, eax
            test edi, edi
            mov dword ptr [esp + 0x18], eax
            jbe L00523725
    L005236ec:
            lea ecx, [eax + eax*4]
            xor edx, edx
            mov dx, word ptr [esi + ecx*8 + 8]
            lea eax, [esi + ecx*8 + 8]
            mov ecx, dword ptr [ebp + edx*4]
            mov dword ptr [eax], ecx
            mov eax, dword ptr [esp + 0x18]
            lea edx, [eax + eax*4]
            cmp word ptr [esi + edx*8 + 6], 0
            lea ecx, [esi + edx*8 + 6]
            jne L0052371c
            mov word ptr [ecx], 0xffff
            mov eax, dword ptr [esp + 0x18]
    L0052371c:
            inc eax
            cmp eax, edi
            mov dword ptr [esp + 0x18], eax
            jb L005236ec
    L00523725:
            push ebp
            call BrResFree
            add esp, 4
            push edi
            push esi
            push 7
            call DfPush
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            pop ecx
            ret 0x10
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
            nop
    }
}
