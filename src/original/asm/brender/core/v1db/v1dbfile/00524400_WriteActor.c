/* Original assembly of WriteActor. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00524400
int C2_NAKED C2_HOOK_STDCALL WriteActor(br_actor* a, br_datafile* df) {
    __asm {
    L00524400:
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            push esi
            mov esi, dword ptr [esp + 0x14]
            push edi
            push ebp
            push offset br_actor_F
            mov edi, dword ptr [esi + 4]
            push esi
            call dword ptr [edi + 0x24]
            push eax
            push 0x23
            push esi
            call dword ptr [edi + 8]
            mov eax, dword ptr [esi + 4]
            push ebp
            push offset br_actor_F
            push esi
            call dword ptr [eax + 0x1c]
            cmp word ptr [ebp + 0x28], 6
            lea edi, [ebp + 0x28]
            je L0052448c
            xor ecx, ecx
            mov cx, word ptr [edi]
            mov eax, dword ptr [ecx*8 + TransformTypes+0x4]
            lea ebx, [ecx*8 + TransformTypes]
            test eax, eax
            je L00524475
            mov ecx, dword ptr [esi + 4]
            push edi
            push eax
            push esi
            mov dword ptr [esp + 0x24], ecx
            call dword ptr [ecx + 0x24]
            mov edx, dword ptr [ebx]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push edx
            push esi
            call dword ptr [eax + 8]
            mov edx, dword ptr [ebx + 4]
            mov ecx, dword ptr [esi + 4]
            push edi
            push edx
            push esi
            call dword ptr [ecx + 0x1c]
            jmp L00524481
    L00524475:
            mov ecx, dword ptr [ebx]
            mov eax, dword ptr [esi + 4]
            push 0
            push ecx
            push esi
            call dword ptr [eax + 8]
    L00524481:
            mov edx, dword ptr [esi + 4]
            push 0
            push 0x25
            push esi
            call dword ptr [edx + 8]
    L0052448c:
            mov edi, dword ptr [ebp + 0x1c]
            test edi, edi
            je L005244b0
            mov eax, dword ptr [edi + 4]
            mov ebx, dword ptr [esi + 4]
            push eax
            push esi
            call dword ptr [ebx + 0x3c]
            push eax
            push 0x26
            push esi
            call dword ptr [ebx + 8]
            mov edx, dword ptr [edi + 4]
            mov ecx, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ecx + 0x34]
    L005244b0:
            mov edi, dword ptr [ebp + 0x18]
            test edi, edi
            je L005244d4
            mov eax, dword ptr [edi + 4]
            mov ebx, dword ptr [esi + 4]
            push eax
            push esi
            call dword ptr [ebx + 0x3c]
            push eax
            push 0x24
            push esi
            call dword ptr [ebx + 8]
            mov edx, dword ptr [edi + 4]
            mov ecx, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ecx + 0x34]
    L005244d4:
            mov edi, dword ptr [ebp + 0x5c]
            test edi, edi
            je L005245ac
            xor eax, eax
            mov al, byte ptr [ebp + 0x12]
            add eax, -2
            cmp eax, 5
            ja L005245ac
            jmp dword ptr [eax*4 + 0x5245e0]
            mov ebx, dword ptr [esi + 4]
            push edi
            push offset br_light_F
            push esi
            call dword ptr [ebx + 0x24]
            push eax
            push 0x33
            push esi
            call dword ptr [ebx + 8]
            mov eax, dword ptr [esi + 4]
            push edi
            push offset br_light_F
            push esi
            call dword ptr [eax + 0x1c]
            mov ecx, dword ptr [esi + 4]
            push 0
            push 0x27
            jmp L005245a8
            mov ebx, dword ptr [esi + 4]
            push edi
            push offset br_camera_F
            push esi
            call dword ptr [ebx + 0x24]
            push eax
            push 0x34
            push esi
            call dword ptr [ebx + 8]
            mov edx, dword ptr [esi + 4]
            push edi
            push offset br_camera_F
            push esi
            call dword ptr [edx + 0x1c]
            mov eax, dword ptr [esi + 4]
            push 0
            push 0x28
            push esi
            call dword ptr [eax + 8]
            jmp L005245ac
            mov ebx, dword ptr [esi + 4]
            push edi
            push offset br_bounds3_F
            push esi
            call dword ptr [ebx + 0x24]
            push eax
            push 0x32
            push esi
            call dword ptr [ebx + 8]
            mov ecx, dword ptr [esi + 4]
            push edi
            push offset br_bounds3_F
            push esi
            call dword ptr [ecx + 0x1c]
            mov edx, dword ptr [esi + 4]
            push 0
            push 0x29
            push esi
            call dword ptr [edx + 8]
            jmp L005245ac
            mov ebx, dword ptr [esi + 4]
            push edi
            push offset br_plane_F
            push esi
            call dword ptr [ebx + 0x24]
            push eax
            push 0x38
            push esi
            call dword ptr [ebx + 8]
            mov eax, dword ptr [esi + 4]
            push edi
            push offset br_plane_F
            push esi
            call dword ptr [eax + 0x1c]
            mov ecx, dword ptr [esi + 4]
            push 0
            push 0x37
    L005245a8:
            push esi
            call dword ptr [ecx + 8]
    L005245ac:
            mov eax, dword ptr [ebp + 8]
            test eax, eax
            je L005245d7
    L005245b3:
            mov edi, eax
            mov eax, dword ptr [eax]
            test eax, eax
            jne L005245b3
    L005245bb:
            push esi
            push edi
            call L00524400
            mov edx, dword ptr [esi + 4]
            push 0
            push 0x2a
            push esi
            call dword ptr [edx + 8]
            cmp edi, dword ptr [ebp + 8]
            je L005245d7
            mov edi, dword ptr [edi + 4]
            jmp L005245bb
    L005245d7:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 8
            _emit 0xf7
            _emit 0x44
            _emit 0x52
            _emit 0x00
            _emit 0x24
            _emit 0x45
            _emit 0x52
            _emit 0x00
            _emit 0xac
            _emit 0x45
            _emit 0x52
            _emit 0x00
            _emit 0x52
            _emit 0x45
            _emit 0x52
            _emit 0x00
            _emit 0xac
            _emit 0x45
            _emit 0x52
            _emit 0x00
            _emit 0x80
            _emit 0x45
            _emit 0x52
            _emit 0x00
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
