/* Original assembly of FUN_004f1030. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f1030
void C2_NAKED C2_HOOK_FASTCALL FUN_004f1030(tPhysics_object* pObject, int pMode, br_actor* pActor) {
    __asm {
            push esi
            mov esi, dword ptr [ecx + 0x23c]
            push edi
            mov edi, edx
            cmp edi, 0xe
            jne L004f10b3
            test ecx, ecx
            je L004f10a4
            test esi, esi
            je L004f10a4
            cmp byte ptr [ecx + 0x238], 1
            jne L004f10a4
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004f1061
            cmp eax, 2
            je L004f10a4
            cmp eax, 3
            je L004f10a4
    L004f1061:
            mov edx, dword ptr [gSize_powerup_queue]
            cmp edx, 0x32
            jge L004f10a4
            cmp dword ptr [esi + 0xc], 5
            jle L004f10a4
            mov esi, dword ptr [esp + 0xc]
            lea eax, [edx + edx*2]
            shl eax, 2
            inc edx
            mov dword ptr [eax + gPowerup_queue+0x8], esi
            mov ecx, dword ptr [ecx + 0x23c]
            mov dword ptr [eax + gPowerup_queue], ecx
            mov dword ptr [eax + gPowerup_queue+0x4], 0xe
            mov dword ptr [gSize_powerup_queue], edx
            pop edi
            pop esi
            ret 4
    L004f10a4:
            mov edx, 0xe
            call FUN_004d9d00
            pop edi
            pop esi
            ret 4
    L004f10b3:
            mov edx, dword ptr [gSize_powerup_queue]
            test ecx, ecx
            je L004f10e6
            test esi, esi
            je L004f10e6
            cmp byte ptr [ecx + 0x238], 1
            jne L004f10e6
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004f10db
            cmp eax, 2
            je L004f10e6
            cmp eax, 3
            je L004f10e6
    L004f10db:
            cmp edx, 0x32
            jge L004f10e6
            cmp dword ptr [esi + 0xc], 8
            je L004f1110
    L004f10e6:
            cmp byte ptr [ecx + 0x238], 0x20
            jne L004f1137
            cmp dword ptr [gMutant_tail_state], 2
            je L004f1110
            call GetTotalTime
            sub eax, dword ptr [gINT_00705b70]
            cmp eax, 0x1d4c
            jae L004f1137
            mov edx, dword ptr [gSize_powerup_queue]
    L004f1110:
            mov ecx, dword ptr [esp + 0xc]
            lea eax, [edx + edx*2]
            shl eax, 2
            inc edx
            mov dword ptr [eax + gPowerup_queue+0x8], ecx
            mov dword ptr [eax + gPowerup_queue], 0x75bc2c
            mov dword ptr [eax + gPowerup_queue+0x4], edi
            mov dword ptr [gSize_powerup_queue], edx
    L004f1137:
            pop edi
            pop esi
            ret 4
            nop
            nop
            nop
            nop
    }
}
