/* Original assembly of PDS3UpdateChannelVolume. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569507
int C2_NAKED C2_HOOK_FASTCALL PDS3UpdateChannelVolume(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x18
            mov dword ptr [ebp - 0x18], ecx
            mov eax, dword ptr [ebp - 0x18]
            cmp dword ptr [eax + 0x20], 0
            jne L00569650
            mov ecx, dword ptr [ebp - 0x18]
            fild dword ptr [ecx + 0x24]
            fstp dword ptr [ebp - 0x10]
            mov edx, dword ptr [ebp - 0x18]
            mov eax, dword ptr [edx + 0x5c]
            fild dword ptr [eax + 8]
            fstp dword ptr [ebp - 0x14]
            mov ecx, dword ptr [ebp - 0x18]
            cmp dword ptr [ecx + 0x60], 0
            je L0056964e
            mov edx, dword ptr [ebp - 0x18]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [eax + 4]
            cmp edx, dword ptr [ecx + 0x20]
            jne L0056964e
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x48]
            mov dword ptr [ebp - 0xc], edx
            cmp dword ptr [ebp - 0xc], 0
            je L0056964e
            fld dword ptr [ebp - 0x10]
            fld dword ptr [ebp - 0x14]
            fdiv qword ptr [gMatchDouble_0058d528]
            fmulp st(1), st(0)
            fmul qword ptr [gMatchDouble_0058d530]
            call _ftol
            mov dword ptr [ebp - 8], eax
            mov eax, dword ptr [ebp - 8]
            sub eax, 0xbb8
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 8], 0xffffd8f1
            jge L005695a1
            mov dword ptr [ebp - 8], 0xffffd8f1
    L005695a1:
            cmp dword ptr [ebp - 8], 0
            jle L005695ae
            mov dword ptr [ebp - 8], 0
    L005695ae:
            mov ecx, dword ptr [ebp - 8]
            push ecx
            mov edx, dword ptr [ebp - 0xc]
            push edx
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x3c]
            test eax, eax
            jl L0056964e
            cmp dword ptr [gS3_callbacks+0x8], 0
            je L005695e2
            fld dword ptr [ebp - 0x10]
            call _ftol
            mov edx, eax
            mov ecx, dword ptr [ebp - 0x18]
            call dword ptr [gS3_callbacks+0x8]
    L005695e2:
            cmp dword ptr [ebp - 8], 0
            je L0056964e
            mov edx, dword ptr [ebp - 0x18]
            cmp dword ptr [edx + 0x14], 0
            je L0056964e
            mov eax, dword ptr [ebp - 0x18]
            fld dword ptr [eax + 0x28]
            _emit 0xdc
        _emit 0x0d
        _emit 0x38
        _emit 0xd5
        _emit 0x58
        _emit 0x00
            call _ftol
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0xffffd8f1
            jge L00569615
            mov dword ptr [ebp - 4], 0xffffd8f1
    L00569615:
            cmp dword ptr [ebp - 4], 0x270f
            jle L00569625
            mov dword ptr [ebp - 4], 0x270f
    L00569625:
            cmp dword ptr [gS3_callbacks+0xc], 0
            je L0056963e
            mov ecx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [ecx + 0x28]
            push edx
            mov ecx, dword ptr [ebp - 0x18]
            call dword ptr [gS3_callbacks+0xc]
    L0056963e:
            mov eax, dword ptr [ebp - 4]
            push eax
            mov ecx, dword ptr [ebp - 0xc]
            push ecx
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx]
            call dword ptr [eax + 0x40]
    L0056964e:
            jmp L00569675
    L00569650:
            mov ecx, dword ptr [ebp - 0x18]
            cmp dword ptr [ecx + 0x20], 1
            jne L0056965b
            jmp L00569675
    L0056965b:
            mov edx, dword ptr [ebp - 0x18]
            cmp dword ptr [edx + 0x20], 2
            jne L00569675
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 0x5c]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [ebp - 0x18]
            call PDS3UpdateCDAVolume
    L00569675:
            mov eax, 1
            mov esp, ebp
            pop ebp
            ret
    }
}
