/* Original assembly of BrPrimitiveLibraryFind. devsetup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005294d0
br_error C2_NAKED C2_HOOK_CDECL BrPrimitiveLibraryFind(br_primitive_library** ppl, br_device_pixelmap* destination, br_token scalar_type) {
    __asm {
            sub esp, 0x2c
            push esi
            push edi
            mov ecx, 6
            mov esi, offset gMatchFloat_00666ddc
            lea edi, [esp + 0x18]
            mov eax, dword ptr [gMatchString_00666df8]
            rep movsd
            mov ecx, dword ptr [gMatchString_00666dfc]
            mov dl, byte ptr [gMatchData_00666e00]
            movsb
            mov dword ptr [esp + 0xc], eax
            mov eax, dword ptr [esp + 0x40]
            xor edi, edi
            sub eax, 0xb
            mov dword ptr [esp + 8], 0
            mov dword ptr [esp + 0x10], ecx
            mov byte ptr [esp + 0x14], dl
            je L00529532
            dec eax
            jne L0052954e
            lea eax, [esp + 0x2b]
            push offset gMatchString_00666e04
            push eax
            call BrStrCpy
            add esp, 8
            mov byte ptr [esp + 0x13], 0x66
            jmp L00529549
    L00529532:
            lea ecx, [esp + 0x2b]
            push offset gMatchString_00666e0c
            push ecx
            call BrStrCpy
            add esp, 8
            mov byte ptr [esp + 0x13], 0x78
    L00529549:
            mov edi, 1
    L0052954e:
            mov eax, dword ptr [esp + 8]
            mov esi, dword ptr [esp + 0x3c]
            test eax, eax
            jne L0052956e
            test esi, esi
            je L0052956e
            mov edx, dword ptr [esi]
            lea eax, [esp + 8]
            push 0x58
            push eax
            push esi
            call dword ptr [edx + 0x2c]
            add esp, 0xc
    L0052956e:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L005295ae
            test esi, esi
            je L005295ae
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x40]
            push 0x5f
            push edx
            push esi
            mov dword ptr [esp + 0x4c], 0
            call dword ptr [ecx + 0x2c]
            add esp, 0xc
            test eax, eax
            jne L005295ae
            mov eax, dword ptr [esp + 0x40]
            test eax, eax
            je L005295ae
            mov ecx, dword ptr [eax]
            lea edx, [esp + 8]
            push 0x58
            push edx
            push eax
            call dword ptr [ecx + 0x2c]
            add esp, 0xc
    L005295ae:
            test edi, edi
            je L005295d0
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L005295ee
            lea eax, [esp + 0x18]
            push 0
            push eax
            lea ecx, [esp + 0x10]
            push 0x34
            push ecx
            call BrDevContainedFind
            add esp, 0x10
    L005295d0:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L005295ee
            push 0
            push offset gMatchFloat_00666e14
            lea edx, [esp + 0x10]
            push 0x34
            push edx
            call BrDevContainedFind
            add esp, 0x10
    L005295ee:
            test edi, edi
            je L00529621
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L00529650
            lea eax, [esp + 0xc]
            push 0
            push eax
            push 0
            call BrDevCheckAdd
            add esp, 0xc
            lea ecx, [esp + 0x18]
            lea edx, [esp + 8]
            push 0
            push ecx
            push 0x34
            push edx
            call BrDevContainedFind
            add esp, 0x10
    L00529621:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L00529650
            push 0
            push offset gMatchString_00666e28
            push 0
            call BrDevCheckAdd
            add esp, 0xc
            lea eax, [esp + 8]
            push 0
            push offset gMatchFloat_00666e34
            push 0x34
            push eax
            call BrDevContainedFind
            add esp, 0x10
    L00529650:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L00529663
            mov eax, 0x1002
            pop edi
            pop esi
            add esp, 0x2c
            ret
    L00529663:
            mov ecx, dword ptr [esp + 0x38]
            pop edi
            pop esi
            mov dword ptr [ecx], eax
            xor eax, eax
            add esp, 0x2c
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
