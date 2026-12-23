/* Original assembly of LoadPowerups. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d96c0
void C2_NAKED C2_HOOK_FASTCALL LoadPowerups(void) {
    __asm {
            mov eax, dword ptr [gPowerup_txt_path]
            sub esp, 0x304
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L004d96dd
            mov dword ptr [gPowerup_txt_path], 0x65ec10
    L004d96dd:
            mov eax, dword ptr [gGraf_spec_index]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esp + 0x114]
            mov eax, dword ptr [edx*4 + gGraf_specs+0x1c]
            mov edx, offset gApplication_path
            push eax
            call PathCat
            lea edx, [esp + 0x114]
            lea ecx, [esp + 0x114]
            push offset gMatchString_0065ec04
            call PathCat
            lea ecx, [esp + 0x114]
            call OpenPackFileAndSetTiffLoading
            lea edx, [esp + 0x114]
            mov ecx, offset gMisc_storage_space
            mov esi, eax
            call LoadAllImagesInDirectory
            mov ecx, esi
            call ClosePackFileAndSetTiffLoading
            xor ebp, ebp
    L004d9741:
            mov ebx, dword ptr [ebp + gFizzle_names]
            push ebx
            call BrMapFind
            add esp, 4
            test eax, eax
            jne L004d9814
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x14]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x14]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x59b0b4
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
            lea eax, [esp + 0x14]
            and ecx, 3
            push eax
            rep movsb
            call BrMapFind
            add esp, 4
            test eax, eax
            jne L004d9814
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x14]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x14]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gMatchString_0065ebfc
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea eax, [esp + 0x14]
            and ecx, 3
            push eax
            rep movsb
            call BrMapFind
            add esp, 4
    L004d9814:
            mov dword ptr [ebp + gFizzle_in], eax
            add ebp, 4
            cmp ebp, 0xc
            jl L004d9741
            mov edx, dword ptr [gFizzle_in]
            mov eax, dword ptr [gPowerup_txt_path]
            xor ecx, ecx
            push eax
            mov cx, word ptr [edx + 0x36]
            mov edx, offset gApplication_path
            shr ecx, 2
            mov dword ptr [gFizzle_height], ecx
            lea ecx, [esp + 0x118]
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x114]
            call DRfopen
            mov ebx, eax
            test ebx, ebx
            jne L004d9873
            push 0x19
            call FatalError
            add esp, 4
    L004d9873:
            mov ecx, ebx
            call GetAnInt
            mov ecx, eax
            mov dword ptr [gNumber_of_powerups], eax
            shl ecx, 3
            sub ecx, eax
            push 0xc5
            lea ecx, [ecx + ecx*2]
            lea edx, [eax + ecx*2]
            shl edx, 2
            push edx
            call BrMemAllocate
            mov ecx, dword ptr [gNumber_of_powerups]
            add esp, 8
            test ecx, ecx
            mov dword ptr [gPowerup_array], eax
            mov dword ptr [esp + 0x10], 0
            jle L004d9bad
            lea ebp, [eax + 0x14]
    L004d98bb:
            lea edi, [ebp + 0x3c]
            mov ecx, ebx
            mov edx, edi
            call GetALineAndDontArgue
            mov esi, offset gMatchString_0065ebf4
            mov eax, edi
    L004d98ce:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004d98f2
            test cl, cl
            je L004d98ee
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004d98f2
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004d98ce
    L004d98ee:
            xor eax, eax
            jmp L004d98f7
    L004d98f2:
            sbb eax, eax
            sbb eax, -1
    L004d98f7:
            test eax, eax
            jne L004d9903
            mov dword ptr [ebp - 0x14], eax
            jmp L004d9b90
    L004d9903:
            mov esi, offset gMatchString_0065ebf0
            mov eax, edi
    L004d990a:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004d992e
            test cl, cl
            je L004d992a
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004d992e
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004d990a
    L004d992a:
            xor eax, eax
            jmp L004d9933
    L004d992e:
            sbb eax, eax
            sbb eax, -1
    L004d9933:
            test eax, eax
            jne L004d9939
            mov byte ptr [edi], al
    L004d9939:
            lea edx, [esp + 0x214]
            mov ecx, ebx
            call GetAString
            lea eax, [esp + 0x214]
            push eax
            call BrMapFind
            add esp, 4
            test eax, eax
            jne L004d9a25
            lea edi, [esp + 0x214]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x14]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x14]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x59b0b4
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
            lea eax, [esp + 0x14]
            and ecx, 3
            push eax
            rep movsb
            call BrMapFind
            add esp, 4
            test eax, eax
            jne L004d9a25
            lea edi, [esp + 0x214]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x14]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x14]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gMatchString_0065ebfc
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
            lea eax, [esp + 0x14]
            and ecx, 3
            push eax
            rep movsb
            call BrMapFind
            add esp, 4
    L004d9a25:
            xor esi, esi
            mov dword ptr [ebp], eax
            cmp eax, esi
            je L004d9a4a
            push eax
            call BrMapAdd
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            add esp, 4
            mov dl, byte ptr [ecx + 0x2c]
            mov ecx, dword ptr [ebp]
            call BRPM_convert
    L004d9a4a:
            mov eax, dword ptr [ebp]
            cmp eax, esi
            je L004d9a67
            mov ecx, eax
            call CreateBillBoard
            mov dword ptr [ebp + 0x7c], eax
            mov eax, dword ptr [eax + 0x1c]
            lea edx, [ebp + 0x80]
            mov dword ptr [eax + 0x58], edx
    L004d9a67:
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 4], eax
            call GetAnInt
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov dword ptr [ebp - 0xc], eax
            jns L004d9a92
            mov dword ptr [ebp - 0x14], 1
            jmp L004d9aa6
    L004d9a92:
            cmp eax, esi
            jne L004d9a9f
            mov dword ptr [ebp - 0x14], 3
            jmp L004d9aa6
    L004d9a9f:
            mov dword ptr [ebp - 0x14], 2
    L004d9aa6:
            mov ecx, ebx
            call GetAnInt
            cmp eax, esi
            mov dword ptr [ebp + 0x20], eax
            jle L004d9ac3
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov dword ptr [ebp + 0x20], ecx
    L004d9ac3:
            mov ecx, ebx
            call GetAnInt
            cmp eax, esi
            jge L004d9ad9
            mov dword ptr [ebp + 0x28], esi
            mov dword ptr [ebp + 0x2c], esi
            mov dword ptr [ebp + 0x30], esi
            jmp L004d9af7
    L004d9ad9:
            mov edx, dword ptr [eax*4 + gGot_procs]
            mov dword ptr [ebp + 0x28], edx
            mov ecx, dword ptr [eax*4 + gLose_procs]
            mov dword ptr [ebp + 0x2c], ecx
            mov edx, dword ptr [eax*4 + gPeriodic_procs]
            mov dword ptr [ebp + 0x30], edx
    L004d9af7:
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [ebp + 8], eax
            shl eax, 2
            push 0xc6
            push eax
            call BrMemAllocate
            mov dword ptr [ebp + 0x34], eax
            mov eax, dword ptr [ebp + 8]
            add esp, 8
            test eax, eax
            jle L004d9b30
    L004d9b1c:
            mov ecx, ebx
            call GetAScalar
            mov ecx, dword ptr [ebp + 0x34]
            inc esi
            fstp dword ptr [ecx + esi*4 - 4]
            cmp esi, dword ptr [ebp + 8]
            jl L004d9b1c
    L004d9b30:
            mov ecx, ebx
            call GetAnInt
            lea edx, [eax*4]
            mov dword ptr [ebp + 0xc], eax
            push 0xc6
            push edx
            call BrMemAllocate
            mov dword ptr [ebp + 0x10], eax
            mov eax, dword ptr [ebp + 0xc]
            add esp, 8
            xor esi, esi
            test eax, eax
            jle L004d9b71
    L004d9b5b:
            mov ecx, ebx
            call GetAnInt
            mov ecx, dword ptr [ebp + 0x10]
            inc esi
            mov dword ptr [ecx + esi*4 - 4], eax
            mov eax, dword ptr [ebp + 0xc]
            cmp esi, eax
            jl L004d9b5b
    L004d9b71:
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov word ptr [ebp - 4], ax
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x18], eax
            call GetAnInt
            mov byte ptr [ebp + 0x24], al
    L004d9b90:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_powerups]
            inc eax
            add ebp, 0xac
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004d98bb
    L004d9bad:
            mov ecx, ebx
            call GetAnInt
            lea edx, [eax*4]
            mov dword ptr [gNumber_of_powerup_respawn_specs], eax
            push 0xc5
            push edx
            call BrMemAllocate
            mov dword ptr [gPowerup_respawn_specs], eax
            mov eax, dword ptr [gNumber_of_powerup_respawn_specs]
            add esp, 8
            xor edi, edi
            test eax, eax
            jle L004d9c51
    L004d9bde:
            mov eax, dword ptr [gNumber_of_powerups]
            push 0xc5
            push eax
            call BrMemAllocate
            mov ecx, dword ptr [gPowerup_respawn_specs]
            add esp, 8
            mov dword ptr [ecx + edi*4], eax
            mov ecx, ebx
            call GetAnInt
            test eax, eax
            jle L004d9c47
            mov ebp, eax
    L004d9c07:
            mov ecx, ebx
            call GetAnInt
            mov esi, eax
            test esi, esi
            jge L004d9c38
            mov ecx, ebx
            call GetAnInt
            mov ecx, eax
            sub ecx, esi
            cmp eax, ecx
            jge L004d9c44
    L004d9c23:
            mov edx, dword ptr [gPowerup_respawn_specs]
            inc eax
            cmp eax, ecx
            mov edx, dword ptr [edx + edi*4]
            mov byte ptr [edx + eax - 1], 1
            jl L004d9c23
            jmp L004d9c44
    L004d9c38:
            mov eax, dword ptr [gPowerup_respawn_specs]
            mov ecx, dword ptr [eax + edi*4]
            mov byte ptr [ecx + esi], 1
    L004d9c44:
            dec ebp
            jne L004d9c07
    L004d9c47:
            mov eax, dword ptr [gNumber_of_powerup_respawn_specs]
            inc edi
            cmp edi, eax
            jl L004d9bde
    L004d9c51:
            mov edx, dword ptr [gPowerup_respawn_specs]
            push offset gNet_powerup_time_between_goodies_max
            mov ecx, ebx
            mov eax, dword ptr [edx]
            mov edx, offset gNet_powerup_time_between_goodies_min
            mov dword ptr [gRace_powerup_respawn_bools], eax
            call GetPairOfInts
            mov eax, dword ptr [gNet_powerup_time_between_goodies_min]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            mov eax, dword ptr [gNet_powerup_time_between_goodies_max]
            shl ecx, 3
            lea eax, [eax + eax*4]
            mov dword ptr [gNet_powerup_time_between_goodies_min], ecx
            mov ecx, ebx
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            shl edx, 3
            mov dword ptr [gNet_powerup_time_between_goodies_max], edx
            call GetAnInt
            mov dword ptr [gNet_count_powerup_goodies], eax
            shl eax, 2
            push 0xc5
            push eax
            call BrMemAllocate
            mov dword ptr [gNet_powerup_goodies], eax
            mov eax, dword ptr [gNet_count_powerup_goodies]
            add esp, 8
            xor esi, esi
            test eax, eax
            jle L004d9ce5
    L004d9cca:
            mov ecx, ebx
            call GetAnInt
            mov ecx, dword ptr [gNet_powerup_goodies]
            inc esi
            mov dword ptr [ecx + esi*4 - 4], eax
            mov eax, dword ptr [gNet_count_powerup_goodies]
            cmp esi, eax
            jl L004d9cca
    L004d9ce5:
            mov ecx, ebx
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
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
    }
}
