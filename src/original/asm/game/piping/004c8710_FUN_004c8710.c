/* Original assembly of FUN_004c8710. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c8710
void C2_NAKED C2_HOOK_FASTCALL FUN_004c8710(uintptr_t pOwner, tU16 pValue_0, tU16 pValue_2, tU16 pValue_4, br_vector3* pVector, br_scalar pValue_20) {
    __asm {
            push ecx
            mov eax, dword ptr [esp + 0x14]
            mov word ptr [esp], dx
            mov edx, eax
            mov dword ptr [gUNK_0069410c], eax
            mov eax, dword ptr [esp + 0x10]
            push edx
            mov edx, dword ptr [esp + 0x10]
            push 0x14
            push 4
            push eax
            mov eax, dword ptr [esp + 0x18]
            push 8
            and edx, 0xffff
            push 0xc
            push edx
            mov edx, dword ptr [esp + 0x1c]
            push 4
            and eax, 0xffff
            push 2
            push eax
            push 2
            and edx, 0xffff
            push 2
            push edx
            push 0
            push 2
            push 5
            push ecx
            push 0x1c
            call ARDoSingleVariedSession
            add esp, 0x48
            pop ecx
            ret 0x10
            nop
            nop
            nop
            nop
            push ecx
            mov eax, dword ptr [esp + 0xc]
            mov word ptr [esp], dx
            mov edx, dword ptr [esp + 8]
            and eax, 0xffff
            push eax
            mov eax, dword ptr [esp + 4]
            push 4
            and edx, 0xffff
            push 2
            push edx
            push 2
            and eax, 0xffff
            push 2
            push eax
            push 0
            push 2
            push 3
            push ecx
            push 0x1d
            call ARDoSingleVariedSession
            add esp, 0x30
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
            nop
            nop
            nop
            nop
            nop
            push ecx
            mov eax, dword ptr [gCrush_space]
            push ebp
            test eax, eax
            mov dword ptr [esp + 4], ecx
            mov ebp, eax
            je L004c8862
            push edi
            push esi
            lea edi, [eax + 4]
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, 0x1f
            mov esi, edx
            rep movsd
            push ebx
            lea ecx, [ebp + 0x80]
            mov edx, 0x40
    L004c87f3:
            mov si, word ptr [eax]
            add eax, 2
            mov word ptr [ecx], si
            add ecx, 2
            dec edx
            jne L004c87f3
            mov eax, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x18]
            cdq
            and edx, 3
            lea edi, [ebp + 0x100]
            add eax, edx
            mov ebx, eax
            sar ebx, 2
            add ebx, 2
            mov ecx, ebx
            add ebx, 0x100
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            cmp ebx, 0x4000
            rep movsb
            jbe L004c8846
            push 0x7d
            call FatalError
            add esp, 4
    L004c8846:
            test bl, 1
            je L004c884c
            inc ebx
    L004c884c:
            mov edx, dword ptr [esp + 0x10]
            push ebx
            push ebp
            mov ecx, 0x26
            mov dword ptr [ebp], ebx
            call ARDoSingleSession
            pop ebx
            pop esi
            pop edi
    L004c8862:
            pop ebp
            pop ecx
            ret 0xc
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
