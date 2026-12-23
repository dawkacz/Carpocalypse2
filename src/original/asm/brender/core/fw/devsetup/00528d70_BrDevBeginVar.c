/* Original assembly of BrDevBeginVar. devsetup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528d70
br_error C2_NAKED C2_HOOK_CDECL BrDevBeginVar(br_pixelmap** ppm, const char* setup_string, ...) {
    __asm {
            sub esp, 0x200
            push esi
            push edi
            lea esi, [esp + 0x214]
            xor edi, edi
    L00528d81:
            cmp edi, 0x40
            jne L00528d93
            push offset gMatchFloat_00666cf0
            call BrFailure
            add esp, 4
    L00528d93:
            mov eax, dword ptr [esi]
            add esi, 4
            test eax, eax
            je L00528dad
            add esi, 4
            mov dword ptr [esp + edi*8 + 8], eax
            inc edi
            mov eax, dword ptr [esi - 4]
            mov dword ptr [esp + edi*8 + 4], eax
            jmp L00528d81
    L00528dad:
            mov edx, dword ptr [esp + 0x210]
            lea eax, [edi*8]
            lea ecx, [esp + 8]
            mov dword ptr [esp + eax + 8], 0
            mov dword ptr [esp + eax + 0xc], 0
            mov eax, dword ptr [esp + 0x20c]
            push ecx
            push edx
            push eax
            call BrDevBeginTV
            add esp, 0xc
            pop edi
            pop esi
            add esp, 0x200
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
