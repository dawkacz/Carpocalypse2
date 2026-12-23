/* Original assembly of NetRaceUp. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00466c00
int C2_NAKED C2_HOOK_FASTCALL NetRaceUp(tFrontend_spec* pFrontend) {
    __asm {
            push ecx
            push ebp
            mov ebp, ecx
            push esi
            mov dword ptr [esp + 8], ebp
            call PDGetTotalTime
            mov esi, dword ptr [gFrontend_net_last_roll]
            mov ecx, eax
            sub ecx, esi
            mov dword ptr [gFrontend_net_current_roll], eax
            cmp ecx, 0x12c
            jge L00466c2b
            xor eax, eax
            pop esi
            pop ebp
            pop ecx
            ret
    L00466c2b:
            mov dword ptr [gFrontend_net_last_roll], eax
            mov eax, dword ptr [ebp + 0x87d4]
            mov ecx, dword ptr [ebp + 0x87d8]
            push edi
            cmp eax, ecx
            push ebx
            jle L00466c49
            dec eax
            mov dword ptr [ebp + 0x87d4], eax
    L00466c49:
            mov edx, dword ptr [ebp + 0x87d8]
            mov eax, dword ptr [ebp + 0x87d4]
            mov ecx, dword ptr [ebp + 0x87dc]
            sub eax, edx
            cmp edx, ecx
            jg L00466cbe
            lea ecx, [eax + eax*8]
            shl ecx, 4
            add ecx, eax
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea ebx, [ecx*4 + gRace_list]
            lea eax, [eax + eax*2]
            lea ecx, [edx + eax*2]
            lea ebp, [ebp + ecx*8 + 0x189]
    L00466c84:
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            add ebx, 0x244
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            add ebp, 0x158
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            inc edx
            rep movsb
            mov ecx, dword ptr [esp + 0x10]
            cmp edx, dword ptr [ecx + 0x87dc]
            jle L00466c84
            mov ebp, ecx
    L00466cbe:
            mov ecx, ebp
            call FuckWithWidths
            xor edx, edx
            mov ecx, ebp
            call MungeButtonModels
            xor eax, eax
            pop ebx
            pop edi
            pop esi
            pop ebp
            pop ecx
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
    }
}
