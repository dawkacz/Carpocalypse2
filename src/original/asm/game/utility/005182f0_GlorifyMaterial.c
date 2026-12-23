/* Original assembly of GlorifyMaterial. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005182f0
void C2_NAKED C2_HOOK_FASTCALL GlorifyMaterial(br_material** pMaterials, int pCount, tRendererShadingType pShading) {
    __asm {
            sub esp, 0xc
            push edi
            xor edi, edi
            cmp edx, edi
            jle L0051849d
            push esi
            push ebp
            push ebx
            mov esi, ecx
            mov dword ptr [esp + 0x14], edx
    L00518307:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x40]
            cmp ecx, edi
            je L005183f5
            mov eax, dword ptr [gMaterial_exceptions]
            mov ebx, dword ptr [ecx + 4]
            cmp eax, edi
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x18], ebx
            je L0051839a
            jmp L00518332
    L0051832a:
            mov ebx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x10]
    L00518332:
            movsx ecx, byte ptr [ebx]
            mov ebp, dword ptr [eax + 4]
            push ecx
            call tolower
            movsx edx, byte ptr [ebp]
            add esp, 4
            mov edi, eax
            push edx
            call tolower
            add esp, 4
            sub edi, eax
            jne L00518382
    L00518354:
            mov al, byte ptr [ebx]
            inc ebx
            test al, al
            je L00518382
            mov cl, byte ptr [ebp]
            inc ebp
            test cl, cl
            je L00518382
            movsx edx, byte ptr [ebx]
            push edx
            call tolower
            mov edi, eax
            add esp, 4
            movsx eax, byte ptr [ebp]
            push eax
            call tolower
            add esp, 4
            sub edi, eax
            je L00518354
    L00518382:
            test edi, edi
            je L00518394
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jne L0051832a
    L00518394:
            mov eax, dword ptr [esp + 0x10]
            xor edi, edi
    L0051839a:
            cmp dword ptr [gEnable_texture_interpolation], edi
            je L005183d6
            cmp eax, edi
            je L005183ac
            test byte ptr [eax + 8], 1
            jne L005183b5
    L005183ac:
            mov ecx, dword ptr [esi]
            or dword ptr [ecx + 0x20], 0x20000
    L005183b5:
            cmp dword ptr [gEnable_texture_interpolation], edi
            je L005183d6
            cmp eax, edi
            je L005183d6
            test byte ptr [eax + 8], 8
            je L005183d6
            mov edx, dword ptr [esi]
            mov eax, 0x3ca3d70a
            mov dword ptr [edx + 0x34], eax
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x38], eax
    L005183d6:
            cmp dword ptr [gEnable_texture_antialiasing], edi
            je L005183e7
            mov eax, dword ptr [esi]
            or dword ptr [eax + 0x20], 0x10000
    L005183e7:
            cmp dword ptr [gEnable_perspective_maps], edi
            je L005183f5
            mov eax, dword ptr [esi]
            or dword ptr [eax + 0x20], 0x20
    L005183f5:
            mov edx, dword ptr [esp + 0x20]
            lea eax, [edx - 1]
            cmp eax, 3
            ja L00518475
            jmp dword ptr [eax*4 + 0x5184a4]
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x10], 0x3f800000
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x14], edi
            jmp L00518452
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x10], 0x3ecccccd
            jmp L00518449
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x10], 0x3f19999a
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x14], 0x3e4ccccd
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x18], 0x3f4ccccd
            jmp L00518457
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x10], 0x3e4ccccd
    L00518449:
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x14], 0x3f4ccccd
    L00518452:
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x18], edi
    L00518457:
            mov eax, dword ptr [esi]
            mov ebx, dword ptr [eax + 0x20]
            and ebx, 0xfffffffd
            mov dword ptr [eax + 0x20], ebx
            mov eax, dword ptr [esi]
            mov edx, dword ptr [eax + 0x20]
            or edx, 1
            mov dword ptr [eax + 0x20], edx
            mov eax, dword ptr [esi]
            or dword ptr [eax + 0x20], 4
            jmp L00518488
    L00518475:
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x10], 0x3f800000
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + 0x14], edi
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x18], edi
    L00518488:
            mov eax, dword ptr [esp + 0x14]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L00518307
            pop ebx
            pop ebp
            pop esi
    L0051849d:
            pop edi
            add esp, 0xc
            ret 4
            _emit 0x40
            _emit 0x84
            _emit 0x51
            _emit 0x00
            _emit 0x23
            _emit 0x84
            _emit 0x51
            _emit 0x00
            _emit 0x18
            _emit 0x84
            _emit 0x51
            _emit 0x00
            _emit 0x08
            _emit 0x84
            _emit 0x51
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
