/* Original assembly of BrDevFindMany. devlist.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528930
br_error C2_NAKED C2_HOOK_CDECL BrDevFindMany(br_device** devices, br_int_32* ndevices, br_int_32 max_devices, const char* pattern) {
    __asm {
            mov eax, dword ptr [fw+0x46c]
            sub esp, 0x100
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L00528979
            lea eax, [esp + 0x10]
            push 0x100
            push eax
            push 0x1a4
            call BrSystemConfigQueryString
            mov al, byte ptr [esp + 0x1c]
            add esp, 0xc
            test al, al
            je L0052896f
            lea ecx, [esp + 0x10]
            push ecx
            call BrDevAddConfig
            add esp, 4
    L0052896f:
            mov dword ptr [fw+0x46c], 1
    L00528979:
            mov eax, dword ptr [fw+0x464]
            xor esi, esi
            xor ebx, ebx
            test eax, eax
            jle L005289db
            mov edi, dword ptr [esp + 0x114]
            mov ebp, dword ptr [esp + 0x11c]
    L00528994:
            mov edx, dword ptr [fw+0x460]
            mov eax, dword ptr [edx + esi*8]
            test eax, eax
            je L005289d1
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x14]
            mov edx, dword ptr [esp + 0x124]
            add esp, 4
            push eax
            push edx
            call BrNamePatternMatch
            add esp, 8
            test eax, eax
            je L005289d1
            inc ebx
            add edi, 4
            cmp ebx, ebp
            jge L005289f5
            mov eax, dword ptr [fw+0x460]
            mov ecx, dword ptr [eax + esi*8]
            mov dword ptr [edi], ecx
    L005289d1:
            mov eax, dword ptr [fw+0x464]
            inc esi
            cmp esi, eax
            jl L00528994
    L005289db:
            mov eax, dword ptr [esp + 0x118]
            test eax, eax
            je L005289e8
            mov dword ptr [eax], ebx
    L005289e8:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
            ret
    L005289f5:
            pop edi
            pop esi
            pop ebp
            mov eax, 0x1004
            pop ebx
            add esp, 0x100
            ret
    }
}
