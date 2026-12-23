/* Original assembly of WorkerPedPos. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ca830
void C2_NAKED C2_HOOK_FASTCALL WorkerPedPos(tPedestrian* pPed, br_vector3* pVec) {
    __asm {
            mov eax, dword ptr [gBOOL_00744804]
            push esi
            test eax, eax
            mov esi, ecx
            jne L004ca888
            fld dword ptr [edx]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004ca871
            fld dword ptr [edx + 4]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004ca871
            fld dword ptr [edx + 8]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004ca871
            or byte ptr [esi + 8], 0x80
            pop esi
            ret
    L004ca871:
            mov ecx, dword ptr [esi]
            push -1
            call SetCharacterPosition
            mov ax, word ptr [esi + 8]
            test al, 0x80
            je L004ca888
            and al, 0x7f
            mov word ptr [esi + 8], ax
    L004ca888:
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
