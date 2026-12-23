/* Original assembly of DrawSinglePowerupIcon. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004daff0
int C2_NAKED C2_HOOK_FASTCALL DrawSinglePowerupIcon(int pDraw, int pTime, tPowerup* pPowerup, tHeadup_icon* pIcon, int pX, int pY, int pUpdate_x) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [esp + 0x14]
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x10], edx
            test eax, eax
            mov edi, ecx
            je L004db04f
            cmp dword ptr [eax + 4], 4
            jge L004db04f
            mov ecx, dword ptr [esp + 0x20]
            test edi, edi
            mov esi, dword ptr [ecx + 0x18]
            mov ebx, dword ptr [esi*4 + gFizzle_in]
            mov esi, dword ptr [esp + 0x28]
            je L004db031
            push edx
            mov edx, dword ptr [esp + 0x30]
            push 1
            push ecx
            push eax
            mov ecx, esi
            call PrintPowerupIconIn3D
    L004db031:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L004db1aa
            xor eax, eax
            mov ax, word ptr [ebx + 0x34]
            add eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x14
    L004db04f:
            mov ebp, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x28]
            mov esi, dword ptr [esp + 0x20]
            test edi, edi
            je L004db071
            push edx
            push 0
            push esi
            push eax
            mov edx, ebp
            mov ecx, ebx
            call PrintPowerupIconIn3D
            mov edx, dword ptr [esp + 0x10]
    L004db071:
            mov eax, dword ptr [esi + 0x34]
            test eax, eax
            jge L004db092
            mov eax, dword ptr [esi + 0x30]
            lea ecx, [esp + 0x14]
            neg eax
            push eax
            push 0x58f418
            push ecx
            call sprintf
            add esp, 0xc
            jmp L004db0a6
    L004db092:
            jle L004db0c0
            mov ecx, dword ptr [esi + 0x30]
            push 1
            push 0
            push 0
            lea edx, [esp + 0x20]
            call TimerString
    L004db0a6:
            test edi, edi
            je L004db17c
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [eax + 0x294]
            add edx, ebx
            jmp L004db15a
    L004db0c0:
            cmp dword ptr [esi], 2
            jne L004db12e
            mov esi, dword ptr [esi + 0xc]
            mov ecx, 0
            sub esi, edx
            push 1
            sets cl
            dec ecx
            push 0
            push 0
            lea edx, [esp + 0x20]
            and ecx, esi
            call TimerString
            test edi, edi
            je L004db117
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [eax + 0x294]
            mov eax, dword ptr [eax + 0x2a0]
            add edx, ebx
            add eax, ebp
            lea ecx, [edx + 0x1e]
            push ecx
            lea ecx, [esp + 0x18]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push offset gFonts+0x3a0
            push eax
            call DRPixelmapText
    L004db117:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L004db1aa
            lea edx, [esp + 0x14]
            mov ecx, offset gFonts+0x3a0
            jmp L004db18d
    L004db12e:
            mov esi, dword ptr [esi + 0x28]
            test esi, esi
            jle L004db1aa
            push esi
            lea edx, [esp + 0x18]
            push 0x58f418
            push edx
            call sprintf
            add esp, 0xc
            test edi, edi
            je L004db17c
            mov eax, dword ptr [gCurrent_graf_data]
            mov ecx, dword ptr [eax + 0x294]
            lea edx, [ecx + ebx]
    L004db15a:
            mov eax, dword ptr [eax + 0x2a0]
            lea ecx, [edx + 0x1e]
            push ecx
            lea ecx, [esp + 0x18]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            add eax, ebp
            push offset gFonts+0x740
            push eax
            call DRPixelmapText
    L004db17c:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L004db1aa
            lea edx, [esp + 0x14]
            mov ecx, offset gFonts+0x740
    L004db18d:
            call DRTextWidth
            mov ecx, dword ptr [gCurrent_graf_data]
            add eax, dword ptr [ecx + 0x294]
            add eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x14
    L004db1aa:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0xc
            ret 0x14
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
