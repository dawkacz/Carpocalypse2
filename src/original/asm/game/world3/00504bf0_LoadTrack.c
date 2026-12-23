/* Original assembly of LoadTrack. world3.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00504bf0
void C2_NAKED C2_HOOK_FASTCALL LoadTrack(const char* pFile_name, tTrack_spec* pTrack_spec, tRace_info* pRace_info) {
    __asm {
            sub esp, 0xaa8
            push ebx
            push ebp
            mov dword ptr [esp + 0x1c], edx
            mov ebx, ecx
            push esi
            push edi
            mov edx, offset gMatchFloat_00661064
            xor ecx, ecx
            mov dword ptr [esp + 0x5c], ebx
            mov dword ptr [esp + 0x1c], 0
            call PrintMemoryDump
            mov eax, dword ptr [gMatchString_0066105c]
            mov cx, word ptr [gMatchData_00661060]
            mov word ptr [gCurrent_load_directory+0x4], cx
            mov dword ptr [gCurrent_load_directory], eax
            or ecx, 0xffffffff
            mov edi, ebx
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gCurrent_load_name
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x6b8]
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_name
            or ecx, 0xffffffff
            repne scasb
            not ecx
            mov eax, offset gCurrent_load_name
            dec ecx
            sub eax, 4
            mov edi, offset gCurrent_load_directory
            mov byte ptr [ecx + eax], 0
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x4b8]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_name
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov edx, offset gApplication_path
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x6b8]
            push ecx
            mov ecx, offset gRace_path
            call PathCat
            mov edi, offset gRace_path
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x7b8]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov edx, dword ptr [gRenderer_fixup_basename]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [gDir_separator]
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gRenderer_fixup_extension]
            push ecx
            push edx
            lea ecx, [esp + 0x7c0]
            push eax
            push ecx
            lea edx, [esp + 0x3c8]
            push offset gMatchString_00661050
            push edx
            call sprintf
            mov eax, dword ptr [gMatchData_00657a3c]
            add esp, 0x18
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x3b8]
            mov dword ptr [esp + 0x14], eax
            call DRfopen
            mov ebp, eax
            test ebp, ebp
            je L00504f71
            lea edx, [esp + 0x2b8]
            mov ecx, ebp
            call GetALineAndDontArgue
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x2b8]
            push ecx
            push edx
            call strtok
            add esp, 8
            mov edx, 0x594d9c
            mov ecx, eax
            call DRStricmp
            test eax, eax
            je L00504d9f
            lea eax, [esp + 0x3b8]
            push 0x594d9c
            push eax
            push 0xb0
            call FatalError
            add esp, 0xc
    L00504d9f:
            lea ecx, [esp + 0x14]
            push ecx
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0x10]
            mov esi, eax
            push edx
            push 0x58f418
            push esi
            call sscanf
            add esp, 0xc
            test eax, eax
            je L00504dce
            cmp dword ptr [esp + 0x10], 1
            je L00504de4
    L00504dce:
            lea eax, [esp + 0x3b8]
            push eax
            push esi
            push 0xb1
            call FatalError
            add esp, 0xc
    L00504de4:
            lea edx, [esp + 0x2b8]
            mov ecx, ebp
            call GetALineAndDontArgue
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x2b8]
            push ecx
            push edx
            call strtok
            mov esi, eax
            add esp, 8
            mov edx, offset gMatchString_0066104c
            mov ecx, esi
            call DRStricmp
            test eax, eax
            je L00504f6a
    L00504e1d:
            push 0xfe
            push 0xc
            call BrMemAllocate
            mov ebx, eax
            mov edi, esi
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            not ecx
            push 0xab
            push ecx
            call BrMemAllocate
            mov edx, eax
            mov edi, esi
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            mov dword ptr [ebx + 4], edx
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x14]
            mov dword ptr [ebx + 8], 0
            push ecx
            push 0
            call strtok
            mov esi, eax
            add esp, 8
            test esi, esi
            je L00504f1f
            mov edi, 1
    L00504e90:
            _emit 0x39
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
            jle L00504eab
            movsx edx, byte ptr [esi]
            push 0x107
            push edx
            call _isctype
            add esp, 8
            jmp L00504ebd
    L00504eab:
            movsx eax, byte ptr [esi]
            _emit 0x8b
        _emit 0x0d
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            mov ax, word ptr [ecx + eax*2]
            and eax, 0x107
    L00504ebd:
            test eax, eax
            je L00504f1f
            mov edx, offset gMatchString_00661040
            mov ecx, esi
            call DRStricmp
            test eax, eax
            jne L00504ed6
            or dword ptr [ebx + 8], edi
            jmp L00504f06
    L00504ed6:
            mov edx, offset gMatchString_00661038
            mov ecx, esi
            call DRStricmp
            test eax, eax
            jne L00504ef0
            mov eax, dword ptr [ebx + 8]
            or al, 8
            mov dword ptr [ebx + 8], eax
            jmp L00504f06
    L00504ef0:
            lea edx, [esp + 0x3b8]
            push edx
            push esi
            push 0xb2
            call FatalError
            add esp, 0xc
    L00504f06:
            lea eax, [esp + 0x14]
            push eax
            push 0
            call strtok
            mov esi, eax
            add esp, 8
            test esi, esi
            jne L00504e90
    L00504f1f:
            mov ecx, dword ptr [gMaterial_exceptions]
            lea edx, [esp + 0x2b8]
            mov dword ptr [ebx], ecx
            mov ecx, ebp
            mov dword ptr [gMaterial_exceptions], ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x2b8]
            push edx
            push eax
            call strtok
            mov esi, eax
            add esp, 8
            mov edx, offset gMatchString_0066104c
            mov ecx, esi
            call DRStricmp
            test eax, eax
            jne L00504e1d
            mov ebx, dword ptr [esp + 0x5c]
    L00504f6a:
            mov ecx, ebp
            call PFfclose
    L00504f71:
            lea ecx, [esp + 0x4b8]
            mov edx, offset gRace_path
            push ecx
            mov ecx, edx
            call PathCat
            mov ecx, offset gRace_path
            call OpenPackFileAndSetTiffLoading
            mov edx, offset gRace_path
            lea ecx, [esp + 0x8b8]
            push offset gMatchString_00661028
            mov dword ptr [esp + 0x74], eax
            call PathCat
            mov edx, offset gRace_path
            lea ecx, [esp + 0x1b8]
            push ebx
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x1b8]
            call DRfopen
            mov edi, eax
            test edi, edi
            mov dword ptr [esp + 0x18], edi
            jne L00504fe0
            push 0x32
            call FatalError
            add esp, 4
    L00504fe0:
            lea edx, [esp + 0x98]
            mov ecx, edi
            call GetALineAndDontArgue
            lea edx, [esp + 0x98]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, 0x594d9c
            lea eax, [esp + 0x98]
    L0050500f:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00505037
            test cl, cl
            je L00505033
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00505037
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0050500f
    L00505033:
            xor eax, eax
            jmp L0050503c
    L00505037:
            sbb eax, eax
            sbb eax, -1
    L0050503c:
            test eax, eax
            jne L0050506b
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            push offset gTrack_version
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [gTrack_version]
            add esp, 0xc
            cmp eax, 8
            jne L00505072
    L0050506b:
            xor eax, eax
            mov dword ptr [gTrack_version], eax
    L00505072:
            test eax, eax
            jle L0050507d
            mov ecx, edi
            call ReadGlobalLightingInfo
    L0050507d:
            lea edx, [esp + 0x98]
            mov ecx, edi
            call GetALineAndDontArgue
            lea eax, [esp + 0x98]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x38]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            fld dword ptr [esp + 0x44]
            mov esi, dword ptr [esp + 0xac8]
            add esp, 0xc
            fstp dword ptr [esi + 0xec4]
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0x38]
            push edx
            push 0x65718c
            push eax
            call sscanf
            mov eax, dword ptr [esp + 0x44]
            add esp, 0xc
            mov dword ptr [esi + 0xec8], eax
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [esp + 0x38]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            mov edx, dword ptr [esp + 0x44]
            add esp, 0xc
            mov dword ptr [esi + 0xecc], edx
            call PossibleService
            lea edx, [esp + 0x98]
            mov ecx, edi
            call GetALineAndDontArgue
            lea eax, [esp + 0x98]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x38]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            mov edx, dword ptr [esp + 0x44]
            add esp, 0xc
            mov dword ptr [esi + 0xed0], edx
            call PossibleService
            mov ecx, edi
            call GetAnInt
            test eax, eax
            mov dword ptr [esi + 8], eax
            mov dword ptr [esp + 0x14], 0
            jle L00505391
            lea ebx, [esi + 0x31c]
            add esi, 0x2f0
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x30], esi
    L00505198:
            call PossibleService
            mov ecx, dword ptr [esp + 0x18]
            lea esi, [ebx - 0xfc]
            lea eax, [esi + 4]
            lea edx, [esi - 4]
            push eax
            push esi
            call GetThreeInts
            lea edi, [ebx + 4]
            lea ebp, [ebx + 8]
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [ebx], 0
            mov dword ptr [edi], 0
            mov dword ptr [esp + 0x3c], edi
            mov dword ptr [esp + 0x44], ebp
            mov dword ptr [ebp], 0
            call GetAnInt
            lea ecx, [ebx - 0xf4]
            mov dword ptr [esp + 0x20], 0
            test eax, eax
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [ecx], eax
            jle L0050531b
            mov ecx, dword ptr [esp + 0x30]
            add esi, 0x1c
            mov dword ptr [esp + 0x2c], ecx
    L00505205:
            lea edi, [esi - 0xc]
            mov dword ptr [esp + 0x40], 4
    L00505210:
            mov ecx, dword ptr [esp + 0x18]
            lea ebp, [edi + 4]
            push ebp
            lea edx, [edi - 4]
            push edi
            call GetThreeScalars
            _emit 0xd9
        _emit 0x03
            fadd dword ptr [edi - 4]
            mov eax, dword ptr [esp + 0x3c]
            add edi, 0xc
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [edi - 0xc]
            _emit 0xd8
        _emit 0x00
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd8
        _emit 0x00
            _emit 0xd9
        _emit 0x18
            mov eax, dword ptr [esp + 0x40]
            dec eax
            mov dword ptr [esp + 0x40], eax
            jne L00505210
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fxch st(4)
            fsub dword ptr [esi - 0xc]
            fld dword ptr [esi - 4]
            fsub dword ptr [esi - 0x10]
            mov ecx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x34]
            mov edi, dword ptr [esp + 0xabc]
            add ecx, 0xc
            add esi, 0x30
            fstp dword ptr [esp + 0x4c]
            fxch st(3)
            fsub dword ptr [esi - 0x38]
            fxch st(2)
            fsub dword ptr [esi - 0x40]
            fxch st(1)
            fsub dword ptr [esi - 0x3c]
            fxch st(4)
            fsub dword ptr [esi - 0x38]
            fxch st(3)
            fst dword ptr [esp + 0x64]
            fld st(2)
            fld st(3)
            fxch st(6)
            fstp dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x50]
            fxch st(4)
            fstp dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fst dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x60]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(3)
            fstp dword ptr [ecx - 0x10]
            fld dword ptr [esp + 0x64]
            fxch st(4)
            fmul dword ptr [esp + 0x4c]
            fxch st(4)
            fmul dword ptr [esp + 0x4c]
            fxch st(4)
            fsubp st(3), st(0)
            lea eax, [edx + eax + 0x3f]
            mov dword ptr [esp + 0x2c], ecx
            inc edx
            fsubp st(3), st(0)
            fxch st(1)
            fstp dword ptr [ecx - 0xc]
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [eax + eax*2]
            fxch st(1)
            fstp dword ptr [edi + eax*4]
            mov eax, dword ptr [ecx]
            mov dword ptr [esp + 0x20], edx
            cmp edx, eax
            fstp st(0)
            jl L00505205
            mov ebp, dword ptr [esp + 0x44]
            mov edi, dword ptr [esp + 0x3c]
    L0050531b:
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [esp + 0x34]
            _emit 0xd9
        _emit 0x03
            shl edx, 2
            mov dword ptr [esp + 0x10], edx
            add eax, 0x17
            fild dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [esp + 0x30]
            fdivp st(1), st(0)
            add eax, 0x114
            mov edx, dword ptr [esp + 0xabc]
            mov dword ptr [esp + 0x30], eax
            add ebx, 0x114
            fstp dword ptr [ebx - 0x114]
            mov eax, dword ptr [ecx]
            _emit 0xd9
        _emit 0x07
            shl eax, 2
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [esp + 0x14]
            fild dword ptr [esp + 0x10]
            fdivp st(1), st(0)
            _emit 0xd9
        _emit 0x1f
            mov ecx, dword ptr [ecx]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            shl ecx, 2
            mov dword ptr [esp + 0x10], ecx
            inc eax
            fild dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x14], eax
            fdivp st(1), st(0)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            cmp eax, dword ptr [edx + 8]
            jl L00505198
    L00505391:
            call PossibleService
            mov edi, dword ptr [esp + 0x5c]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x98]
            repne scasb
            not ecx
            sub edi, ecx
            push offset gMatchString_0066105c
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov edx, offset gApplication_path
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x1bc]
            mov byte ptr [esp + 0xa0], 0
            call PathCat
            lea ecx, [esp + 0x98]
            lea edx, [esp + 0x1b8]
            push ecx
            lea ecx, [esp + 0x1bc]
            call PathCat
            lea ecx, [esp + 0x1b8]
            call OpenPackFile
            lea edx, [esp + 0x1b8]
            mov ecx, offset gTrack_storage_space
            mov esi, eax
            call LoadAllImagesInDirectory
            mov ecx, esi
            call ClosePackFile
            call PossibleService
            mov edx, offset gRace_path
            mov ecx, offset gTrack_storage_space
            call LoadAllImagesInDirectory
            call PossibleService
            mov edx, offset gRace_path
            mov ecx, offset gTrack_storage_space
            call LoadAllShadeTablesInDirectory
            call PossibleService
            mov edx, offset gRace_path
            mov ecx, offset gTrack_storage_space
            call LoadTrackMaterials
            call PossibleService
            mov edx, offset gRace_path
            mov ecx, offset gTrack_storage_space
            call LoadTrackModels
            mov eax, dword ptr [gTrack_storage_space+0x4]
            mov dword ptr [esp + 0x14], 0
            test eax, eax
            jle L00505980
    L00505482:
            call PossibleService
            mov edx, dword ptr [gTrack_storage_space+0x2c]
            mov eax, dword ptr [esp + 0x14]
            xor ecx, ecx
            push 0x80
            mov ebx, dword ptr [edx + eax*4]
            mov dword ptr [esp + 0x2c], ebx
            mov cx, word ptr [ebx + 0x10]
            lea edx, [ecx*4 + 4]
            push edx
            call BrMemAllocate
            mov dword ptr [esp + 0x48], eax
            mov esi, dword ptr [ebx + 8]
            xor eax, eax
            add esp, 8
            mov ax, word ptr [ebx + 0x12]
            sub esi, 0x28
            push 0x80
            lea eax, [eax + eax*2]
            shl eax, 2
            push eax
            call BrMemAllocate
            mov edi, 1
            add esp, 8
            cmp word ptr [ebx + 0x10], di
            mov ebp, eax
            mov dword ptr [esp + 0x3c], ebp
            jb L00505599
            mov ecx, dword ptr [esp + 0x40]
            lea ebx, [esi + 0x2c]
            lea eax, [ecx + 4]
            mov dword ptr [esp + 0x20], eax
    L005054fa:
            cmp dword ptr [eax], 0
            jne L0050557a
            mov esi, dword ptr [esp + 0x28]
            xor edx, edx
            mov dword ptr [eax], edi
            lea ecx, [edi + 1]
            mov dx, word ptr [esi + 0x10]
            cmp ecx, edx
            jg L0050557a
            mov ebp, dword ptr [esp + 0x28]
            lea esi, [eax + 4]
            lea edx, [ebx + 0x2c]
    L0050551c:
            _emit 0xd9
        _emit 0x03
            fld dword ptr [ebx - 4]
            fsub dword ptr [edx - 8]
            fxch st(1)
            fsub dword ptr [edx - 4]
            fld dword ptr [ebx + 4]
            _emit 0xd8
        _emit 0x22
            fxch st(2)
            fst dword ptr [esp + 0x60]
            fxch st(1)
            fst dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_0058b190]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00505561
            mov dword ptr [esi], edi
    L00505561:
            xor eax, eax
            inc ecx
            mov ax, word ptr [ebp + 0x10]
            add edx, 0x28
            add esi, 4
            cmp ecx, eax
            jle L0050551c
            mov ebp, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x20]
    L0050557a:
            mov edx, dword ptr [esp + 0x28]
            xor ecx, ecx
            inc edi
            add eax, 4
            mov cx, word ptr [edx + 0x10]
            add ebx, 0x28
            cmp edi, ecx
            mov dword ptr [esp + 0x20], eax
            jle L005054fa
            mov ebx, edx
    L00505599:
            xor ecx, ecx
            cmp word ptr [ebx + 0x12], cx
            mov dword ptr [esp + 0x20], ecx
            jbe L005055eb
            mov dword ptr [esp + 0x2c], ecx
            mov eax, ebp
    L005055ab:
            mov edx, 3
    L005055b0:
            mov esi, dword ptr [ebx + 0xc]
            xor edi, edi
            add eax, 4
            mov di, word ptr [ecx + esi]
            mov esi, dword ptr [esp + 0x40]
            add ecx, 2
            dec edx
            mov esi, dword ptr [esi + edi*4 + 4]
            mov dword ptr [eax - 4], esi
            jne L005055b0
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x2c]
            xor esi, esi
            inc edx
            mov si, word ptr [ebx + 0x12]
            add ecx, 0x28
            cmp edx, esi
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x2c], ecx
            jl L005055ab
    L005055eb:
            xor eax, eax
            mov ax, word ptr [ebx + 0x12]
            lea ecx, [eax - 1]
            test ecx, ecx
            jle L00505941
            xor edi, edi
            xor ebx, ebx
            mov ecx, 1
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x2c], ebx
            mov dword ptr [esp + 0x10], ecx
    L00505611:
            cmp ecx, eax
            mov dword ptr [esp + 0x48], ecx
            jge L00505912
            add edi, 0x28
            lea edx, [ebx + 3]
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x30], edx
    L0050562b:
            xor eax, eax
            mov dword ptr [esp + 0x44], eax
    L00505631:
            lea edx, [eax + ebx]
            xor ecx, ecx
            inc eax
            mov esi, 3
            lea edx, [ebp + edx*4]
            mov dword ptr [esp + 0x74], eax
            mov dword ptr [esp + 0x7c], edx
            cdq
            idiv esi
            add edx, ebx
            lea eax, [ebp + edx*4]
            mov dword ptr [esp + 0x80], eax
    L00505658:
            mov edx, dword ptr [esp + 0x7c]
            mov eax, dword ptr [esp + 0x30]
            mov esi, dword ptr [edx]
            lea edx, [ecx + eax]
            mov eax, dword ptr [esp + 0x80]
            mov edi, dword ptr [ebp + edx*4]
            mov ebp, 3
            mov ebx, dword ptr [eax]
            lea eax, [ecx + 1]
            mov dword ptr [esp + 0x78], eax
            cdq
            idiv ebp
            mov ebp, dword ptr [esp + 0x30]
            add edx, ebp
            mov ebp, dword ptr [esp + 0x3c]
            cmp esi, edi
            mov eax, dword ptr [ebp + edx*4]
            mov dword ptr [esp + 0x58], eax
            jne L0050569b
            cmp ebx, eax
            je L005056ab
    L0050569b:
            cmp esi, eax
            jne L005058b7
            cmp edi, ebx
            jne L005058b7
    L005056ab:
            mov eax, ecx
            sub eax, 0
            je L005056ca
            dec eax
            je L005056c3
            dec eax
            je L005056bc
            xor ebx, ebx
            jmp L005056cf
    L005056bc:
            mov ebx, 4
            jmp L005056cf
    L005056c3:
            mov ebx, 2
            jmp L005056cf
    L005056ca:
            mov ebx, 1
    L005056cf:
            mov edx, dword ptr [esp + 0x44]
            mov esi, 3
            add ecx, 2
            lea edi, [edi + edi*4]
            lea eax, [edx + 2]
            mov ebp, dword ptr [esp + 0x3c]
            cdq
            idiv esi
            mov eax, ecx
            mov ecx, esi
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x84], ecx
            mov ecx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [ecx + 0xc]
            lea esi, [esi + ecx + 0x10]
            mov cl, byte ptr [esi]
            or cl, bl
            mov byte ptr [esi], cl
            mov ecx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x6c], ecx
            mov ecx, dword ptr [esp + 0x58]
            mov esi, dword ptr [esp + 0x6c]
            lea ebx, [ecx + ecx*4]
            lea ecx, [esi + edi*8]
            fld dword ptr [esi + ebx*8 - 0x28]
            fld dword ptr [esi + ebx*8 - 0x24]
            fld dword ptr [esi + ebx*8 - 0x20]
            fxch st(2)
            fsub dword ptr [ecx - 0x28]
            fxch st(1)
            fsub dword ptr [ecx - 0x24]
            fxch st(2)
            fsub dword ptr [ecx - 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            lea edi, [esi + ebx*8]
            mov ebx, dword ptr [esp + 0x84]
            mov edi, edx
            cdq
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            idiv ebx
            fstp dword ptr [esp + 0x54]
            mov ebx, dword ptr [esp + 0x2c]
            add edi, ebx
            mov eax, dword ptr [ebp + edi*4]
            lea eax, [eax + eax*4]
            fld dword ptr [esi + eax*8 - 0x24]
            fld dword ptr [esi + eax*8 - 0x28]
            fld dword ptr [esi + eax*8 - 0x20]
            lea eax, [esi + eax*8]
            add edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [ebp + edx*4]
            lea edx, [eax + eax*4]
            fld dword ptr [esi + edx*8 - 0x24]
            fld dword ptr [esi + edx*8 - 0x28]
            fsub dword ptr [ecx - 0x28]
            lea eax, [esi + edx*8]
            fst dword ptr [esp + 0x8c]
            fxch st(1)
            fsub dword ptr [ecx - 0x24]
            fst dword ptr [esp + 0x90]
            fld dword ptr [eax - 0x20]
            fsub dword ptr [ecx - 0x20]
            fld st(0)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fmul dword ptr [esp + 0x54]
            fsubp st(3), st(0)
            fld st(0)
            fxch st(6)
            fsub dword ptr [eax - 0x24]
            fmulp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(5)
            fmul dword ptr [esp + 0x50]
            mov edi, dword ptr [esp + 0x20]
            fsubp st(5), st(0)
            fxch st(3)
            fsub dword ptr [eax - 0x28]
            fld dword ptr [esp + 0x8c]
            fld dword ptr [esp + 0x90]
            fxch st(2)
            fmulp st(6), st(0)
            fxch st(5)
            faddp st(2), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            fsub dword ptr [eax - 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x4c]
            mov eax, dword ptr [esp + 0x28]
            fsubp st(2), st(0)
            fxch st(3)
            fmulp st(1), st(0)
            mov ecx, dword ptr [eax + 0xc]
            mov eax, dword ptr [esp + 0x34]
            faddp st(2), st(0)
            fxch st(1)
            mov esi, dword ptr [eax + ecx + 8]
            mov edx, dword ptr [edi + ecx + 8]
            fstp dword ptr [esp + 0x58]
            fstp st(0)
            fld dword ptr [esp + 0x58]
            fcomp qword ptr [gMatchDouble_0058b198]
            fnstsw ax
            test ah, 1
            je L005058bf
            test edx, edx
            je L00505842
            mov eax, dword ptr [edx + 0x20]
            test ah, 0x10
            jne L0050584e
    L00505842:
            test esi, esi
            je L0050585f
            mov eax, dword ptr [esi + 0x20]
            test ah, 0x10
            je L0050585f
    L0050584e:
            fld dword ptr [esp + 0x58]
            fcomp qword ptr [gMatchDouble_0058b1a0]
            fnstsw ax
            test ah, 1
            jne L005058bf
    L0050585f:
            mov eax, dword ptr [esp + 0x44]
            sub eax, 0
            je L005058a4
            dec eax
            je L00505891
            dec eax
            je L0050587e
            mov dl, byte ptr [edi + ecx + 0x10]
            lea ecx, [edi + ecx + 0x10]
            xor eax, eax
            or dl, al
            mov byte ptr [ecx], dl
            jmp L005058bf
    L0050587e:
            mov dl, byte ptr [edi + ecx + 0x10]
            lea ecx, [edi + ecx + 0x10]
            mov eax, 4
            or dl, al
            mov byte ptr [ecx], dl
            jmp L005058bf
    L00505891:
            mov dl, byte ptr [edi + ecx + 0x10]
            lea ecx, [edi + ecx + 0x10]
            mov eax, 2
            or dl, al
            mov byte ptr [ecx], dl
            jmp L005058bf
    L005058a4:
            mov dl, byte ptr [edi + ecx + 0x10]
            lea ecx, [edi + ecx + 0x10]
            mov eax, 1
            or dl, al
            mov byte ptr [ecx], dl
            jmp L005058bf
    L005058b7:
            mov edi, dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x2c]
    L005058bf:
            mov ecx, dword ptr [esp + 0x78]
            cmp ecx, 3
            jl L00505658
            mov eax, dword ptr [esp + 0x74]
            cmp eax, 3
            mov dword ptr [esp + 0x44], eax
            jl L00505631
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x48]
            mov esi, dword ptr [esp + 0x34]
            add ecx, 3
            inc eax
            mov dword ptr [esp + 0x30], ecx
            xor ecx, ecx
            mov cx, word ptr [edx + 0x12]
            add esi, 0x28
            cmp eax, ecx
            mov dword ptr [esp + 0x48], eax
            mov dword ptr [esp + 0x34], esi
            jl L0050562b
            mov ecx, dword ptr [esp + 0x10]
    L00505912:
            mov edx, dword ptr [esp + 0x28]
            xor eax, eax
            inc ecx
            add ebx, 3
            mov ax, word ptr [edx + 0x12]
            add edi, 0x28
            lea edx, [ecx - 1]
            mov dword ptr [esp + 0x10], ecx
            lea esi, [eax - 1]
            mov dword ptr [esp + 0x2c], ebx
            cmp edx, esi
            mov dword ptr [esp + 0x20], edi
            jl L00505611
            mov ebx, dword ptr [esp + 0x28]
    L00505941:
            push ebp
            call BrMemFree
            mov eax, dword ptr [esp + 0x44]
            add esp, 4
            push eax
            call BrMemFree
            or byte ptr [ebx + 0x20], 0x80
            add esp, 4
            push 0x80
            push ebx
            call BrModelUpdate
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [gTrack_storage_space+0x4]
            add esp, 8
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00505482
    L00505980:
            mov edx, offset gMatchFloat_00660ff8
            xor ecx, ecx
            call PrintMemoryDump
            lea ecx, [esp + 0x4b8]
            mov edx, offset gRace_path
            push ecx
            lea ecx, [esp + 0x5bc]
            call PathCat
            mov edi, 0x594e9c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x5b8]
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
            lea eax, [esp + 0x5b8]
            and ecx, 3
            push eax
            rep movsb
            call BrActorLoad
            mov esi, dword ptr [esp + 0x28]
            add esp, 4
            mov edx, offset gMatchFloat_00660fdc
            xor ecx, ecx
            mov dword ptr [esi + 0x14], eax
            call PrintMemoryDump
            call PossibleService
            mov ebp, dword ptr [esp + 0x18]
            mov edx, offset gRace_path
            mov ecx, ebp
            call ReadSmashableEnvironment
            mov edx, offset gMatchFloat_00660fb8
            xor ecx, ecx
            call PrintMemoryDump
            mov ecx, ebp
            call ReadPedSpecs
            call PossibleService
            call PackFileRevertTiffLoading
            mov ecx, esi
            call ExtractColumns
            call PackFileRerevertTiffLoading
            call FinishUpLoadingPeds
            mov edx, offset gMatchFloat_00660f8c
            xor ecx, ecx
            call PrintMemoryDump
            mov eax, dword ptr [gRendering_accessories]
            mov ecx, dword ptr [esi + 0x14]
            test eax, eax
            mov dword ptr [gTrack_actor], ecx
            jne L00505a8b
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L00505a8b
            mov dword ptr [esp + 0x88], 1
            call PossibleService
            mov ecx, dword ptr [gTrack_actor]
            lea edx, [esp + 0x88]
            push edx
            mov edx, offset SetAccessoryRenderingCB
            call DRActorEnumRecurse
    L00505a8b:
            mov eax, dword ptr [esp + 0x24]
            mov edx, dword ptr [gUniverse_actor]
            mov ecx, dword ptr [eax + 0x14]
            push ecx
            push edx
            call BrActorAdd
            add esp, 8
            lea edx, [esp + 0x98]
            mov ecx, ebp
            call GetALineAndDontArgue
            lea eax, [esp + 0x98]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            push 0x58f45c
            push eax
            call strtok
            mov ebx, eax
            mov edi, 0x65596c
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            not ecx
            sub edi, ecx
            push 0x657a04
            mov esi, edi
            mov edx, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov edx, offset gApplication_path
            and ecx, 3
            rep movsb
            mov ecx, offset gAdditional_model_path
            call PathCat
            mov edx, offset gAdditional_model_path
            push ebx
            mov ecx, edx
            call PathCat
            call PossibleService
            push 0x3e8
            push offset gAdditional_models
            push offset gAdditional_model_path
            call BrModelLoadMany
            add esp, 0xc
            xor ecx, ecx
            test eax, eax
            mov dword ptr [gNumber_of_additional_models], eax
            jle L00505b64
            mov edx, offset gAdditional_models
            mov esi, 0x80
    L00505b51:
            mov eax, dword ptr [edx]
            inc ecx
            add edx, 4
            mov word ptr [eax + 0x20], si
            mov eax, dword ptr [gNumber_of_additional_models]
            cmp ecx, eax
            jl L00505b51
    L00505b64:
            push eax
            push offset gAdditional_models
            call BrModelAddMany
            add esp, 8
            call PossibleService
            lea ecx, [esp + 0x98]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            push 0x58f45c
            push eax
            call strtok
            mov ebx, eax
            mov edi, 0x594e9c
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            not ecx
            sub edi, ecx
            push 0x6579fc
            mov esi, edi
            mov edx, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov edx, offset gApplication_path
            and ecx, 3
            rep movsb
            mov ecx, offset gAdditional_actor_path
            call PathCat
            mov edx, offset gAdditional_actor_path
            push ebx
            mov ecx, edx
            call PathCat
            push offset gAdditional_actor_path
            call BrActorLoad
            add esp, 4
            mov dword ptr [gAdditional_actors], eax
            test eax, eax
            jne L00505c10
            xor ebx, ebx
            push ebx
            push ebx
            call BrActorAllocate
            add esp, 8
            mov dword ptr [gAdditional_actors], eax
            jmp L00505c12
    L00505c10:
            xor ebx, ebx
    L00505c12:
            push eax
            mov eax, dword ptr [gUniverse_actor]
            push eax
            call BrActorAdd
            add esp, 8
            lea edx, [esp + 0x98]
            mov ecx, ebp
            mov dword ptr [gLast_actor], ebx
            call GetAString
            cmp dword ptr [gAusterity_mode], ebx
            jne L00505d41
            lea edi, [esp + 0x98]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x98]
            repne scasb
            not ecx
            dec ecx
            sub edx, 4
            mov esi, 0x59ad0c
            add ecx, edx
    L00505c63:
            mov dl, byte ptr [ecx]
            mov al, dl
            cmp dl, byte ptr [esi]
            jne L00505c87
            test al, al
            je L00505c83
            mov dl, byte ptr [ecx + 1]
            mov al, dl
            cmp dl, byte ptr [esi + 1]
            jne L00505c87
            add ecx, 2
            add esi, 2
            test al, al
            jne L00505c63
    L00505c83:
            xor eax, eax
            jmp L00505c8c
    L00505c87:
            sbb eax, eax
            sbb eax, -1
    L00505c8c:
            cmp eax, ebx
            jne L00505d41
            push offset gTrack_flic_buffer_size
            mov edx, offset gTrack_flic_buffer
            lea ecx, [esp + 0x9c]
            mov dword ptr [gTrack_flic_buffer], ebx
            call LoadFlicData
            test eax, eax
            jne L00505cc6
            lea eax, [esp + 0x98]
            push eax
            push 0x75
            call FatalError
            add esp, 8
    L00505cc6:
            mov ecx, dword ptr [gTrack_flic_buffer]
            mov edx, dword ptr [gTrack_flic_buffer_size]
            push ebx
            push ebx
            push ebx
            push ebx
            push ecx
            push edx
            push offset gTrack_flic_descriptor
            or edx, 0xffffffff
            lea ecx, [esp + 0xb4]
            call StartFlic
            mov eax, dword ptr [gTrack_flic_descriptor+0x44]
            add eax, 3
            push 0xcd
            and al, 0xfc
            imul eax, dword ptr [gTrack_flic_descriptor+0x48]
            push eax
            call BrMemAllocate
            mov cx, word ptr [gTrack_flic_descriptor+0x48]
            add esp, 8
            mov edx, dword ptr [gTrack_flic_descriptor+0x44]
            push ebx
            push eax
            mov eax, dword ptr [gScreen]
            push ecx
            mov cl, byte ptr [eax + 0x2c]
            call DRPixelmapAllocate
            mov esi, eax
            push esi
            call BrMapAdd
            add esp, 4
            mov edx, esi
            mov ecx, offset gTrack_flic_descriptor
            call AssertFlicPixelmap
            jmp L00505d59
    L00505d41:
            lea ecx, [esp + 0x98]
            mov dword ptr [gTrack_flic_buffer], ebx
            push ecx
            call BrMapFind
            add esp, 4
            mov esi, eax
    L00505d59:
            cmp dword ptr [gAusterity_mode], ebx
            je L00505dd8
            cmp esi, ebx
            je L00505dd8
            mov edx, dword ptr [gTrack_storage_space+0x10]
            xor eax, eax
            cmp edx, ebx
            jle L00505dcf
            mov edi, dword ptr [gTrack_storage_space+0x30]
            mov ecx, edi
    L00505d79:
            cmp dword ptr [ecx], esi
            je L00505d8e
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00505d79
            xor esi, esi
            mov edi, 1
            jmp L00505ddc
    L00505d8e:
            mov edx, dword ptr [edi + eax*4]
            lea esi, [eax*4]
            push edx
            call BrMapRemove
            mov eax, dword ptr [gTrack_storage_space+0x30]
            add esp, 4
            mov ecx, dword ptr [eax + esi]
            push ecx
            call BrPixelmapFree
            mov eax, dword ptr [gTrack_storage_space+0x30]
            mov edx, dword ptr [gTrack_storage_space+0x10]
            add esp, 4
            mov ecx, dword ptr [eax + edx*4 - 4]
            mov dword ptr [eax + esi], ecx
            mov eax, dword ptr [gTrack_storage_space+0x10]
            dec eax
            mov dword ptr [gTrack_storage_space+0x10], eax
    L00505dcf:
            xor esi, esi
            mov edi, 1
            jmp L00505ddc
    L00505dd8:
            mov edi, dword ptr [esp + 0x1c]
    L00505ddc:
            cmp esi, ebx
            mov dword ptr [gProgram_state+0x1bdc], esi
            je L00505dec
            mov si, word ptr [esi + 0x36]
            jmp L00505df1
    L00505dec:
            mov esi, 0x64
    L00505df1:
            call PossibleService
            mov ecx, ebp
            call GetAnInt
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
            fdivr dword ptr [gMatchFloat_0058b1a8]
            fmul qword ptr [gMatchDouble_0058b1b0]
            call _ftol
            mov ecx, ebp
            mov word ptr [gSky_image_width], ax
            call GetAFloat
            fmul qword ptr [gMatchDouble_0058b1b0]
            call _ftol
            mov ecx, ebp
            mov word ptr [gSky_image_height], ax
            and esi, 0xffff
            call GetAnInt
            mov edx, eax
            mov eax, esi
            xor ecx, ecx
            sub eax, edx
            mov cx, word ptr [gSky_image_height]
            imul eax, ecx
            cdq
            idiv esi
            mov word ptr [gSky_image_underground], ax
            call MungeForwardSky
            call MungeRearviewSky
            call PossibleService
            mov edx, offset gDepth_effect_names
            mov ecx, ebp
            push 3
            call GetALineAndInterpretCommand
            mov edx, offset gProgram_state+0x1bc8
            mov ecx, ebp
            push offset gProgram_state+0x1bcc
            mov dword ptr [gProgram_state+0x1bc4], eax
            call GetPairOfInts
            mov edx, offset gProgram_state+0x1bd0
            mov ecx, ebp
            push offset gProgram_state+0x1bd8
            push offset gProgram_state+0x1bd4
            call GetThreeInts
            mov edx, dword ptr [gProgram_state+0x1bd0]
            mov eax, dword ptr [gProgram_state+0x1bd4]
            mov ecx, dword ptr [gProgram_state+0x1bd8]
            mov dword ptr [gTrack_depth_colour_red], edx
            mov dword ptr [gTrack_depth_colour_green], eax
            mov dword ptr [gTrack_depth_colour_blue], ecx
            call ChangeDepthEffect
            cmp edi, ebx
            je L00505f08
            mov ecx, dword ptr [gProgram_state+0x1bc4]
            mov eax, 1
            cmp ecx, eax
            je L00505f08
            mov dword ptr [gProgram_state+0x1bc4], eax
            mov eax, 0xf8
            mov dword ptr [gProgram_state+0x1bc8], 7
            mov dword ptr [gProgram_state+0x1bcc], ebx
            mov dword ptr [gProgram_state+0x1bd0], eax
            mov dword ptr [gProgram_state+0x1bd4], eax
            mov dword ptr [gProgram_state+0x1bd8], eax
    L00505f08:
            call PossibleService
            mov ecx, ebp
            call ReadSpecialVolumes
            mov ecx, dword ptr [esp + 0x24]
            mov edx, ebp
            call ReadSoundGenerators
            lea edx, [esp + 0x98]
            mov ecx, ebp
            call GetAString
            lea edx, [esp + 0x98]
            push edx
            call BrMapFind
            add esp, 4
            lea edx, [esp + 0x98]
            mov ecx, ebp
            mov dword ptr [gProgram_state+0x1c0c], eax
            call GetAString
            lea eax, [esp + 0x98]
            push eax
            call BrMapFind
            add esp, 4
            lea edx, [esp + 0x98]
            mov ecx, ebp
            mov dword ptr [gProgram_state+0x1c10], eax
            call GetAString
            lea ecx, [esp + 0x98]
            push ecx
            call BrMapFind
            add esp, 4
            mov ecx, ebp
            mov dword ptr [gProgram_state+0x1c14], eax
            call GetAnInt
            cmp eax, ebx
            mov dword ptr [gProgram_state+0x1c18], eax
            je L0050601c
            lea edx, [eax + eax*4]
            push 0xd3
            shl edx, 2
            push edx
            call BrMemAllocate
            mov ecx, dword ptr [gProgram_state+0x1c18]
            add esp, 8
            xor edi, edi
            cmp ecx, ebx
            mov dword ptr [gProgram_state+0x1c1c], eax
            jle L0050601c
            xor esi, esi
            jmp L00505fca
    L00505fc5:
            mov eax, dword ptr [gProgram_state+0x1c1c]
    L00505fca:
            mov ebx, dword ptr [esp + 0x18]
            lea ecx, [eax + esi + 0x10]
            push ecx
            lea edx, [eax + esi + 0xc]
            lea ecx, [eax + esi + 8]
            push edx
            push ecx
            lea edx, [eax + esi + 4]
            mov ecx, ebx
            call GetFourScalars
            lea edx, [esp + 0x98]
            mov ecx, ebx
            call GetAString
            lea edx, [esp + 0x98]
            push edx
            call BrMaterialFind
            mov ecx, dword ptr [gProgram_state+0x1c1c]
            add esp, 4
            inc edi
            mov dword ptr [ecx + esi], eax
            mov eax, dword ptr [gProgram_state+0x1c18]
            add esi, 0x14
            cmp edi, eax
            jl L00505fc5
    L0050601c:
            call PossibleService
            mov edi, dword ptr [esp + 0x18]
            lea edx, [esp + 0x98]
            mov ecx, edi
            call GetAString
            lea edx, [esp + 0x98]
            push edx
            call BrMapFind
            mov ebx, dword ptr [esp + 0xac0]
            add esp, 4
            test eax, eax
            mov dword ptr [ebx + 0xf04], eax
            jne L005060ac
            lea eax, [esp + 0x98]
            push 0x58f45c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x98]
            push ecx
            call BrMapFind
            add esp, 4
            mov dword ptr [ebx + 0xf04], eax
            test eax, eax
            jne L005060ac
            lea edx, [esp + 0x98]
            lea ecx, [esp + 0x98]
            call Uppercaseificate
            lea edx, [esp + 0x98]
            push edx
            call BrMapFind
            add esp, 4
            mov dword ptr [ebx + 0xf04], eax
    L005060ac:
            mov eax, dword ptr [gBack_screen]
            mov ecx, dword ptr [ebx + 0xf04]
            xor edx, edx
            mov dl, byte ptr [eax + 0x2c]
            call BRPM_convert
            mov edx, offset gMatchFloat_00660f64
            xor ecx, ecx
            call PrintMemoryDump
            lea esi, [ebx + 0xed8]
            mov ebp, 4
    L005060d8:
            lea ecx, [esi + 4]
            lea edx, [esi - 4]
            push ecx
            push esi
            mov ecx, edi
            call GetThreeScalars
            add esi, 0xc
            dec ebp
            jne L005060d8
            mov eax, dword ptr [gGraf_spec_index]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            shl eax, 2
            cmp dword ptr [eax + gGraf_specs+0xc], 0x280
            jne L00506117
            cmp dword ptr [eax + gGraf_specs+0x10], 0x1e0
            je L005061ef
    L00506117:
            fld dword ptr [ebx + 0xef8]
            fsub dword ptr [gMatchFloat_0058b1b8]
            lea esi, [ebx + 0xed4]
            push 0x3ffc
            push esi
            fstp dword ptr [ebx + 0xef8]
            fld dword ptr [ebx + 0xefc]
            fsub dword ptr [gMatchFloat_0058b1bc]
            fstp dword ptr [ebx + 0xefc]
            call BrMatrix34PostRotateX
            mov eax, dword ptr [gGraf_spec_index]
            add esp, 8
            xor ebp, ebp
            lea ecx, [eax + eax*2]
            push ecx
            lea eax, [eax + ecx*4]
            shl eax, 2
            fild dword ptr [eax + gGraf_specs+0x10]
            fmul dword ptr [gMatchFloat_0058b1c0]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fild dword ptr [eax + gGraf_specs+0xc]
            push ebp
            push ecx
            fmul dword ptr [gMatchFloat_0058b1c4]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push esi
            call BrMatrix34PostScale
            add esp, 0x10
            push 0xc004
            push esi
            call BrMatrix34PostRotateX
            mov eax, dword ptr [gGraf_spec_index]
            add esp, 8
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            mov eax, dword ptr [eax*4 + gGraf_specs+0xc]
            cdq
            sub eax, edx
            sar eax, 1
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
            fadd dword ptr [ebx + 0xef8]
            fstp dword ptr [ebx + 0xef8]
            mov eax, dword ptr [gGraf_spec_index]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            mov eax, dword ptr [edx*4 + gGraf_specs+0x10]
            cdq
            sub eax, edx
            sar eax, 1
            mov dword ptr [esp + 0x1c], eax
            fild dword ptr [esp + 0x1c]
            fadd dword ptr [ebx + 0xefc]
            fstp dword ptr [ebx + 0xefc]
            jmp L005061f1
    L005061ef:
            xor ebp, ebp
    L005061f1:
            lea edx, [esp + 0x98]
            mov ecx, edi
            call GetALineAndDontArgue
            mov edx, 0xfffffffe
            mov ecx, edi
            push ebp
            push 0x438
            call AddFunkotronics
            lea edx, [esp + 0x98]
            mov ecx, edi
            call GetALineAndDontArgue
            mov eax, dword ptr [gUniverse_actor]
            mov edx, 0xfffffffe
            push ebp
            push 0x438
            push eax
            mov ecx, edi
            call AddGroovidelics
            call PossibleService
            mov edx, offset gMatchFloat_00660f40
            xor ecx, ecx
            call PrintMemoryDump
            mov eax, dword ptr [gTrack_storage_space+0x4]
            mov dword ptr [esp + 0x14], ebp
            cmp eax, ebp
            jle L00506522
            jmp L0050625d
    L0050625b:
            xor ebp, ebp
    L0050625d:
            call PossibleService
            mov ecx, dword ptr [gTrack_storage_space+0x2c]
            mov edx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [ecx + edx*4]
            cmp ebx, ebp
            je L00506420
            mov ebp, dword ptr [ebx + 4]
            test ebp, ebp
            mov dword ptr [esp + 0x1c], ebp
            je L00506420
            mov eax, dword ptr [gTree_surgery_pass1_count]
            xor esi, esi
            test eax, eax
            jle L005062b1
            mov edi, offset gTree_surgery_pass1
    L00506296:
            push edi
            push ebp
            call strstr
            add esp, 8
            cmp eax, ebp
            je L005062b1
            mov eax, dword ptr [gTree_surgery_pass1_count]
            inc esi
            add edi, 8
            cmp esi, eax
            jl L00506296
    L005062b1:
            cmp esi, dword ptr [gTree_surgery_pass1_count]
            je L00506420
            mov eax, dword ptr [gTree_surgery_pass2_count]
            xor edi, edi
            test eax, eax
            jle L00506420
            mov ebp, offset gTree_surgery_pass2
    L005062d1:
            mov eax, dword ptr [esp + 0x1c]
            mov esi, ebp
    L005062d7:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L005062fb
            test cl, cl
            je L005062f7
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L005062fb
            add eax, 2
            add esi, 2
            test cl, cl
            jne L005062d7
    L005062f7:
            xor eax, eax
            jmp L00506300
    L005062fb:
            sbb eax, eax
            sbb eax, -1
    L00506300:
            test eax, eax
            je L00506316
            mov eax, dword ptr [gTree_surgery_pass2_count]
            inc edi
            add ebp, 0x30
            cmp edi, eax
            jl L005062d1
            jmp L00506420
    L00506316:
            lea edi, [edi + edi*2]
            or ecx, 0xffffffff
            shl edi, 4
            add edi, offset gTree_surgery_pass2+0x18
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x198]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x198]
            call LoadModel
            mov ebp, eax
            test ebp, ebp
            je L00506420
            mov ecx, dword ptr [ebx + 0xc]
            push ecx
            call BrResFree
            mov edx, dword ptr [ebx + 8]
            add esp, 4
            push edx
            call BrResFree
            mov eax, dword ptr [ebp + 0xc]
            add esp, 4
            push eax
            call BrResClass
            mov ecx, dword ptr [ebp + 0xc]
            add esp, 4
            push eax
            push ecx
            call BrResSize
            add esp, 4
            push eax
            push ebx
            call BrResAllocate
            add esp, 0xc
            mov dword ptr [ebx + 0xc], eax
            mov edx, dword ptr [ebp + 0xc]
            push edx
            call BrResSize
            mov esi, dword ptr [ebp + 0xc]
            mov edi, dword ptr [ebx + 0xc]
            mov ecx, eax
            add esp, 4
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov cx, word ptr [ebp + 0x12]
            mov word ptr [ebx + 0x12], cx
            mov edx, dword ptr [ebp + 8]
            push edx
            call BrResClass
            add esp, 4
            push eax
            mov eax, dword ptr [ebp + 8]
            push eax
            call BrResSize
            add esp, 4
            push eax
            push ebx
            call BrResAllocate
            add esp, 0xc
            mov dword ptr [ebx + 8], eax
            mov ecx, dword ptr [ebp + 8]
            push ecx
            call BrResSize
            mov esi, dword ptr [ebp + 8]
            mov edi, dword ptr [ebx + 8]
            mov ecx, eax
            add esp, 4
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            push 0x7fff
            and ecx, 3
            push ebx
            rep movsb
            mov ax, word ptr [ebp + 0x10]
            mov word ptr [ebx + 0x10], ax
            call BrModelUpdate
            add esp, 8
    L00506420:
            mov ebx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gTrack_storage_space+0x2c]
            mov eax, dword ptr [ecx + ebx*4]
            test eax, eax
            je L00506503
            mov cx, word ptr [eax + 0x20]
            test cl, 0x82
            je L00506503
            mov edx, dword ptr [eax + 4]
            test edx, edx
            je L00506458
            cmp byte ptr [edx], 0x2d
            je L00506458
            and ecx, 0xff7d
            mov word ptr [eax + 0x20], cx
    L00506458:
            mov edx, dword ptr [gTrack_storage_space+0x2c]
            xor ebp, ebp
            mov eax, dword ptr [edx + ebx*4]
            mov ecx, dword ptr [eax + 0x4c]
            cmp word ptr [ecx + 8], bp
            jbe L005064df
            xor edi, edi
    L0050646e:
            mov edx, dword ptr [gTrack_storage_space+0x2c]
            mov ecx, dword ptr [edx + ebx*4]
            mov eax, dword ptr [ecx + 0x4c]
            mov ecx, dword ptr [ecx + 0xc]
            mov edx, dword ptr [eax + 0x18]
            xor eax, eax
            add edx, edi
            mov esi, dword ptr [edx + 0xc]
            mov edx, dword ptr [edx + 8]
            mov ax, word ptr [esi]
            lea eax, [eax + eax*4]
            mov esi, dword ptr [ecx + eax*8 + 8]
            test esi, esi
            mov dword ptr [edx], esi
            je L005064c6
            mov ecx, esi
            call SmoothificateWorldMaterial
            mov eax, dword ptr [esi + 0x48]
            test eax, eax
            jne L005064c6
            push offset gMatchString_00660f30
            call BrTableFind
            add esp, 4
            mov dword ptr [esi + 0x48], eax
            push 0x7fff
            push esi
            call BrMaterialUpdate
            add esp, 8
    L005064c6:
            mov eax, dword ptr [gTrack_storage_space+0x2c]
            inc ebp
            add edi, 0x24
            mov ecx, dword ptr [eax + ebx*4]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x4c]
            mov ax, word ptr [edx + 8]
            cmp ebp, eax
            jl L0050646e
    L005064df:
            mov ecx, dword ptr [gTrack_storage_space+0x2c]
            mov ecx, dword ptr [ecx + ebx*4]
            test byte ptr [ecx + 0x20], 0x80
            je L005064fe
            push 0x7fff
            push ecx
            call BrModelUpdate
            add esp, 8
            jmp L00506503
    L005064fe:
            call DodgyModelUpdate
    L00506503:
            mov eax, dword ptr [gTrack_storage_space+0x4]
            inc ebx
            cmp ebx, eax
            mov dword ptr [esp + 0x14], ebx
            jl L0050625b
            mov edi, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0xabc]
            xor ebp, ebp
    L00506522:
            call PossibleService
            mov edx, offset gMatchFloat_00660f10
            xor ecx, ecx
            call PrintMemoryDump
            mov ecx, edi
            call LoadAIWorldTrackInfo
            mov edx, offset gMatchFloat_00660ef8
            xor ecx, ecx
            call PrintMemoryDump
            call MungeSmashMaterialNames
            call PackFileRevertTiffLoading
            mov ecx, edi
            call GetAnInt
            cmp eax, ebp
            mov dword ptr [esp + 0x48], eax
            jle L0050679d
            mov edx, eax
            add ebx, 0xf0c
            mov dword ptr [esp + 0x10], edx
            jmp L00506573
    L00506571:
            xor ebp, ebp
    L00506573:
            call PossibleService
            mov ecx, edi
            call GetAFloat
            fstp dword ptr [ebx - 4]
            mov ecx, edi
            call GetAFloat
            _emit 0xd9
        _emit 0x1b
            mov ecx, edi
            call GetAFloat
            fstp dword ptr [ebx + 4]
            mov ecx, edi
            call GetAFloat
            fstp dword ptr [ebx + 8]
            mov ecx, edi
            call GetAnInt
            mov ecx, edi
            mov dword ptr [ebx + 0xc], eax
            call GetAnInt
            mov ecx, edi
            mov dword ptr [ebx + 0x10], eax
            call GetAnInt
            mov ecx, edi
            mov dword ptr [ebx + 0x14], eax
            call GetAFloat
            fstp dword ptr [ebx + 0x18]
            mov ecx, edi
            call GetAnInt
            lea edx, [esp + 0x98]
            mov ecx, edi
            mov dword ptr [ebx + 0x1c], eax
            call GetAString
            lea eax, [esp + 0x98]
            push 0x58f45c
            push eax
            call strtok
            mov dword ptr [esp + 0x2c], eax
            add esp, 8
            mov esi, offset gMatchString_00657d10
            lea eax, [esp + 0x98]
    L00506604:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00506628
            test cl, cl
            je L00506624
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00506628
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00506604
    L00506624:
            xor eax, eax
            jmp L0050662d
    L00506628:
            sbb eax, eax
            sbb eax, -1
    L0050662d:
            cmp eax, ebp
            je L0050677b
            mov esi, 0x58f3bc
            lea eax, [esp + 0x98]
    L00506641:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00506665
            test cl, cl
            je L00506661
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00506665
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00506641
    L00506661:
            xor eax, eax
            jmp L0050666a
    L00506665:
            sbb eax, eax
            sbb eax, -1
    L0050666a:
            cmp eax, ebp
            je L0050677b
            mov esi, offset gMatchData_0065a784
            lea eax, [esp + 0x98]
    L0050667e:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L005066a2
            test cl, cl
            je L0050669e
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L005066a2
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0050667e
    L0050669e:
            xor eax, eax
            jmp L005066a7
    L005066a2:
            sbb eax, eax
            sbb eax, -1
    L005066a7:
            cmp eax, ebp
            je L0050677b
            mov esi, offset gMatchData_0065a780
            lea eax, [esp + 0x98]
    L005066bb:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L005066df
            test cl, cl
            je L005066db
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L005066df
            add eax, 2
            add esi, 2
            test cl, cl
            jne L005066bb
    L005066db:
            xor eax, eax
            jmp L005066e4
    L005066df:
            sbb eax, eax
            sbb eax, -1
    L005066e4:
            cmp eax, ebp
            je L0050677b
            mov edx, dword ptr [esp + 0x24]
            or ecx, 0xffffffff
            mov edi, edx
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x59b0b4
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov dword ptr [esp + 0x1c], eax
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov eax, dword ptr [esp + 0x1c]
            dec edi
            mov ecx, eax
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, offset gTrack_storage_space
            call LoadSinglePixelmap
            mov edx, dword ptr [esp + 0x24]
            mov edi, 0x65fe80
            or ecx, 0xffffffff
            xor eax, eax
            mov byte ptr [edx + ebp], 0
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
            mov ecx, offset gTrack_storage_space
            call LoadSingleMaterial
            mov dword ptr [ebx + 0x20], eax
            jmp L0050677e
    L0050677b:
            mov dword ptr [ebx + 0x20], ebp
    L0050677e:
            mov eax, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x18]
            add ebx, 0x28
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L00506571
            mov ebx, dword ptr [esp + 0xabc]
            xor ebp, ebp
    L0050679d:
            call PackFileRerevertTiffLoading
            mov esi, dword ptr [esp + 0x48]
            mov ecx, 0x3f800000
            cmp esi, 0xa
            jge L005067eb
            lea edx, [esi + esi*4]
            lea eax, [ebx + edx*8 + 0xf0c]
            mov edx, 0xa
            sub edx, esi
            mov esi, 1
    L005067c6:
            mov dword ptr [eax - 4], ecx
            mov dword ptr [eax], ecx
            mov dword ptr [eax + 4], ecx
            mov dword ptr [eax + 8], ebp
            mov dword ptr [eax + 0xc], ebp
            mov dword ptr [eax + 0x10], ebp
            mov dword ptr [eax + 0x14], ebp
            mov dword ptr [eax + 0x18], ecx
            mov dword ptr [eax + 0x1c], esi
            mov dword ptr [eax + 0x20], ebp
            add eax, 0x28
            dec edx
            jne L005067c6
            jmp L005067f0
    L005067eb:
            mov esi, 1
    L005067f0:
            mov dword ptr [ebx + 0x1098], ecx
            mov dword ptr [ebx + 0x109c], ecx
            mov dword ptr [ebx + 0x10a0], ebp
            mov dword ptr [ebx + 0x10a4], ebp
            mov dword ptr [ebx + 0x10a8], 0xffffffff
            mov dword ptr [ebx + 0x10ac], ebp
            mov dword ptr [ebx + 0x10b0], ebp
            mov dword ptr [ebx + 0x10b4], ebp
            mov dword ptr [ebx + 0x10b8], esi
            mov dword ptr [ebx + 0x10bc], ebp
            mov eax, dword ptr [gDefault_water_spec_vol_real]
            mov ecx, edi
            mov dword ptr [eax + 0xb0], 0xa
            call GetAnInt
            mov esi, eax
            cmp esi, 0x28
            mov dword ptr [esp + 0x10], esi
            jle L0050685b
            mov ecx, offset gMatchFloat_00660ee0
            call PDFatalError
    L0050685b:
            mov ecx, dword ptr [gCount_smashable_noncars]
            push 0xde
            push 0x104
            lea eax, [esi + ecx + 0x28]
            push eax
            mov dword ptr [gProgram_state+0x5ecc], eax
            call BrMemCalloc
            mov ebp, eax
            xor ebx, ebx
            add esp, 0xc
            cmp ebp, ebx
            jne L00506893
            cmp esi, ebx
            je L00506893
            push 0x32
            call FatalError
            add esp, 4
    L00506893:
            mov ecx, 0x19
            xor eax, eax
            mov edi, offset gNon_car_spec_indices
            mov dword ptr [gProgram_state+0x5ec8], ebp
            rep stosd
            mov esi, 0x28
            mov edi, 0xffff
    L005068b1:
            push 0xf6
            push 0x4d8
            mov dword ptr [ebp + 0xc], ebx
            call BrMemAllocate
            mov dword ptr [ebp + 8], eax
            mov dword ptr [eax + 0x23c], ebp
            mov edx, dword ptr [ebp + 8]
            add esp, 8
            add ebp, 0x104
            dec esi
            mov byte ptr [edx + 0x238], 1
            mov eax, dword ptr [ebp - 0xfc]
            mov dword ptr [eax + 0x1a0], edi
            mov ecx, dword ptr [ebp - 0xfc]
            mov dword ptr [ecx + 0x1a4], ebx
            jne L005068b1
            mov edx, dword ptr [gCount_smashable_noncars]
            mov edi, dword ptr [esp + 0x10]
            xor ebx, ebx
            lea eax, [edi + edx]
            test eax, eax
            jle L00506a52
            mov eax, edi
            mov dword ptr [esp + 0x24], ebx
            shl eax, 5
            mov dword ptr [esp + 0x1c], eax
    L0050691e:
            call PossibleService
            push 0xf6
            push 0x4d8
            call BrMemAllocate
            mov dword ptr [ebp + 8], eax
            mov dword ptr [eax + 0x23c], ebp
            mov ecx, dword ptr [ebp + 8]
            add esp, 8
            cmp ebx, edi
            mov byte ptr [ecx + 0x238], 1
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [edx + 0x1a0], 0xffff
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [eax + 0x1a4], 0
            jge L00506978
            mov ecx, dword ptr [esp + 0x18]
            lea edx, [esp + 0x98]
            call GetAString
            jmp L005069b3
    L00506978:
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x1c]
            sub eax, ecx
            mov ecx, dword ptr [gSmashable_noncars]
            lea edx, [esp + 0x98]
            lea edi, [ecx + eax]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov edi, dword ptr [esp + 0x10]
    L005069b3:
            push offset gMatchString_00660ed8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x1bc]
            call PathCat
            lea ecx, [esp + 0x98]
            lea edx, [esp + 0x1b8]
            push ecx
            lea ecx, [esp + 0x1bc]
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x1b8]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L00506a0d
            lea edx, [esp + 0x1b8]
            push edx
            push 0x6b
            call FatalError
            add esp, 8
    L00506a0d:
            mov edx, ebp
            mov ecx, esi
            call ReadNonCarMechanicsData
            call PossibleService
            mov ecx, dword ptr [ebp]
            mov al, bl
            inc al
            mov byte ptr [ecx + gNon_car_spec_indices], al
            mov ecx, esi
            call PFfclose
            mov edx, dword ptr [gCount_smashable_noncars]
            mov esi, dword ptr [esp + 0x24]
            inc ebx
            add esi, 0x20
            lea eax, [edi + edx]
            add ebp, 0x104
            cmp ebx, eax
            mov dword ptr [esp + 0x24], esi
            jl L0050691e
    L00506a52:
            call DisposeSmashEnvNonCars
            mov eax, dword ptr [gProgram_state+0x1bbc]
            xor edi, edi
            test eax, eax
            jle L00506b0d
    L00506a66:
            mov ecx, dword ptr [gProgram_state+0x1bc0]
            mov ecx, dword ptr [ecx + edi*4]
            test ecx, ecx
            je L00506aff
            mov eax, dword ptr [ecx + 0x14]
            movsx edx, byte ptr [eax + 1]
            movsx eax, byte ptr [eax + 2]
            lea edx, [edx + edx*4]
            movsx eax, byte ptr [eax + edx*2 + gNon_car_indices]
            add eax, 0x27
            mov edx, eax
            shl edx, 6
            add edx, eax
            mov eax, dword ptr [gProgram_state+0x5ec8]
            lea eax, [eax + edx*4]
            test eax, eax
            je L00506aff
            mov edx, dword ptr [eax + 8]
            cmp dword ptr [edx], 0
            jne L00506aff
            mov dword ptr [edx], ecx
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [ecx + 0x18]
            add eax, 0x3c
            add ecx, 0x34
            mov esi, eax
            sub esi, ecx
            mov ebx, eax
            lea edx, [ecx + 0xc]
            mov ecx, 3
    L00506ac7:
            fld dword ptr [edx - 0xc]
            _emit 0xd9
        _emit 0x03
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00506ada
            fld dword ptr [edx - 0xc]
            jmp L00506adc
    L00506ada:
            _emit 0xd9
        _emit 0x03
    L00506adc:
            fstp dword ptr [edx - 0xc]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [esi + edx]
            fcompp
            fnstsw ax
            test ah, 1
            je L00506af1
            _emit 0xd9
        _emit 0x02
            jmp L00506af4
    L00506af1:
            fld dword ptr [esi + edx]
    L00506af4:
            _emit 0xd9
        _emit 0x1a
            add ebx, 4
            add edx, 4
            dec ecx
            jne L00506ac7
    L00506aff:
            mov eax, dword ptr [gProgram_state+0x1bbc]
            inc edi
            cmp edi, eax
            jl L00506a66
    L00506b0d:
            mov esi, dword ptr [esp + 0x18]
            mov ecx, esi
            call GetSmokeShadeTables
            mov ecx, esi
            call GetAnInt
            mov ebp, dword ptr [esp + 0xabc]
            xor edi, edi
            test eax, eax
            mov dword ptr [ebp + 0x94], eax
            jle L00506b63
            lea esi, [ebp + 0xa0]
    L00506b38:
            mov ebx, dword ptr [esp + 0x18]
            lea ecx, [esi + 4]
            push ecx
            push esi
            lea edx, [esi - 4]
            mov ecx, ebx
            call GetThreeScalars
            mov ecx, ebx
            call GetAFloat
            fstp dword ptr [esi + 8]
            mov eax, dword ptr [ebp + 0x94]
            inc edi
            add esi, 0x10
            cmp edi, eax
            jl L00506b38
    L00506b63:
            mov esi, dword ptr [esp + 0x18]
            mov ecx, esi
            call LoadInKevStuff
            mov ecx, esi
            call GetAFloat
            fstp dword ptr [gYon_multiplier]
            lea edx, [esp + 0x98]
            mov ecx, esi
            call GetAString
            mov esi, dword ptr [esp + 0x5c]
            lea ecx, [esp + 0x98]
            mov edx, esi
            call DRStricmp
            test eax, eax
            je L00506baa
            push esi
            push 0x73
            call FatalError
            add esp, 8
    L00506baa:
            mov ecx, dword ptr [esp + 0x18]
            call PFfclose
            mov esi, dword ptr [gMaterial_exceptions]
            test esi, esi
            je L00506bda
    L00506bbd:
            mov edx, dword ptr [esi + 4]
            mov edi, dword ptr [esi]
            push edx
            call BrMemFree
            add esp, 4
            push esi
            call BrMemFree
            add esp, 4
            mov esi, edi
            test edi, edi
            jne L00506bbd
    L00506bda:
            mov edx, offset gMatchFloat_00660ec0
            xor ecx, ecx
            mov dword ptr [gMaterial_exceptions], 0
            call PrintMemoryDump
            lea ecx, [esp + 0x8b8]
            call LoadStaticLightingForRace
            mov ecx, dword ptr [esp + 0x70]
            call ClosePackFileAndSetTiffLoading
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xaa8
            ret 4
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
