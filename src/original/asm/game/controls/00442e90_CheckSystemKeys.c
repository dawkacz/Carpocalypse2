/* Original assembly of CheckSystemKeys. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00442e90
void C2_NAKED C2_HOOK_FASTCALL CheckSystemKeys(int pRacing) {
    __asm {
            push ebx
            push esi
            push edi
            mov ebx, ecx
            call PDGetTotalTime
            mov esi, eax
            call CheckQuit
            call PDGetTotalTime
            mov ecx, eax
            sub ecx, esi
            call AddLostTime
            call CheckKeysForMouldiness
            mov esi, offset gToggle_array
            mov edi, 0xfffffffe
    L00442ebe:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L00442ecd
            test ebx, ebx
            je L00442f62
    L00442ecd:
            mov eax, dword ptr [gTyping]
            test eax, eax
            jne L00442edf
            mov eax, dword ptr [gEntering_message]
            test eax, eax
            je L00442ee4
    L00442edf:
            cmp dword ptr [esi + 4], edi
            je L00442f62
    L00442ee4:
            mov ecx, dword ptr [esi]
            cmp ecx, edi
            je L00442ef3
            call KeyIsDownNoMouldiness
            test eax, eax
            je L00442f51
    L00442ef3:
            mov ecx, dword ptr [esi + 4]
            cmp ecx, edi
            jne L00442f41
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L00442f41
            xor ecx, ecx
            call PDKeyDown
            test eax, eax
            jne L00442f3d
            mov ecx, 1
            call PDKeyDown
            test eax, eax
            jne L00442f3d
            mov ecx, 2
            call PDKeyDown
            test eax, eax
            jne L00442f3d
            mov ecx, 3
            call PDKeyDown
            test eax, eax
            jne L00442f3d
            mov eax, 1
            jmp L00442f46
    L00442f3d:
            xor eax, eax
            jmp L00442f46
    L00442f41:
            call KeyIsDown
    L00442f46:
            test eax, eax
            je L00442f51
            mov eax, 1
            jmp L00442f53
    L00442f51:
            xor eax, eax
    L00442f53:
            cmp dword ptr [esi + 0x10], eax
            je L00442f62
            test eax, eax
            mov dword ptr [esi + 0x10], eax
            je L00442f62
            call dword ptr [esi + 0x14]
    L00442f62:
            add esi, 0x18
            cmp esi, offset gEdit_mode_names
            jb L00442ebe
            test ebx, ebx
            je L00442f83
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00442f83
            call CheckOtherRacingKeys
    L00442f83:
            pop edi
            pop esi
            pop ebx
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
    }
}
