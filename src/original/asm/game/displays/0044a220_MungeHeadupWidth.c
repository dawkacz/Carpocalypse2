/* Original assembly of MungeHeadupWidth. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044a220
int C2_NAKED C2_HOOK_FASTCALL MungeHeadupWidth(tHeadup* pHeadup) {
    __asm {
            push esi
            mov esi, ecx
            push edi
            xor edi, edi
            mov eax, dword ptr [esi]
            cmp eax, 5
            jne L0044a232
            xor eax, eax
            pop edi
            pop esi
            ret
    L0044a232:
            cmp eax, 2
            jne L0044a2e3
            lea edx, [esi + 0x4c]
            mov ecx, edx
            mov al, byte ptr [ecx]
            test al, al
            je L0044a255
    L0044a246:
            inc ecx
            test al, al
            jl L0044a374
            mov al, byte ptr [ecx]
            test al, al
            jne L0044a246
    L0044a255:
            xor ecx, ecx
    L0044a257:
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [esi + 0x30], ecx
            sub eax, 0
            je L0044a2d8
            dec eax
            je L0044a2a8
            dec eax
            jne L0044a36f
            test ecx, ecx
            mov ecx, dword ptr [esi + 0x148]
            je L0044a28f
            call DRTextCleverWidth
            mov ecx, dword ptr [esi + 0xc]
            mov edi, eax
            cdq
            sub eax, edx
            sar eax, 1
            sub ecx, eax
            mov eax, edi
            mov dword ptr [esi + 4], ecx
            pop edi
            pop esi
            ret
    L0044a28f:
            call DRTextWidth
            mov edi, eax
            cdq
            sub eax, edx
            mov edx, dword ptr [esi + 0xc]
            sar eax, 1
            sub edx, eax
            mov eax, edi
            mov dword ptr [esi + 4], edx
            pop edi
            pop esi
            ret
    L0044a2a8:
            test ecx, ecx
            mov ecx, dword ptr [esi + 0x148]
            je L0044a2c6
            call DRTextCleverWidth
            mov edi, eax
            mov eax, dword ptr [esi + 0xc]
            sub eax, edi
            mov dword ptr [esi + 4], eax
            mov eax, edi
            pop edi
            pop esi
            ret
    L0044a2c6:
            call DRTextWidth
            mov ecx, dword ptr [esi + 0xc]
            mov edi, eax
            sub ecx, edi
            mov dword ptr [esi + 4], ecx
            pop edi
            pop esi
            ret
    L0044a2d8:
            mov edx, dword ptr [esi + 0xc]
            mov eax, edi
            mov dword ptr [esi + 4], edx
            pop edi
            pop esi
            ret
    L0044a2e3:
            cmp eax, 4
            jne L0044a2ed
            xor eax, eax
            pop edi
            pop esi
            ret
    L0044a2ed:
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [esi + 0x30], 0
            sub eax, 0
            je L0044a369
            dec eax
            je L0044a339
            dec eax
            jne L0044a36f
            mov ecx, dword ptr [esi + 0x14c]
            mov edx, dword ptr [gBack_screen]
            lea eax, [esi + 0x4c]
            push eax
            push ecx
            push edx
            call BrPixelmapTextWidth
            mov di, ax
            mov ecx, dword ptr [esi + 0xc]
            and edi, 0xffff
            add esp, 0xc
            mov eax, edi
            cdq
            sub eax, edx
            sar eax, 1
            sub ecx, eax
            mov eax, edi
            mov dword ptr [esi + 4], ecx
            pop edi
            pop esi
            ret
    L0044a339:
            mov eax, dword ptr [esi + 0x14c]
            mov ecx, dword ptr [gBack_screen]
            lea edx, [esi + 0x4c]
            push edx
            push eax
            push ecx
            call BrPixelmapTextWidth
            mov edx, dword ptr [esi + 0xc]
            mov di, ax
            and edi, 0xffff
            add esp, 0xc
            sub edx, edi
            mov eax, edi
            mov dword ptr [esi + 4], edx
            pop edi
            pop esi
            ret
    L0044a369:
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [esi + 4], eax
    L0044a36f:
            mov eax, edi
            pop edi
            pop esi
            ret
    L0044a374:
            mov ecx, 1
            jmp L0044a257
            nop
            nop
    }
}
