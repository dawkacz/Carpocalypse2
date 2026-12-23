/* Original assembly of BrRendererFacilityFind. devsetup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00529320
br_error C2_NAKED C2_HOOK_CDECL BrRendererFacilityFind(br_renderer_facility** prf, br_device_pixelmap* destination, br_token scalar_type) {
    __asm {
            sub esp, 0x28
            push esi
            push edi
            mov ecx, 5
            mov esi, offset gMatchFloat_00666d74
            lea edi, [esp + 0x18]
            mov eax, dword ptr [gMatchString_00666d8c]
            rep movsd
            mov ecx, dword ptr [gMatchString_00666d90]
            mov dl, byte ptr [gMatchData_00666d94]
            movsw
            movsb
            mov dword ptr [esp + 0xc], eax
            mov eax, dword ptr [esp + 0x3c]
            xor edi, edi
            sub eax, 0xb
            mov dword ptr [esp + 8], 0
            mov dword ptr [esp + 0x10], ecx
            mov byte ptr [esp + 0x14], dl
            je L00529384
            dec eax
            jne L005293a0
            lea eax, [esp + 0x29]
            push offset gMatchString_00666d98
            push eax
            call BrStrCpy
            add esp, 8
            mov byte ptr [esp + 0x13], 0x66
            jmp L0052939b
    L00529384:
            lea ecx, [esp + 0x29]
            push offset gMatchString_00666da0
            push ecx
            call BrStrCpy
            add esp, 8
            mov byte ptr [esp + 0x13], 0x78
    L0052939b:
            mov edi, 1
    L005293a0:
            mov eax, dword ptr [esp + 8]
            mov esi, dword ptr [esp + 0x38]
            test eax, eax
            jne L005293c0
            test esi, esi
            je L005293c0
            mov edx, dword ptr [esi]
            lea eax, [esp + 8]
            push 0x6c
            push eax
            push esi
            call dword ptr [edx + 0x2c]
            add esp, 0xc
    L005293c0:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L00529400
            test esi, esi
            je L00529400
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x3c]
            push 0x5f
            push edx
            push esi
            mov dword ptr [esp + 0x48], 0
            call dword ptr [ecx + 0x2c]
            add esp, 0xc
            test eax, eax
            jne L00529400
            mov eax, dword ptr [esp + 0x3c]
            test eax, eax
            je L00529400
            mov ecx, dword ptr [eax]
            lea edx, [esp + 8]
            push 0x6c
            push edx
            push eax
            call dword ptr [ecx + 0x2c]
            add esp, 0xc
    L00529400:
            test edi, edi
            je L00529422
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L00529440
            lea eax, [esp + 0x18]
            push 0
            push eax
            lea ecx, [esp + 0x10]
            push 0x2a
            push ecx
            call BrDevContainedFind
            add esp, 0x10
    L00529422:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L00529440
            push 0
            push offset gMatchFloat_00666da8
            lea edx, [esp + 0x10]
            push 0x2a
            push edx
            call BrDevContainedFind
            add esp, 0x10
    L00529440:
            test edi, edi
            je L00529473
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L005294a2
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
            push 0x2a
            push edx
            call BrDevContainedFind
            add esp, 0x10
    L00529473:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L005294a2
            push 0
            push offset gMatchString_00666dbc
            push 0
            call BrDevCheckAdd
            add esp, 0xc
            lea eax, [esp + 8]
            push 0
            push offset gMatchFloat_00666dc8
            push 0x2a
            push eax
            call BrDevContainedFind
            add esp, 0x10
    L005294a2:
            mov eax, dword ptr [esp + 8]
            test eax, eax
            jne L005294b5
            mov eax, 0x1002
            pop edi
            pop esi
            add esp, 0x28
            ret
    L005294b5:
            mov ecx, dword ptr [esp + 0x34]
            pop edi
            pop esi
            mov dword ptr [ecx], eax
            xor eax, eax
            add esp, 0x28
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
    }
}
