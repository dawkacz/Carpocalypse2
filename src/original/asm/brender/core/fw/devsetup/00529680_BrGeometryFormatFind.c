/* Original assembly of BrGeometryFormatFind. devsetup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00529680
br_error C2_NAKED C2_HOOK_CDECL BrGeometryFormatFind(br_geometry** pgf, br_renderer* renderer, br_renderer_facility* renderer_facility, br_token scalar_type, br_token format_type) {
    __asm {
            sub esp, 0x24
            push ebx
            push esi
            push edi
            mov ecx, 5
            mov esi, offset gMatchFloat_00666e48
            lea edi, [esp + 0x18]
            rep movsd
            mov eax, dword ptr [gMatchString_00666e60]
            mov ecx, dword ptr [gMatchString_00666e64]
            mov dl, byte ptr [gMatchData_00666e68]
            mov dword ptr [esp + 0xc], eax
            mov eax, dword ptr [esp + 0x40]
            xor ebx, ebx
            sub eax, 0xb
            mov dword ptr [esp + 0x10], ecx
            movsb
            mov byte ptr [esp + 0x14], dl
            je L005296db
            dec eax
            jne L005296f7
            lea eax, [esp + 0x27]
            push offset gMatchString_00666e6c
            push eax
            call BrStrCpy
            add esp, 8
            mov byte ptr [esp + 0x13], 0x66
            jmp L005296f2
    L005296db:
            lea ecx, [esp + 0x27]
            push offset gMatchString_00666e74
            push ecx
            call BrStrCpy
            add esp, 8
            mov byte ptr [esp + 0x13], 0x78
    L005296f2:
            mov ebx, 1
    L005296f7:
            mov edi, dword ptr [esp + 0x38]
            mov esi, dword ptr [esp + 0x44]
            push 0
            push 0
            mov edx, dword ptr [edi]
            lea eax, [esp + 0x48]
            push esi
            push eax
            push edi
            call dword ptr [edx + 0x60]
            add esp, 0x14
            test eax, eax
            jne L00529727
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x40]
            mov dword ptr [ecx], edx
            pop edi
            pop esi
            pop ebx
            add esp, 0x24
            ret
    L00529727:
            mov eax, dword ptr [esp + 0x3c]
            test eax, eax
            jne L00529747
            mov eax, dword ptr [edi]
            lea ecx, [esp + 0x3c]
            push 0x6c
            push ecx
            push edi
            call dword ptr [eax + 0x2c]
            mov eax, dword ptr [esp + 0x48]
            add esp, 0xc
            test eax, eax
            je L00529771
    L00529747:
            mov edx, dword ptr [eax]
            push 0
            push 0
            lea ecx, [esp + 0x48]
            push esi
            push ecx
            push eax
            call dword ptr [edx + 0x60]
            add esp, 0x14
            test eax, eax
            jne L00529771
            mov edx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [edx], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x24
            ret
    L00529771:
            test ebx, ebx
            je L005297a1
            lea ecx, [esp + 0x18]
            push 0
            push ecx
            lea edx, [esp + 0x48]
            push esi
            push edx
            call BrDevContainedFind
            add esp, 0x10
            test eax, eax
            jne L005297a1
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x40]
            mov dword ptr [eax], ecx
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x24
            ret
    L005297a1:
            push 0
            push offset gMatchString_00666e7c
            lea edx, [esp + 0x48]
            push esi
            push edx
            call BrDevContainedFind
            add esp, 0x10
            test eax, eax
            jne L005297cd
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x40]
            mov dword ptr [eax], ecx
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x24
            ret
    L005297cd:
            test ebx, ebx
            je L0052980e
            lea edx, [esp + 0xc]
            push 0
            push edx
            push 0
            call BrDevCheckAdd
            add esp, 0xc
            lea eax, [esp + 0x18]
            lea ecx, [esp + 0x40]
            push 0
            push eax
            push esi
            push ecx
            call BrDevContainedFind
            add esp, 0x10
            test eax, eax
            jne L0052980e
            mov edx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [edx], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x24
            ret
    L0052980e:
            push 0
            push offset gMatchString_00666e8c
            push 0
            call BrDevCheckAdd
            add esp, 0xc
            lea ecx, [esp + 0x40]
            push 0
            push offset gMatchString_00666e98
            push esi
            push ecx
            call BrDevContainedFind
            add esp, 0x10
            test eax, eax
            jne L0052984b
            mov edx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [edx], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x24
            ret
    L0052984b:
            pop edi
            pop esi
            mov eax, 0x1002
            pop ebx
            add esp, 0x24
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
