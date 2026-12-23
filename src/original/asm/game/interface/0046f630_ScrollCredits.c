/* Original assembly of ScrollCredits. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046f630
void C2_NAKED C2_HOOK_FASTCALL ScrollCredits(void) {
    __asm {
            push ecx
            push esi
            push edi
            call PDGetTotalTime
            sub eax, dword ptr [gCredits_scroll_start]
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_0058a0c8]
            fsubr qword ptr [gMatchDouble_0058a0d0]
            call _ftol
            mov esi, eax
            mov eax, dword ptr [gCredits_line_count]
            xor edi, edi
            test eax, eax
            jle L0046f70b
    L0046f668:
            mov eax, dword ptr [gCredits_heights]
            add esi, dword ptr [eax + edi*4]
            cmp esi, 0x1ae
            jge L0046f6fd
            cmp esi, 0x1e
            jle L0046f6fd
            mov ecx, dword ptr [gCredits_throbs]
            push 1
            push 2
            cmp dword ptr [ecx + edi*4], 0
            je L0046f6e0
            mov edx, dword ptr [gCredits_fonts]
            mov ecx, dword ptr [gCredits_texts]
            mov eax, dword ptr [edx + edi*4]
            mov ecx, dword ptr [ecx + edi*4]
            dec eax
            mov edx, 0x140
            push eax
            push esi
            call SolidPolyFontText
            mov edx, dword ptr [gFrontend_throb_factor+0x4]
            mov eax, dword ptr [gFrontend_throb_factor]
            mov ecx, dword ptr [gCredits_fonts]
            push edx
            push eax
            mov eax, dword ptr [gCredits_texts]
            mov edx, dword ptr [ecx + edi*4]
            push 1
            mov ecx, dword ptr [eax + edi*4]
            push 2
            push edx
            push esi
            mov edx, 0x140
            call TransparentPolyFontText
            jmp L0046f6fd
    L0046f6e0:
            mov ecx, dword ptr [gCredits_fonts]
            mov eax, dword ptr [gCredits_texts]
            mov edx, dword ptr [ecx + edi*4]
            mov ecx, dword ptr [eax + edi*4]
            push edx
            push esi
            mov edx, 0x140
            call SolidPolyFontText
    L0046f6fd:
            mov eax, dword ptr [gCredits_line_count]
            inc edi
            cmp edi, eax
            jl L0046f668
    L0046f70b:
            call PDGetTotalTime
            sub eax, dword ptr [gCredits_scroll_start]
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_0058a0c8]
            fild dword ptr [gCredits_total_height]
            fcompp
            fnstsw ax
            test ah, 1
            je L0046f73d
            call PDGetTotalTime
            mov dword ptr [gCredits_scroll_start], eax
    L0046f73d:
            pop edi
            pop esi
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
            nop
            nop
            nop
            nop
            nop
    }
}
