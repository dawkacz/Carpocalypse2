/* Original assembly of NetNowIPXLocalTarget2String. win32net.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051a010
void C2_NAKED C2_HOOK_FASTCALL NetNowIPXLocalTarget2String(char* pString, struct sockaddr* pSock_addr) {
    __asm {
            xor eax, eax
            mov al, byte ptr [edx + 0xd]
            and eax, 0xff
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 0xc]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 0xb]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 0xa]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 9]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 8]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 7]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 6]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 5]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 4]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 3]
            push eax
            xor eax, eax
            mov al, byte ptr [edx + 2]
            push eax
            push offset gMatchFloat_00661a34
            push ecx
            call sprintf
            add esp, 0x38
            ret
            nop
            nop
            nop
            nop
    }
}
