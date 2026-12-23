/* Original assembly of PlayFlic. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00462930
int C2_NAKED C2_HOOK_FASTCALL PlayFlic(int pIndex, tU32 pSize, tS8* pData_ptr, br_pixelmap* pDest_pixelmap, int pX_offset, int pY_offset, tPlayFlic_DoPerFrame DoPerFrame, int pInterruptable, int pFrame_rate) {
    __asm {
            sub esp, 0x70
            mov eax, dword ptr [esp + 0x8c]
            push ebx
            push edi
            push eax
            mov eax, dword ptr [esp + 0x8c]
            xor ebx, ebx
            push eax
            mov eax, dword ptr [esp + 0x8c]
            push eax
            mov eax, dword ptr [esp + 0x8c]
            push eax
            mov eax, dword ptr [esp + 0x8c]
            push eax
            push edx
            lea edx, [esp + 0x20]
            lea eax, [ecx + ecx*8]
            push edx
            mov edx, ecx
            mov ecx, dword ptr [eax*4 + gMain_flic_list]
            xor edi, edi
            mov dword ptr [esp + 0x28], ebx
            call StartFlic
            test eax, eax
            je L0046298b
            or eax, 0xffffffff
            pop edi
            pop ebx
            add esp, 0x70
            ret 0x1c
    L0046298b:
            push esi
            push ebp
            mov ebp, dword ptr [esp + 0x94]
    L00462994:
            mov eax, dword ptr [esp + 0x98]
            test eax, eax
            je L004629a8
            call AnyKeyDown
            test eax, eax
            jne L00462a07
    L004629a8:
            test edi, edi
            jne L00462a07
            call PDGetTotalTime
            mov esi, eax
            mov eax, dword ptr [gSound_time]
            test eax, eax
            je L004629d7
            cmp esi, eax
            jb L004629d7
            mov edx, dword ptr [gSound_ID]
            mov ecx, dword ptr [gEffects_outlet]
            call DRS3StartSound
            mov dword ptr [gSound_time], edi
    L004629d7:
            mov eax, dword ptr [esp + 0x40]
            mov ecx, esi
            sub ecx, ebx
            cmp ecx, eax
            jb L00462994
            lea ecx, [esp + 0x10]
            mov ebx, esi
            call PlayNextFlicFrame
            mov edi, eax
            call ebp
            mov eax, dword ptr [gDark_mode]
            test eax, eax
            jne L00462a00
            call EnsurePaletteUp
    L00462a00:
            call ServiceGame
            jmp L00462994
    L00462a07:
            call ServiceGame
            mov eax, dword ptr [esp + 0x78]
            test eax, eax
            je L00462a32
            mov edx, dword ptr [esp + 0x14]
            push edx
            call BrMemFree
            mov ecx, dword ptr [esp + 0x7c]
            add esp, 4
            mov dword ptr [esp + 0x14], 0
            call PFfclose
    L00462a32:
            pop ebp
            pop esi
            pop edi
            xor eax, eax
            pop ebx
            add esp, 0x70
            ret 0x1c
            nop
            nop
    }
}
