/* Original assembly of devAdd. devlist.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528490
br_error C2_NAKED C2_HOOK_STDCALL devAdd(br_device** pdev, br_device_begin_fn* dev_begin, const char* args, br_image* image) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            push esi
            push edi
            push eax
            call dword ptr [esp + 0x14]
            mov edi, eax
            add esp, 4
            test edi, edi
            jne L005284ae
            mov eax, 0x1002
            pop edi
            pop esi
            ret 0x10
    L005284ae:
            mov edx, dword ptr [fw+0x464]
            xor eax, eax
            test edx, edx
            jle L005284d3
            mov esi, dword ptr [fw+0x460]
            mov ecx, esi
    L005284c2:
            cmp dword ptr [ecx], 0
            je L00528577
            inc eax
            add ecx, 8
            cmp eax, edx
            jl L005284c2
    L005284d3:
            lea eax, [edx*8 + 0x80]
            push 0x24
            push eax
            push edi
            call BrResAllocate
            mov esi, eax
            add esp, 0xc
            test esi, esi
            jne L005284ff
            mov ecx, dword ptr [edi]
            push edi
            call dword ptr [ecx + 0x10]
            add esp, 4
            mov eax, 0x1003
            pop edi
            pop esi
            ret 0x10
    L005284ff:
            mov ecx, dword ptr [fw+0x464]
            xor eax, eax
            test ecx, ecx
            jle L0052852c
    L0052850b:
            mov edx, dword ptr [fw+0x460]
            lea ecx, [edx + eax*8]
            inc eax
            mov edx, dword ptr [ecx]
            mov dword ptr [esi + eax*8 - 8], edx
            mov ecx, dword ptr [ecx + 4]
            mov dword ptr [esi + eax*8 - 4], ecx
            mov ecx, dword ptr [fw+0x464]
            cmp eax, ecx
            jl L0052850b
    L0052852c:
            mov edx, dword ptr [fw+0x460]
            push edx
            call BrResFree
            mov eax, dword ptr [fw+0x464]
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [fw+0x460], esi
            add esp, 4
            mov dword ptr [esi + eax*8], edi
            mov ecx, dword ptr [fw+0x464]
            mov eax, dword ptr [esp + 0xc]
            mov dword ptr [esi + ecx*8 + 4], edx
            mov edx, dword ptr [fw+0x464]
            add edx, 0x10
            test eax, eax
            mov dword ptr [fw+0x464], edx
            je L00528570
            mov dword ptr [eax], edi
    L00528570:
            xor eax, eax
            pop edi
            pop esi
            ret 0x10
    L00528577:
            mov ecx, dword ptr [esp + 0x18]
            shl eax, 3
            mov dword ptr [esi + eax], edi
            mov edx, dword ptr [fw+0x460]
            mov dword ptr [edx + eax + 4], ecx
            mov eax, dword ptr [esp + 0xc]
            test eax, eax
            je L00528570
            mov dword ptr [eax], edi
            pop edi
            pop esi
            xor eax, eax
            ret 0x10
    }
}
