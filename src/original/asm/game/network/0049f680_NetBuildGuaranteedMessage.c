/* Original assembly of NetBuildGuaranteedMessage. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049f680
C2_NAKED tNet_message* C2_HOOK_FASTCALL NetBuildGuaranteedMessage(tU8 pNet_message_type, int pOption) {
    __asm {
            sub esp, 8
            push ebx
            push esi
            mov esi, edx
            mov byte ptr [esp + 0xb], cl
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            mov cl, byte ptr [esp + 0xb]
            mov edx, esi
            mov dword ptr [esp + 0xc], eax
            call NetGetContentsSize
            mov ecx, dword ptr [esp + 0xc]
            lea esi, [eax + ecx + 0x18]
            mov ecx, esi
            call NetAllocateMessage
            test eax, eax
            je L0049f6e9
            mov dl, byte ptr [esp + 0xb]
            mov byte ptr [eax + 0x18], bl
            and ebx, 0xff
            mov word ptr [eax + 0x14], 0xff
            mov word ptr [eax + 0x16], si
            mov byte ptr [eax + 0x19], dl
            mov dl, byte ptr [esp + 0xc]
            xor ecx, ecx
            mov byte ptr [eax + ebx + 0x19], 5
            mov cl, byte ptr [eax + 0x18]
            mov byte ptr [eax + ecx + 0x18], dl
    L0049f6e9:
            pop esi
            pop ebx
            add esp, 8
            ret
            nop
    }
}
