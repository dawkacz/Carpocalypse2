/* Original assembly of RefreshRacesScroller. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00467b30
void C2_NAKED C2_HOOK_FASTCALL RefreshRacesScroller(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [gRace_groups]
            push ebx
            push ebp
            mov ebp, ecx
            mov ecx, dword ptr [gCurrent_race_group]
            push esi
            sub ecx, eax
            mov eax, 0x2aaaaaab
            imul ecx
            sar edx, 1
            mov ecx, edx
            mov eax, edx
            shr ecx, 0x1f
            add eax, ecx
            mov ecx, 0xa
            cdq
            idiv ecx
            push edi
            mov ecx, 0x4e
            mov dword ptr [esp + 0x14], ebp
            lea ebx, [edx + 1]
            push ebx
            call IString_Get
            lea edx, [esp + 0x20]
            push eax
            push offset gMatchString_0058fd6c
            push edx
            call sprintf
            lea edi, [esp + 0x2c]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0x10
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0x439]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            lea eax, [ebx*4 - 4]
            and ecx, 3
            mov dword ptr [esp + 0x10], eax
            rep movsb
            mov ebx, dword ptr [ebp + 0x87a4]
            mov ecx, dword ptr [ebp + 0x87a8]
            cmp ebx, ecx
            jg L00467c80
            lea ecx, [eax + eax*8]
            shl ecx, 4
            add ecx, eax
            mov eax, ebx
            shl eax, 3
            sub eax, ebx
            lea ebp, [ecx*4 + gRace_list+0x190]
            mov ecx, dword ptr [esp + 0x14]
            lea edx, [eax + eax*2]
            lea eax, [ebx + edx*2]
            lea edx, [ecx + eax*8 + 0x16c]
    L00467bf2:
            lea edi, [ebp - 0x190]
            or ecx, 0xffffffff
            xor eax, eax
            lea esi, [edx + 0x1d]
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [esp + 0x18], esi
            mov eax, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x18]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            and ecx, 3
            rep movsb
            mov esi, dword ptr [gProgram_state+0x78]
            xor ecx, ecx
            cmp eax, esi
            sete cl
            mov dword ptr [edx], ecx
            mov eax, dword ptr [ebp]
            test eax, eax
            je L00467c48
            mov dword ptr [edx - 0x2c], 2
            mov dword ptr [edx - 0x28], 3
            jmp L00467c56
    L00467c48:
            mov dword ptr [edx - 0x2c], 0
            mov dword ptr [edx - 0x28], 1
    L00467c56:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            inc eax
            add ebp, 0x244
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [ecx + 0x87a8]
            inc ebx
            add edx, 0x158
            cmp ebx, eax
            jle L00467bf2
            mov ebp, ecx
    L00467c80:
            mov ecx, ebp
            call FuckWithWidths
            mov ecx, dword ptr [gIs_boundary_race]
            mov eax, dword ptr [gProgram_state+0x78]
            test ecx, ecx
            jne L00467cac
            mov ecx, dword ptr [gProgram_state+0x84]
            test ecx, ecx
            jne L00467cac
            mov dword ptr [ebp + 0xac0], 0xffffffff
            jmp L00467cb6
    L00467cac:
            mov dword ptr [ebp + 0xac0], 1
    L00467cb6:
            push 4
            push eax
            call sub_576c00
            add esp, 8
            xor edx, edx
            mov ecx, ebp
            call MungeButtonModels
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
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
    }
}
