/* Original assembly of ARDoSingleVariedSession. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00402bd0
void C2_NAKED C2_HOOK_CDECL ARDoSingleVariedSession(int pType, uintptr_t pOwner, int pCount, ...) {
    __asm {
            mov eax, 0x1388
            call _chkstk
            mov eax, dword ptr [gPipe_buffer_start]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x1394]
            push esi
            push edi
            test eax, eax
            je L00402c57
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00402c57
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L00402c57
            mov eax, dword ptr [gReentrancy_count]
            test eax, eax
            je L00402c1f
            mov ecx, dword ptr [gLocal_buffer]
            mov edx, dword ptr [ecx]
            xor ecx, ecx
            mov dword ptr [eax*4 + gReentrancy_array_base_minus_one], edx
            call EndPipingSession2
    L00402c1f:
            mov eax, dword ptr [gReentrancy_count]
            inc eax
            mov dword ptr [gReentrancy_count], eax
            mov eax, dword ptr [gLocal_buffer]
            mov dword ptr [eax], ebp
            mov ecx, dword ptr [gLocal_buffer]
            mov dword ptr [ecx + 4], 0
            mov edx, dword ptr [gLocal_buffer]
            add edx, 8
            mov dword ptr [gLocal_buffer_size], 8
            mov dword ptr [gMr_chunky], edx
    L00402c57:
            mov eax, dword ptr [gPipe_buffer_start]
            test eax, eax
            je L00402db2
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00402db2
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L00402db2
            mov ecx, dword ptr [esp + 0x13a4]
            lea eax, [esp + 0x13a8]
            test ecx, ecx
            jle L00402cec
            mov ebx, ecx
    L00402c92:
            mov ecx, dword ptr [eax]
            add eax, 4
            add eax, 4
            test ecx, ecx
            mov edi, dword ptr [eax - 4]
            jge L00402cac
            fld dword ptr [eax]
            add eax, 4
            fstp dword ptr [esp + edi + 0x10]
            jmp L00402ce9
    L00402cac:
            mov edx, dword ptr [eax]
            add eax, 4
            mov esi, ecx
            dec esi
            je L00402ce5
            dec esi
            je L00402cde
            sub esi, 2
            je L00402cd8
            test edx, edx
            je L00402ce9
            mov esi, edx
            mov edx, ecx
            lea edi, [esp + edi + 0x14]
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            jmp L00402ce9
    L00402cd8:
            mov dword ptr [esp + edi + 0x14], edx
            jmp L00402ce9
    L00402cde:
            mov word ptr [esp + edi + 0x14], dx
            jmp L00402ce9
    L00402ce5:
            mov byte ptr [esp + edi + 0x14], dl
    L00402ce9:
            dec ebx
            jne L00402c92
    L00402cec:
            mov edi, dword ptr [esp + 0x13a0]
            mov ecx, dword ptr [gPipe_callbacks]
            lea esi, [ebp + ebp*2]
            mov dword ptr [esp + 0x10], edi
            shl esi, 3
            mov eax, dword ptr [ecx + esi + 8]
            test eax, eax
            je L00402d22
            lea ecx, [esp + 0x10]
            call eax
            mov ecx, dword ptr [gPipe_callbacks]
            mov edx, dword ptr [ecx + esi + 4]
            lea esi, [eax + edx + 4]
            jmp L00402d29
    L00402d22:
            mov esi, dword ptr [ecx + esi + 4]
            add esi, 4
    L00402d29:
            mov ecx, dword ptr [gPipe_buffer_start]
            lea eax, [esi - 4]
            test ecx, ecx
            je L00402db2
            mov ecx, dword ptr [gPed_676914]
            test ecx, ecx
            jne L00402db2
            mov ecx, dword ptr [gProgram_state+0x28]
            test ecx, ecx
            je L00402db2
            mov ecx, dword ptr [gLocal_buffer_size]
            lea edx, [eax + ecx + 4]
            cmp edx, 0x3a98
            jae L00402db2
            mov ecx, dword ptr [gLocal_buffer]
            mov ebx, dword ptr [ecx + 4]
            inc ebx
            mov dword ptr [ecx + 4], ebx
            mov ecx, dword ptr [gMr_chunky]
            mov dword ptr [ecx], edi
            mov esi, dword ptr [gMr_chunky]
            add esi, 4
            test eax, eax
            mov dword ptr [gMr_chunky], esi
            je L00402d9e
            mov edi, dword ptr [gMr_chunky]
            mov ecx, eax
            mov ebx, ecx
            lea esi, [esp + 0x14]
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00402d9e:
            mov ecx, dword ptr [gMr_chunky]
            mov dword ptr [gLocal_buffer_size], edx
            add ecx, eax
            mov dword ptr [gMr_chunky], ecx
    L00402db2:
            mov ecx, 1
            call EndPipingSession2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1388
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
