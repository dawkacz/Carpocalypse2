/* Original assembly of FRONTEND_Setup. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046d1c0
void C2_NAKED C2_HOOK_FASTCALL FRONTEND_Setup(tFrontendMenuType pType) {
    __asm {
            sub esp, 0x30c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edx, offset gMatchFloat_006559b4
            xor ecx, ecx
            mov dword ptr [esp + 0x18], esi
            call PrintMemoryDump
            mov ecx, dword ptr [gProgram_state+0x28]
            call LoadInterfaceStuff
            mov eax, dword ptr [gFrontend_stuff_not_loaded]
            test eax, eax
            je L0046d6ff
            call IString_Load
            call InitPolyFonts
            mov esi, offset gFrontend_images+0x4
    L0046d203:
            mov ecx, 0x655754
            call LoadPixelmap
            mov dword ptr [esi], eax
            add esi, 4
            cmp esi, offset gFrontend_images+0x20
            jl L0046d203
            push 0x6556f0
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x20]
            call PathCat
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x1c]
            push offset gMatchString_006559a4
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x1c]
            call DRfopen
            mov ebp, eax
            test ebp, ebp
            jne L0046d260
            push 0xb2
            call FatalError
            add esp, 4
    L0046d260:
            mov ecx, ebp
            call GetAnInt
            test eax, eax
            jle L0046d2f5
            mov ebx, offset gFrontend_images+0x20
            mov dword ptr [esp + 0x10], eax
    L0046d278:
            lea edx, [esp + 0x11c]
            mov ecx, ebp
            call GetAString
            lea edi, [esp + 0x11c]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x1c]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x65599c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x1c]
            call LoadPixelmap
            mov dword ptr [ebx], eax
            mov eax, dword ptr [esp + 0x10]
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L0046d278
    L0046d2f5:
            mov edx, offset gMatchFloat_00655984
            xor ecx, ecx
            call PrintMemoryDump
            call FRONTEND_Setup2D
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x11c]
            push 0x6556f0
            call PathCat
            lea edx, [esp + 0x11c]
            lea ecx, [esp + 0x1c]
            push offset gMatchString_00655974
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x1c]
            call DRfopen
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x14], esi
            jne L0046d356
            push 0xb2
            call FatalError
            add esp, 4
    L0046d356:
            push 0x6556f0
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x120]
            call PathCat
            mov ecx, esi
            call GetAnInt
            xor ebx, ebx
            mov dword ptr [esp + 0x10], eax
            test eax, eax
            mov ebp, 2
            jle L0046d497
    L0046d386:
            lea edx, [esp + 0x21c]
            mov ecx, esi
            call GetAString
            lea eax, [esp + 0x21c]
            lea edx, [esp + 0x11c]
            push eax
            lea ecx, [esp + 0x20]
            call PathCat
            mov edi, 0x65596c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea eax, [esp + 0x1c]
            and ecx, 3
            push eax
            rep movsb
            call BrModelLoad
            mov ecx, ebx
            add esp, 4
            shl ecx, 4
            lea ecx, [ecx + gFrontend_A_models]
            mov dword ptr [ecx], eax
            or word ptr [eax + 0x20], bp
            mov edx, dword ptr [ecx]
            push edx
            call BrModelAdd
            add esp, 4
            test ebx, ebx
            jne L0046d486
            lea eax, [esp + 0x1c]
            push eax
            call BrModelLoad
            mov ecx, dword ptr [gFrontend_backdrop_actors]
            add esp, 4
            mov dword ptr [ecx + 0x18], eax
            mov edx, dword ptr [gFrontend_backdrop_actors]
            mov eax, dword ptr [edx + 0x18]
            or word ptr [eax + 0x20], bp
            mov eax, dword ptr [gFrontend_backdrop_actors]
            mov ecx, dword ptr [eax + 0x18]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gFrontend_backdrop_actors]
            add esp, 4
            add edx, 0x2c
            push 0xc0200000
            push 0xc37a0000
            push 0x43960000
            push edx
            call BrMatrix34Translate
            mov eax, dword ptr [gFrontend_backdrop_actors]
            add esp, 0x10
            add eax, 0x2c
            push 0x3f800000
            push 0x3fa00000
            push 0x3fa00000
            push eax
            call BrMatrix34PreScale
            mov ecx, dword ptr [gFrontend_backdrop_actors]
            add esp, 0x10
            mov byte ptr [ecx + 0x20], 4
    L0046d486:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x14]
            inc ebx
            cmp ebx, eax
            jl L0046d386
    L0046d497:
            mov ecx, esi
            call GetAnInt
            xor ebx, ebx
            mov dword ptr [esp + 0x10], eax
            test eax, eax
            jle L0046d5bd
    L0046d4ac:
            lea edx, [esp + 0x21c]
            mov ecx, esi
            call GetAString
            lea edx, [esp + 0x21c]
            lea ecx, [esp + 0x1c]
            push edx
            lea edx, [esp + 0x120]
            call PathCat
            mov edi, 0x65596c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea eax, [esp + 0x1c]
            and ecx, 3
            push eax
            rep movsb
            call BrModelLoad
            mov ecx, ebx
            add esp, 4
            shl ecx, 4
            lea ecx, [ecx + gFrontend_B_models]
            mov dword ptr [ecx], eax
            or word ptr [eax + 0x20], bp
            mov edx, dword ptr [ecx]
            push edx
            call BrModelAdd
            add esp, 4
            test ebx, ebx
            jne L0046d5ac
            lea eax, [esp + 0x1c]
            push eax
            call BrModelLoad
            mov ecx, dword ptr [gFrontend_backdrop_actors+0x4]
            add esp, 4
            mov dword ptr [ecx + 0x18], eax
            mov edx, dword ptr [gFrontend_backdrop_actors+0x4]
            mov eax, dword ptr [edx + 0x18]
            or word ptr [eax + 0x20], bp
            mov eax, dword ptr [gFrontend_backdrop_actors+0x4]
            mov ecx, dword ptr [eax + 0x18]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gFrontend_backdrop_actors+0x4]
            add esp, 4
            add edx, 0x2c
            push 0xc0200000
            push 0xc37a0000
            push 0x43960000
            push edx
            call BrMatrix34Translate
            mov eax, dword ptr [gFrontend_backdrop_actors+0x4]
            add esp, 0x10
            add eax, 0x2c
            push 0x3f800000
            push 0x3fa00000
            push 0x3fa00000
            push eax
            call BrMatrix34PreScale
            mov ecx, dword ptr [gFrontend_backdrop_actors+0x4]
            add esp, 0x10
            mov byte ptr [ecx + 0x20], 4
    L0046d5ac:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x14]
            inc ebx
            cmp ebx, eax
            jl L0046d4ac
    L0046d5bd:
            mov ecx, esi
            call GetAnInt
            xor ebx, ebx
            mov dword ptr [esp + 0x10], eax
            test eax, eax
            jle L0046d6e5
            jmp L0046d5d8
    L0046d5d4:
            mov esi, dword ptr [esp + 0x14]
    L0046d5d8:
            lea edx, [esp + 0x21c]
            mov ecx, esi
            call GetAString
            lea edx, [esp + 0x21c]
            lea ecx, [esp + 0x1c]
            push edx
            lea edx, [esp + 0x120]
            call PathCat
            mov edi, 0x65596c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea eax, [esp + 0x1c]
            and ecx, 3
            push eax
            rep movsb
            call BrModelLoad
            mov ecx, ebx
            add esp, 4
            shl ecx, 4
            lea ecx, [ecx + gFrontend_C_models]
            mov dword ptr [ecx], eax
            or word ptr [eax + 0x20], bp
            mov edx, dword ptr [ecx]
            push edx
            call BrModelAdd
            add esp, 4
            test ebx, ebx
            jne L0046d6d8
            lea eax, [esp + 0x1c]
            push eax
            call BrModelLoad
            mov ecx, dword ptr [gFrontend_backdrop_actors+0x8]
            add esp, 4
            mov dword ptr [ecx + 0x18], eax
            mov edx, dword ptr [gFrontend_backdrop_actors+0x8]
            mov eax, dword ptr [edx + 0x18]
            or word ptr [eax + 0x20], bp
            mov eax, dword ptr [gFrontend_backdrop_actors+0x8]
            mov ecx, dword ptr [eax + 0x18]
            push ecx
            call BrModelAdd
            mov edx, dword ptr [gFrontend_backdrop_actors+0x8]
            add esp, 4
            add edx, 0x2c
            push 0xc0200000
            push 0xc37a0000
            push 0x43960000
            push edx
            call BrMatrix34Translate
            mov eax, dword ptr [gFrontend_backdrop_actors+0x8]
            add esp, 0x10
            add eax, 0x2c
            push 0x3f800000
            push 0x3fa00000
            push 0x3fa00000
            push eax
            call BrMatrix34PreScale
            mov ecx, dword ptr [gFrontend_backdrop_actors+0x8]
            add esp, 0x10
            mov byte ptr [ecx + 0x20], 4
    L0046d6d8:
            mov eax, dword ptr [esp + 0x10]
            inc ebx
            cmp ebx, eax
            jl L0046d5d4
    L0046d6e5:
            mov edx, offset gMatchFloat_00655954
            xor ecx, ecx
            call PrintMemoryDump
            mov esi, dword ptr [esp + 0x18]
            mov dword ptr [gFrontend_stuff_not_loaded], 0
    L0046d6ff:
            cmp esi, 6
            ja L0046d7aa
            jmp dword ptr [esi*4 + 0x46d890]
            mov ecx, offset gFrontend_MAIN
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x5a80f0
            jmp L0046d7aa
            mov ecx, offset gFrontend_OPTIONS
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x632c60
            jmp L0046d7aa
            mov ecx, offset gFrontend_WRECKS
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x5f8e68
            jmp L0046d7aa
            mov ecx, offset gFrontend_NETSYNC
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x61bad0
            jmp L0046d7aa
            mov ecx, offset gFrontend_NETWORK_SUMMARY
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x627398
            jmp L0046d7aa
            mov ecx, offset gFrontend_CREDITS
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x5cab48
            jmp L0046d7aa
            mov ecx, offset gFrontend_NEWGAME
            call FRONTEND_CreateMenu
            mov dword ptr [gCurrent_frontend_spec], 0x5bf280
    L0046d7aa:
            mov edx, offset gMatchFloat_00655938
            xor ecx, ecx
            call PrintMemoryDump
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [edx + 0x114], 0
            mov eax, dword ptr [gFrontend_A_models]
            mov dword ptr [gFrontend_A_model_from], eax
            mov eax, dword ptr [gCurrent_frontend_spec]
            mov ecx, dword ptr [eax + 0x124]
            shl ecx, 4
            mov edx, dword ptr [ecx + gFrontend_A_models]
            mov dword ptr [gFrontend_A_model_to], edx
            mov ecx, dword ptr [eax + 0x124]
            mov edx, dword ptr [gFrontend_B_models]
            neg ecx
            sbb ecx, ecx
            mov dword ptr [gFrontend_B_model_from], edx
            and ecx, 3
            add ecx, -2
            mov dword ptr [gFrontend_backdrop0_opacity_mode], ecx
            mov ecx, dword ptr [eax + 0x128]
            shl ecx, 4
            mov edx, dword ptr [ecx + gFrontend_B_models]
            mov dword ptr [gFrontend_B_model_to], edx
            mov ecx, dword ptr [eax + 0x128]
            mov edx, dword ptr [gFrontend_C_models]
            neg ecx
            sbb ecx, ecx
            mov dword ptr [gFrontend_C_model_from], edx
            and ecx, 3
            add ecx, -2
            mov dword ptr [gFrontend_backdrop1_opacity_mode], ecx
            mov ecx, dword ptr [eax + 0x12c]
            shl ecx, 4
            mov edx, dword ptr [ecx + gFrontend_C_models]
            mov dword ptr [gFrontend_C_model_to], edx
            mov eax, dword ptr [eax + 0x12c]
            neg eax
            sbb eax, eax
            mov edx, offset gMatchFloat_00655920
            and eax, 3
            xor ecx, ecx
            add eax, -2
            mov dword ptr [gFrontend_interpolate_steps_left], 0x10
            mov dword ptr [gFrontend_backdrop2_opacity_mode], eax
            call PrintMemoryDump
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30c
            ret
            mov edi, edi
            _emit 0x0f
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x28
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x3e
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x54
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x6a
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x80
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x96
            _emit 0xd7
            _emit 0x46
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
