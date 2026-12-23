/* Original assembly of PipeNonCarObject. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004207a0
int C2_NAKED C2_HOOK_FASTCALL PipeNonCarObject(tPhysics_object* pCollision_info, void* pUser_data) {
    __asm {
            push esi
            mov esi, ecx
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004207c8
            mov edx, dword ptr [esi]
            test edx, edx
            je L004207c8
            mov eax, dword ptr [edx + 0x5c]
            test eax, eax
            je L004207c8
            xor ecx, ecx
            mov cx, word ptr [eax + 0x80]
            call AddNonCarActorToPipingSession
    L004207c8:
            mov eax, dword ptr [esi + 0x23c]
            mov cl, byte ptr [esi + 0xec]
            pop esi
            mov byte ptr [eax + 0xfc], cl
            xor eax, eax
            ret
            nop
            nop
    }
}
