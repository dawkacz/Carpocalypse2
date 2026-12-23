/* Original assembly of BrSystemConfigLoad. sys_conf.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00530a90
br_error C2_NAKED C2_HOOK_CDECL BrSystemConfigLoad(br_token t, char* Param1, void* Param2) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x104
            sub eax, 0x1a1
            push esi
            push edi
            je L00530c28
            dec eax
            je L00530ac5
            push offset gMatchFloat_0066ca54
            call BrFailure
            add esp, 4
            mov eax, 0x1002
            pop edi
            pop esi
            add esp, 0x104
            ret
    L00530ac5:
            mov esi, dword ptr [esp + 0x118]
            mov edi, dword ptr [esp + 0x114]
            push esi
            push edi
            call HostIniSectionExists
            add esp, 8
            test eax, eax
            jne L00530aef
            mov eax, 0x1002
            pop edi
            pop esi
            add esp, 0x104
            ret
    L00530aef:
            lea eax, [esp + 0xa]
            lea ecx, [esp + 0xc]
            push eax
            push 0xff
            push ecx
            push offset gMatchString_0066c884
            push esi
            push edi
            call HostIniQuery
            add esp, 0x18
            cmp word ptr [esp + 0xa], 0
            je L00530b2a
            mov eax, dword ptr [fw+0x468]
            lea edx, [esp + 0xc]
            push edx
            push 0x1a3
            push eax
            call BrAssociativeArraySetEntry
    L00530b2a:
            lea ecx, [esp + 0xa]
            lea edx, [esp + 0xc]
            push ecx
            push 0xff
            push edx
            push offset gMatchString_0066c894
            push esi
            push edi
            call HostIniQuery
            add esp, 0x18
            cmp word ptr [esp + 0xa], 0
            je L00530b66
            mov ecx, dword ptr [fw+0x468]
            lea eax, [esp + 0xc]
            push eax
            push 0x1a4
            push ecx
            call BrAssociativeArraySetEntry
    L00530b66:
            lea edx, [esp + 0xa]
            lea eax, [esp + 0xc]
            push edx
            push 0xff
            push eax
            push offset gMatchString_0066c8a4
            push esi
            push edi
            call HostIniQuery
            add esp, 0x18
            cmp word ptr [esp + 0xa], 0
            je L00530ba2
            mov edx, dword ptr [fw+0x468]
            lea ecx, [esp + 0xc]
            push ecx
            push 0x1a6
            push edx
            call BrAssociativeArraySetEntry
    L00530ba2:
            lea eax, [esp + 0xa]
            lea ecx, [esp + 0xc]
            push eax
            push 0xff
            push ecx
            push offset gMatchString_0066c8b4
            push esi
            push edi
            call HostIniQuery
            add esp, 0x18
            cmp word ptr [esp + 0xa], 0
            je L00530bdd
            mov eax, dword ptr [fw+0x468]
            lea edx, [esp + 0xc]
            push edx
            push 0x1a5
            push eax
            call BrAssociativeArraySetEntry
    L00530bdd:
            lea ecx, [esp + 0xa]
            lea edx, [esp + 0xc]
            push ecx
            push 0xff
            push edx
            push offset gMatchFloat_0066c8c4
            push esi
            push edi
            call HostIniQuery
            add esp, 0x18
            cmp word ptr [esp + 0xa], 0
            je L00530d71
            mov ecx, dword ptr [fw+0x468]
            lea eax, [esp + 0xc]
            push eax
            push 0x1a5
            push ecx
            call BrAssociativeArraySetEntry
            xor eax, eax
            pop edi
            pop esi
            add esp, 0x104
            ret
    L00530c28:
            mov esi, dword ptr [esp + 0x114]
            mov edi, dword ptr [esp + 0x118]
            lea edx, [esp + 0xa]
            lea eax, [esp + 0xc]
            push edx
            push 0xff
            push eax
            push offset gMatchString_0066c8d8
            push esi
            push edi
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L00530d63
            mov edx, dword ptr [fw+0x468]
            lea ecx, [esp + 0xc]
            push ecx
            push 0x1a3
            push edx
            call BrAssociativeArraySetEntry
            lea eax, [esp + 0xa]
            lea ecx, [esp + 0xc]
            push eax
            push 0xff
            push ecx
            push offset gMatchString_0066c8e8
            push esi
            push edi
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L00530d63
            mov eax, dword ptr [fw+0x468]
            lea edx, [esp + 0xc]
            push edx
            push 0x1a4
            push eax
            call BrAssociativeArraySetEntry
            lea ecx, [esp + 0xa]
            lea edx, [esp + 0xc]
            push ecx
            push 0xff
            push edx
            push offset gMatchString_0066c8f8
            push esi
            push edi
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L00530d63
            mov ecx, dword ptr [fw+0x468]
            lea eax, [esp + 0xc]
            push eax
            push 0x1a6
            push ecx
            call BrAssociativeArraySetEntry
            lea edx, [esp + 0xa]
            lea eax, [esp + 0xc]
            push edx
            push 0xff
            push eax
            push offset gMatchString_0066c908
            push esi
            push edi
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L00530d63
            mov edx, dword ptr [fw+0x468]
            lea ecx, [esp + 0xc]
            push ecx
            push 0x1a5
            push edx
            call BrAssociativeArraySetEntry
            lea eax, [esp + 0xa]
            lea ecx, [esp + 0xc]
            push eax
            push 0xff
            push ecx
            push offset gMatchFloat_0066c918
            push esi
            push edi
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L00530d63
            mov eax, dword ptr [fw+0x468]
            lea edx, [esp + 0xc]
            push edx
            push 0x1a5
            push eax
            call BrAssociativeArraySetEntry
            xor eax, eax
            pop edi
            pop esi
            add esp, 0x104
            ret
    L00530d63:
            mov eax, 0x1002
            pop edi
            pop esi
            add esp, 0x104
            ret
    L00530d71:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x104
            ret
            nop
            nop
            nop
            nop
    }
}
