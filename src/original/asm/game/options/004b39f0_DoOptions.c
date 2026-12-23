/* Original assembly of DoOptions. options.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b39f0
void C2_NAKED C2_HOOK_FASTCALL DoOptions(void) {
    __asm {
            sub esp, 0x208
            mov edx, offset gMatchFloat_0065cf04
            xor ecx, ecx
            push ebx
            push ebp
            push esi
            push edi
            call PrintMemoryDump
            mov ebp, 1
            mov ecx, ebp
            call PreloadBunchOfFlics
            mov edi, dword ptr [gProgram_state+0x1bb4]
            xor ebx, ebx
            xor eax, eax
            cmp edi, ebx
            setne al
            inc eax
            xor edx, edx
            push eax
            mov ecx, offset gInterface_0065cd70
            call DoInterfaceScreen
            mov edi, 3
            cmp eax, edi
            jge L004b3ea1
            sub eax, ebx
            je L004b3e7b
            dec eax
            je L004b3cba
            dec eax
            jne L004b3ea1
            mov ecx, dword ptr [gKey_map_index]
            mov esi, offset gKey_mapping
            mov dword ptr [esp + 0x10], ecx
            mov ecx, 0x4d
            mov edi, offset gINT_00691798
            push 0x655ac8
            rep movsd
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x11c]
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [gUNK_006918cc], 0x65ca90
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x118]
            call DRfopen
            mov ebp, eax
            cmp ebp, ebx
            jne L004b3ab2
            push 0x6a
            call FatalError
            add esp, 4
    L004b3ab2:
            mov ebx, offset gOptions_key_names
    L004b3ab7:
            push ebp
            mov edx, 0x100
            lea ecx, [esp + 0x1c]
            call PFfgets
            lea ecx, [esp + 0x18]
            call StripControls
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            push 0xfd
            repne scasb
            not ecx
            push ecx
            call BrMemAllocate
            mov edx, eax
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            mov dword ptr [ebx], edx
            repne scasb
            not ecx
            sub edi, ecx
            add ebx, 4
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            cmp ebx, offset gINT_00691b34
            rep movsb
            jl L004b3ab7
            mov ecx, ebp
            call PFfclose
            mov ecx, 9
            call LoadFont
            mov ecx, 0xb
            call LoadFont
            mov ecx, 0xa
            call LoadFont
            mov ecx, 0xc
            call LoadFont
            mov dword ptr [gINT_00691b34], 0xffffffff
            mov dword ptr [gINT_0069178c], 0x12
            mov dword ptr [gINT_00691b38], 8
    L004b3b67:
            mov ecx, dword ptr [esp + 0x14]
            xor edx, edx
            test ecx, ecx
            push 0
            mov ecx, offset gInterface_0065ca90
            setne dl
            call DoInterfaceScreen
            mov esi, eax
            test esi, esi
            jge L004b3ba6
            call FadePaletteDown
            xor edx, edx
            mov ecx, 0xe5
            call NetFullScreenMessage
            call FadePaletteDown
            test esi, esi
            mov dword ptr [esp + 0x14], 1
            jl L004b3b67
    L004b3ba6:
            je L004b3bc8
            mov ecx, 0x4d
            mov esi, offset gINT_00691798
            mov edi, offset gKey_mapping
            rep movsd
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [gKey_map_index], ecx
            jmp L004b3c61
    L004b3bc8:
            push 0x655ab8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x1c]
            call PathCat
            mov dl, byte ptr [gKey_map_index]
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            add dl, 0x30
            repne scasb
            not ecx
            lea eax, [esp + 0x18]
            dec ecx
            sub eax, 5
            mov byte ptr [ecx + eax], dl
            lea ecx, [esp + 0x18]
            call PDFileUnlock
            mov edx, 0x655ab4
            lea ecx, [esp + 0x18]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L004b3c23
            push 9
            call FatalError
            add esp, 4
    L004b3c23:
            mov edi, offset gKey_mapping
    L004b3c28:
            mov ecx, dword ptr [edi]
            push ecx
            push 0x58f418
            push esi
            call fprintf
            add esp, 0xc
            push esi
            push 0xd
            call fputc
            add esp, 8
            push esi
            push 0xa
            call fputc
            add edi, 4
            add esp, 8
            cmp edi, 0x74b714
            jl L004b3c28
            mov ecx, esi
            call PFfclose
    L004b3c61:
            mov ecx, 9
            call DisposeFont
            mov ecx, 0xb
            call DisposeFont
            mov ecx, 0xa
            call DisposeFont
            mov ecx, 0xc
            call DisposeFont
            call FUN_004b4070
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004b3ca6
            call FadePaletteDown
            mov ebp, 1
            jmp L004b3ea1
    L004b3ca6:
            mov ecx, 0xab
            call RunFlic
            mov ebp, 1
            jmp L004b3ea1
    L004b3cba:
            mov ecx, 0xc
            mov dword ptr [gUNK_006918cc], 0x65c780
            mov dword ptr [gUNK_00691788], 0xffffffff
            call LoadFont
            call GetCarSimplificationLevel
            mov esi, 2
            cmp eax, esi
            jl L004b3ce7
            dec eax
    L004b3ce7:
            mov dword ptr [gUNK_0065bd80], eax
            call GetCarTexturingLevel
            sub eax, ebx
            je L004b3d0b
            dec eax
            je L004b3d03
            dec eax
            jne L004b3d11
            mov dword ptr [gUNK_0065bda0], ebx
            jmp L004b3d11
    L004b3d03:
            mov dword ptr [gUNK_0065bda0], ebp
            jmp L004b3d11
    L004b3d0b:
            mov dword ptr [gUNK_0065bda0], esi
    L004b3d11:
            call GetShadowLevel
            sub eax, ebx
            je L004b3d2d
            dec eax
            je L004b3d25
            mov dword ptr [gUNK_0065bdc0], ebx
            jmp L004b3d33
    L004b3d25:
            mov dword ptr [gUNK_0065bdc0], ebp
            jmp L004b3d33
    L004b3d2d:
            mov dword ptr [gUNK_0065bdc0], esi
    L004b3d33:
            call GetWallTexturingLevel
            sub eax, ebx
            je L004b3d52
            dec eax
            je L004b3d4a
            dec eax
            jne L004b3d58
            mov dword ptr [gUNK_0065bde0], ebx
            jmp L004b3d58
    L004b3d4a:
            mov dword ptr [gUNK_0065bde0], ebp
            jmp L004b3d58
    L004b3d52:
            mov dword ptr [gUNK_0065bde0], esi
    L004b3d58:
            call GetRoadTexturingLevel
            sub eax, ebx
            je L004b3d6c
            dec eax
            jne L004b3d72
            mov dword ptr [gUNK_0065be00], ebx
            jmp L004b3d72
    L004b3d6c:
            mov dword ptr [gUNK_0065be00], esi
    L004b3d72:
            call GetYon
            fld dword ptr [gUNK_0058a6e0]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x10]
            fmul dword ptr [gFloat_0058a6e4]
            call _ftol
            cmp eax, edi
            mov dword ptr [gUNK_0065be20], eax
            jle L004b3da1
            mov dword ptr [gUNK_0065be20], edi
    L004b3da1:
            call GetYonFactor
            fcom dword ptr [gFloat_0058a6e8]
            fnstsw ax
            test ah, 1
            jne L004b3dbd
            fstp st(0)
            mov dword ptr [gUNK_0065be40], ebx
            jmp L004b3ded
    L004b3dbd:
            fcom dword ptr [gFloat_0058a6ec]
            fnstsw ax
            test ah, 1
            jne L004b3dd4
            fstp st(0)
            mov dword ptr [gUNK_0065be40], ebp
            jmp L004b3ded
    L004b3dd4:
            fcomp dword ptr [gFloat_0058a6f0]
            mov dword ptr [gUNK_0065be40], esi
            fnstsw ax
            test ah, 1
            je L004b3ded
            mov dword ptr [gUNK_0065be40], edi
    L004b3ded:
            call GetSkyTextureOn
            neg eax
            sbb eax, eax
            inc eax
            mov dword ptr [gUNK_0065be60], eax
            call GetDepthCueingOn
            neg eax
            sbb eax, eax
            inc eax
            mov dword ptr [gUNK_0065be80], eax
            call GetAccessoryRendering
            neg eax
            sbb eax, eax
            inc eax
            mov dword ptr [gUNK_0065bea0], eax
            call GetSmokeOn
            neg eax
            sbb eax, eax
            inc eax
            mov dword ptr [gUNK_0065bec0], eax
            call GetSoundDetailLevel
            sub esi, eax
            xor edx, edx
            push ebx
            mov ecx, offset gInterface_0065c780
            mov dword ptr [gUNK_0065bee0], esi
            call DoInterfaceScreen
            test eax, eax
            jne L004b3e4c
            call FUN_004b3ec0
    L004b3e4c:
            cmp dword ptr [gProgram_state+0x28], ebx
            je L004b3e65
            call FadePaletteDown
            mov ecx, 0xc
            call DisposeFont
            jmp L004b3ea1
    L004b3e65:
            mov ecx, 0xa1
            call RunFlic
            mov ecx, 0xc
            call DisposeFont
            jmp L004b3ea1
    L004b3e7b:
            push ebx
            xor edx, edx
            mov ecx, offset gInterface_0065c068
            call DoInterfaceScreen
            cmp dword ptr [gProgram_state+0x28], ebx
            je L004b3e97
            call FadePaletteDown
            jmp L004b3ea1
    L004b3e97:
            mov ecx, 0x97
            call RunFlic
    L004b3ea1:
            mov ecx, ebp
            call UnlockBunchOfFlics
            mov edx, offset gMatchFloat_0065ceec
            xor ecx, ecx
            call PrintMemoryDump
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x208
            ret
            nop
    }
}
