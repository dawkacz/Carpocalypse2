/* Original assembly of UpdateScrollPositions. interface-scrollers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00467a70
void C2_NAKED C2_HOOK_FASTCALL UpdateScrollPositions(tFrontend_spec* pFrontend) {
    __asm {
            push ecx
            mov eax, dword ptr [gCurrent_frontend_spec]
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            cmp eax, offset gFrontend_MAIN
            push edi
            mov dword ptr [esp + 0x10], ebp
            jne L00467a8c
            call RefreshRacesScroller
    L00467a8c:
            cmp dword ptr [gCurrent_frontend_spec], 0x5b39b8
            jne L00467b21
            mov edx, dword ptr [ebp + 0x87d8]
            mov eax, dword ptr [ebp + 0x87d4]
            mov ecx, dword ptr [ebp + 0x87dc]
            sub eax, edx
            cmp edx, ecx
            jg L00467b11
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
    L00467ad7:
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
            jle L00467ad7
            mov ebp, ecx
    L00467b11:
            mov ecx, ebp
            call FuckWithWidths
            xor edx, edx
            mov ecx, ebp
            call MungeButtonModels
    L00467b21:
            pop edi
            pop esi
            pop ebp
            pop ebx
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
    }
}
