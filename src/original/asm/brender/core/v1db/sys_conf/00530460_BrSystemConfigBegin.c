/* Original assembly of BrSystemConfigBegin. sys_conf.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00530460
br_error C2_NAKED C2_HOOK_CDECL BrSystemConfigBegin(void) {
    __asm {
            sub esp, 0x304
            call BrAssociativeArrayAllocate
            test eax, eax
            mov dword ptr [fw+0x468], eax
            jne L0053048d
            push offset gMatchData_0066c968
            call BrFailure
            add esp, 4
            mov eax, 0x1002
            add esp, 0x304
            ret
    L0053048d:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea eax, [esp + 0x214]
            push 0x66c948
            push eax
            call BrSprintf
            add esp, 0x18
            lea ecx, [esp + 2]
            lea edx, [esp + 4]
            lea eax, [esp + 0x204]
            push ecx
            push 0xff
            push edx
            push offset gMatchString_0066c99c
            push eax
            push 0
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L005304ea
            mov edx, dword ptr [fw+0x468]
            lea ecx, [esp + 4]
            push ecx
            push 0x1a3
            push edx
            jmp L00530524
    L005304ea:
            push offset gMatchString_0066c99c
            push 0x1a3
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L00530529
            push offset gMatchString_0066c99c
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L00530529
            push eax
            mov eax, dword ptr [fw+0x468]
            push 0x1a3
            push eax
    L00530524:
            call BrAssociativeArraySetEntry
    L00530529:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea ecx, [esp + 0x14]
            push 0x66c948
            push ecx
            call BrSprintf
            add esp, 0x18
            lea edx, [esp + 2]
            lea eax, [esp + 0x204]
            lea ecx, [esp + 4]
            push edx
            push 0xff
            push eax
            push offset gMatchString_0066c9ac
            push ecx
            push 0
            call HostRegistryQuery
            add esp, 0x18
            test eax, eax
            jne L00530585
            mov eax, dword ptr [fw+0x468]
            lea edx, [esp + 0x204]
            push edx
            push 0x1a4
            push eax
            jmp L005305c0
    L00530585:
            push offset gMatchString_0066c9ac
            push 0x1a4
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L005305c5
            push offset gMatchString_0066c9ac
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L005305c5
            mov ecx, dword ptr [fw+0x468]
            push eax
            push 0x1a4
            push ecx
    L005305c0:
            call BrAssociativeArraySetEntry
    L005305c5:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea edx, [esp + 0x14]
            push 0x66c948
            push edx
            call BrSprintf
            add esp, 0x18
            lea eax, [esp + 4]
            push offset gMatchString_0066c9bc
            push 0x1a4
            push 0
            push eax
            call LoadRegistryEntry
            test eax, eax
            jne L0053063c
            push offset gMatchString_0066c9bc
            push 0x1a4
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L0053063c
            push offset gMatchString_0066c9bc
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L0053063c
            mov ecx, dword ptr [fw+0x468]
            push eax
            push 0x1a4
            push ecx
            call BrAssociativeArraySetEntry
    L0053063c:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea edx, [esp + 0x14]
            push 0x66c948
            push edx
            call BrSprintf
            add esp, 0x18
            lea eax, [esp + 4]
            push offset gMatchString_0066c9c8
            push 0x1a6
            push 0
            push eax
            call LoadRegistryEntry
            test eax, eax
            jne L005306b3
            push offset gMatchString_0066c9c8
            push 0x1a6
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L005306b3
            push offset gMatchString_0066c9c8
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L005306b3
            mov ecx, dword ptr [fw+0x468]
            push eax
            push 0x1a6
            push ecx
            call BrAssociativeArraySetEntry
    L005306b3:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea edx, [esp + 0x14]
            push 0x66c948
            push edx
            call BrSprintf
            add esp, 0x18
            lea eax, [esp + 4]
            push offset gMatchString_0066c9d8
            push 0x1a6
            push 0
            push eax
            call LoadRegistryEntry
            test eax, eax
            jne L0053072a
            push offset gMatchString_0066c9d8
            push 0x1a6
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L0053072a
            push offset gMatchString_0066c9d8
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L0053072a
            mov ecx, dword ptr [fw+0x468]
            push eax
            push 0x1a6
            push ecx
            call BrAssociativeArraySetEntry
    L0053072a:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea edx, [esp + 0x14]
            push 0x66c948
            push edx
            call BrSprintf
            add esp, 0x18
            lea eax, [esp + 4]
            push offset gMatchString_0066c9e4
            push 0x1a5
            push 0
            push eax
            call LoadRegistryEntry
            test eax, eax
            jne L005307a1
            push offset gMatchString_0066c9e4
            push 0x1a5
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L005307a1
            push offset gMatchString_0066c9e4
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L005307a1
            mov ecx, dword ptr [fw+0x468]
            push eax
            push 0x1a5
            push ecx
            call BrAssociativeArraySetEntry
    L005307a1:
            push 0
            push 3
            push 1
            push 0x66c92c
            lea edx, [esp + 0x14]
            push 0x66c948
            push edx
            call BrSprintf
            add esp, 0x18
            lea eax, [esp + 4]
            push offset gMatchFloat_0066c9f4
            push 0x1a5
            push 0
            push eax
            call LoadRegistryEntry
            test eax, eax
            jne L00530818
            push offset gMatchFloat_0066c9f4
            push 0x1a5
            push 0x66c954
            push 0x66c95c
            call LoadIniEntry
            test eax, eax
            jne L00530818
            push offset gMatchFloat_0066c9f4
            call BrGetEnv
            add esp, 4
            test eax, eax
            je L00530818
            mov ecx, dword ptr [fw+0x468]
            push eax
            push 0x1a5
            push ecx
            call BrAssociativeArraySetEntry
    L00530818:
            push offset gMatchFloat_0066ca0c
            push 0x1a5
            call BrSetDefaultConfig
            lea edx, [esp + 0x104]
            push 0xff
            push edx
            push 0x1a5
            call BrSystemConfigQueryString
            mov al, byte ptr [esp + 0x110]
            add esp, 0xc
            test al, al
            jne L00530862
            call HostDefaultDevice
            push eax
            mov eax, dword ptr [fw+0x468]
            push 0x1a5
            push eax
            call BrAssociativeArraySetEntry
    L00530862:
            lea ecx, [esp + 0x104]
            push 0xff
            push ecx
            push 0x1a3
            call BrSystemConfigQueryString
            mov al, byte ptr [esp + 0x110]
            add esp, 0xc
            test al, al
            jne L0053089d
            mov edx, dword ptr [fw+0x468]
            push offset gMatchFloat_0066ca20
            push 0x1a3
            push edx
            call BrAssociativeArraySetEntry
    L0053089d:
            xor eax, eax
            add esp, 0x304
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
    }
}
