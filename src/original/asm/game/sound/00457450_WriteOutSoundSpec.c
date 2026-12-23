/* Original assembly of WriteOutSoundSpec. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00457450
void C2_NAKED C2_HOOK_FASTCALL WriteOutSoundSpec(FILE* pF, tSpecial_volume_soundfx_data* pSpec) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            mov ebp, ecx
            mov eax, dword ptr [esi]
            cmp eax, -1
            jne L00457478
            push offset gMatchFloat_00595f40
            push ebp
            call fprintf
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00457478:
            mov eax, dword ptr [eax*4 + gSound_periodicity_choices]
            push eax
            push offset gMatchData_00595f24
            push ebp
            call fprintf
            mov eax, dword ptr [esi]
            xor edi, edi
            add esp, 0xc
            sub eax, edi
            je L004574c4
            dec eax
            jne L00457509
            mov ecx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], ecx
            sub esp, 8
            fild qword ptr [esp + 0x18]
            fmul qword ptr [gMatchDouble_00589e98]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_00595f10
            push ebp
            call fprintf
            add esp, 0x10
            jmp L00457509
    L004574c4:
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], edx
            mov eax, dword ptr [esi + 4]
            fild qword ptr [esp + 0x10]
            sub esp, 8
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x1c], edi
            sub esp, 8
            fmul qword ptr [gMatchDouble_00589e98]
            fstp qword ptr [esp + 8]
            fild qword ptr [esp + 0x20]
            fmul qword ptr [gMatchDouble_00589e98]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_00595ef0
            push ebp
            call fprintf
            add esp, 0x18
    L00457509:
            fild dword ptr [esi + 0x14]
            fmul qword ptr [gMatchDouble_00589f28]
            fmul qword ptr [gMatchDouble_00589f30]
            call _ftol
            push eax
            push offset gMatchData_00595ed4
            push ebp
            call fprintf
            mov ecx, dword ptr [esi + 0x10]
            add esp, 0xc
            push ecx
            push offset gMatchData_00595ebc
            push ebp
            call fprintf
            mov eax, dword ptr [esi + 0x10]
            add esp, 0xc
            cmp eax, edi
            jle L00457567
            lea ebx, [esi + 0x18]
    L00457548:
            xor edx, edx
            mov dx, word ptr [ebx]
            push edx
            push offset gMatchData_00595ea8
            push ebp
            call fprintf
            mov eax, dword ptr [esi + 0x10]
            add esp, 0xc
            inc edi
            add ebx, 2
            cmp edi, eax
            jl L00457548
    L00457567:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            nop
    }
}
