/* Original assembly of LoadRaces. loading2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0048c1c0
void C2_NAKED C2_HOOK_FASTCALL LoadRaces(tRace_list_spec* pRace_list, int* pCount, int pRace_type_index) {
    __asm {
            sub esp, 0x304
            mov eax, dword ptr [gApplicationDataTwtMounted]
            push ebx
            push ebp
            push esi
            xor esi, esi
            mov ebp, ecx
            cmp eax, esi
            push edi
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x20], ebp
            jne L0048c1ed
            mov ecx, offset gApplication_path
            call OpenPackFileAndSetTiffLoading
            mov dword ptr [esp + 0x3c], eax
    L0048c1ed:
            mov eax, dword ptr [esp + 0x318]
            mov edx, offset gApplication_path
            inc eax
            mov dword ptr [gCurrent_race_file_index], eax
            mov ecx, dword ptr [eax*4 + gRaces_file_names]
            push ecx
            lea ecx, [esp + 0x118]
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x114]
            call DRfopen
            mov ebx, eax
            cmp ebx, esi
            jne L0048c234
            push 0x32
            call FatalError
            add esp, 4
    L0048c234:
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [gDev_initial_race], esi
            call GetAScalar
            fstp dword ptr [esp + 0x28]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x44]
            lea edx, [esp + 0x30]
            mov ecx, ebx
            push edx
            lea edx, [esp + 0x38]
            call GetPairOfFloats
            lea eax, [esp + 0x48]
            lea edx, [esp + 0x40]
            push eax
            mov ecx, ebx
            call GetPairOfFloats
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x2c]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x38]
            mov dword ptr [gCountRaceGroups], esi
            mov dword ptr [esp + 0x10], esi
            add ebp, 0x40
    L0048c29a:
            lea esi, [ebp - 0x40]
            mov ecx, ebx
            mov edx, esi
            call GetALineAndDontArgue
            mov edi, 0x657b40
    L0048c2ab:
            mov cl, byte ptr [esi]
            mov dl, byte ptr [edi]
            mov al, cl
            cmp cl, dl
            jne L0048c2d3
            test al, al
            je L0048c2cf
            mov dl, byte ptr [esi + 1]
            mov cl, byte ptr [edi + 1]
            mov al, dl
            cmp dl, cl
            jne L0048c2d3
            add esi, 2
            add edi, 2
            test al, al
            jne L0048c2ab
    L0048c2cf:
            xor eax, eax
            jmp L0048c2d8
    L0048c2d3:
            sbb eax, eax
            sbb eax, -1
    L0048c2d8:
            test eax, eax
            jne L0048c2e6
            mov eax, 1
            jmp L0048c5a1
    L0048c2e6:
            lea edx, [ebp + 0x20]
            mov ecx, ebx
            call GetAString
            mov edx, ebp
            mov ecx, ebx
            call GetAString
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x144], eax
            call GetAnInt
            xor esi, esi
            mov dword ptr [ebp + 0x154], eax
            test eax, eax
            jle L0048c336
            lea edi, [ebp + 0x158]
    L0048c31f:
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [edi], eax
            mov eax, dword ptr [ebp + 0x154]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L0048c31f
    L0048c336:
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp + 0x140]
            lea edx, [esp + 0x214]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x214]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            xor edi, edi
            test eax, eax
            je L0048c39c
            lea esi, [esp + 0x4c]
    L0048c370:
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            test eax, eax
            jl L0048c39c
            push 0x58f41c
            push 0
            inc edi
            add esi, 4
            call strtok
            add esp, 8
            test eax, eax
            jne L0048c370
    L0048c39c:
            test edi, edi
            mov dword ptr [ebp + 0x194], edi
            je L0048c3d3
            shl edi, 2
            push 0xfd
            push edi
            call BrMemAllocate
            mov ecx, edi
            lea esi, [esp + 0x54]
            mov edx, ecx
            mov edi, eax
            shr ecx, 2
            mov dword ptr [ebp + 0x198], eax
            add esp, 8
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L0048c3d3:
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x14c], eax
            call GetAnInt
            test eax, eax
            mov dword ptr [ebp + 0x150], eax
            je L0048c3f7
            inc dword ptr [gCountRaceGroups]
    L0048c3f7:
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [ebp + 0x1d0], eax
            lea eax, [ebp + 0x1cc]
            lea ecx, [ebp + 0x1c8]
            push eax
            push ecx
            lea edx, [ebp + 0x1c4]
            mov ecx, ebx
            call GetThreeInts
            mov eax, dword ptr [ebp + 0x1d0]
            cmp eax, 5
            ja L0048c4f2
            jmp dword ptr [eax*4 + 0x48c824]
            mov ecx, ebx
            call GetAnInt
            xor esi, esi
            mov dword ptr [ebp + 0x1d4], eax
            test eax, eax
            jle L0048c4f2
            lea edi, [ebp + 0x1d8]
    L0048c452:
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [edi], eax
            mov eax, dword ptr [ebp + 0x1d4]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L0048c452
            jmp L0048c4f2
            mov ecx, ebx
            call GetAnInt
            xor esi, esi
            mov dword ptr [ebp + 0x1d4], eax
            test eax, eax
            jle L0048c4f2
            lea edi, [ebp + 0x1d8]
    L0048c487:
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [edi], eax
            mov eax, dword ptr [ebp + 0x1d4]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L0048c487
            jmp L0048c4f2
            mov ecx, ebx
            call GetAnInt
            mov dword ptr [ebp + 0x19c], eax
            jmp L0048c4f2
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x1d4], eax
            call GetAnInt
            mov dword ptr [ebp + 0x1d8], eax
            jmp L0048c4f2
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x1d4], eax
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x1d8], eax
            call GetAnInt
            mov dword ptr [ebp + 0x1dc], eax
    L0048c4f2:
            lea edx, [ebp + 0x1a8]
            lea eax, [ebp + 0x1a4]
            push edx
            push eax
            lea edx, [ebp + 0x1a0]
            mov ecx, ebx
            call GetThreeInts
            mov eax, dword ptr [ebp + 0x1d0]
            test eax, eax
            jne L0048c54d
            lea ecx, [ebp + 0x1b4]
            lea edx, [ebp + 0x1b0]
            push ecx
            push edx
            lea edx, [ebp + 0x1ac]
            mov ecx, ebx
            call GetThreeInts
            lea eax, [ebp + 0x1c0]
            lea ecx, [ebp + 0x1bc]
            push eax
            push ecx
            lea edx, [ebp + 0x1b8]
            mov ecx, ebx
            call GetThreeInts
    L0048c54d:
            lea esi, [ebp + 0x40]
            mov ecx, ebx
            mov edx, esi
            call GetALineAndDontArgue
            mov edx, offset gMatchString_00657d10
            mov ecx, esi
            call DRStricmp
            test eax, eax
            jne L0048c56b
            mov byte ptr [esi], al
    L0048c56b:
            mov ecx, ebx
            call GetAnInt
            and eax, 1
            mov dword ptr [ebp + 0x148], eax
            mov eax, dword ptr [esp + 0x318]
            test eax, eax
            jl L0048c590
            mov eax, dword ptr [ebp + 0x1d0]
            test eax, eax
            jne L0048c59f
    L0048c590:
            mov ecx, dword ptr [esp + 0x10]
            inc ecx
            add ebp, 0x244
            mov dword ptr [esp + 0x10], ecx
    L0048c59f:
            xor eax, eax
    L0048c5a1:
            test eax, eax
            je L0048c29a
            mov esi, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, ebx
            mov dword ptr [esi], edx
            call PFfclose
            mov eax, dword ptr [gRace_groups]
            test eax, eax
            je L0048c5cc
            push eax
            call BrMemFree
            add esp, 4
    L0048c5cc:
            mov eax, dword ptr [gCountRaceGroups]
            test eax, eax
            jne L0048c5da
            mov eax, 1
    L0048c5da:
            lea eax, [eax + eax*2]
            push 0xfd
            shl eax, 2
            push eax
            call BrMemAllocate
            mov ebx, dword ptr [esp + 0x28]
            mov edi, eax
            mov dword ptr [gRace_groups], eax
            add esp, 8
            mov dword ptr [edi], 0
            mov dword ptr [edi + 4], ebx
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            jle L0048c7f6
            mov ebp, 0x66
            add ebx, 0x194
            jmp L0048c629
    L0048c625:
            mov esi, dword ptr [esp + 0x1c]
    L0048c629:
            fld dword ptr [ebx - 0x14]
            fcomp dword ptr [gMatchData_0058a250]
            fnstsw ax
            test ah, 0x41
            je L0048c662
            fild dword ptr [esp + 0x14]
            fild dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fsub qword ptr [gMatchDouble_0058a258]
            fxch st(2)
            fsub dword ptr [esp + 0x2c]
            fxch st(2)
            fdivp st(1), st(0)
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esp + 0x2c]
            fstp dword ptr [ebx - 0x14]
    L0048c662:
            mov eax, dword ptr [ebx - 0x10]
            test eax, eax
            jge L0048c698
            _emit 0xdb
        _emit 0x06
            fild dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fsub qword ptr [gMatchDouble_0058a258]
            fxch st(2)
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fdivp st(1), st(0)
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esp + 0x28]
            call _ftol
            mov dword ptr [esp + 0x18], eax
            jmp L0048c69c
    L0048c698:
            mov dword ptr [esp + 0x18], eax
    L0048c69c:
            mov dword ptr [ebx - 0x10], 0
            mov esi, dword ptr [ebx]
            cmp eax, esi
            jg L0048c6b0
            mov dword ptr [ebx], eax
            jmp L0048c77e
    L0048c6b0:
            mov ecx, dword ptr [esp + 0x1c]
            cmp esi, eax
            _emit 0xdb
        _emit 0x01
            fild dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fsub qword ptr [gMatchDouble_0058a258]
            fld dword ptr [esp + 0x48]
            fxch st(3)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fdivp st(2), st(0)
            fxch st(2)
            fsub dword ptr [esp + 0x30]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x34]
            fxch st(1)
            fadd dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            jge L0048c77c
            fsub dword ptr [esp + 0x14]
            fild dword ptr [esp + 0x18]
            fxch st(1)
    L0048c706:
            mov eax, dword ptr [ebx]
            mov edx, esi
            mov dword ptr [esp + 0x24], eax
            sub edx, eax
            fild dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x24], edx
            fsubr st(0), st(2)
            fild dword ptr [esp + 0x24]
            fld st(2)
            fxch st(2)
            fsub qword ptr [gMatchDouble_0058a258]
            fdivp st(1), st(0)
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esp + 0x14]
            call _ftol
            cmp eax, 1
            jge L0048c74c
            mov ecx, dword ptr [esp + 0x20]
            lea eax, [esi + ebp]
            mov dword ptr [ecx + eax*4], 0xffffffff
            jmp L0048c76d
    L0048c74c:
            cmp eax, 5
            jle L0048c761
            mov eax, dword ptr [esp + 0x20]
            lea edx, [esi + ebp]
            mov dword ptr [eax + edx*4], 0xfffffffb
            jmp L0048c76d
    L0048c761:
            mov edx, dword ptr [esp + 0x20]
            lea ecx, [esi + ebp]
            neg eax
            mov dword ptr [edx + ecx*4], eax
    L0048c76d:
            mov eax, dword ptr [esp + 0x18]
            inc esi
            cmp esi, eax
            jl L0048c706
            fstp st(0)
            fstp st(0)
            jmp L0048c77e
    L0048c77c:
            fstp st(0)
    L0048c77e:
            mov dword ptr [ebx], eax
            mov dword ptr [ebx + 0xac], edi
            mov eax, dword ptr [ebx - 4]
            test eax, eax
            je L0048c7cd
            lea eax, [ebx - 0x194]
            mov dword ptr [edi + 8], eax
            mov edx, dword ptr [gRace_groups]
            add edi, 0xc
            mov eax, 0x2aaaaaab
            mov ecx, edi
            sub ecx, edx
            imul ecx
            mov eax, dword ptr [gCountRaceGroups]
            sar edx, 1
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            cmp edx, eax
            jge L0048c7cf
            lea edx, [ebx + 0xb0]
            mov dword ptr [edi], 0
            mov dword ptr [edi + 4], edx
            jmp L0048c7cf
    L0048c7cd:
            inc dword ptr [edi]
    L0048c7cf:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x10]
            inc ecx
            add ebp, 0x91
            mov eax, dword ptr [eax]
            add ebx, 0x244
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], eax
            jl L0048c625
    L0048c7f6:
            mov eax, dword ptr [gApplicationDataTwtMounted]
            mov ecx, dword ptr [gRace_groups]
            test eax, eax
            mov dword ptr [gCurrent_race_group], ecx
            jne L0048c814
            mov ecx, dword ptr [esp + 0x3c]
            call ClosePackFileAndSetTiffLoading
    L0048c814:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x304
            ret 4
            lea ecx, [ecx]
            _emit 0xa0
            _emit 0xc4
            _emit 0x48
            _emit 0x00
            _emit 0x35
            _emit 0xc4
            _emit 0x48
            _emit 0x00
            _emit 0x6e
            _emit 0xc4
            _emit 0x48
            _emit 0x00
            _emit 0xa0
            _emit 0xc4
            _emit 0x48
            _emit 0x00
            _emit 0xaf
            _emit 0xc4
            _emit 0x48
            _emit 0x00
            _emit 0xcb
            _emit 0xc4
            _emit 0x48
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0xc3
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
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0xc3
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
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
