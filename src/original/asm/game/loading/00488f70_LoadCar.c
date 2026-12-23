/* Original assembly of LoadCar. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00488f70
void C2_NAKED C2_HOOK_FASTCALL LoadCar(const char* pCar_name, tDriver pDriver, tCar_spec* pCar_spec, int pOwner, const char* pDriver_name, tBrender_storage* pStorage_space) {
    __asm {
            sub esp, 0x968
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x974]
            push esi
            mov dword ptr [esp + 0x18], ecx
            push edi
            mov ecx, 0x659
            xor eax, eax
            mov edi, ebp
            mov ebx, edx
            rep stosd
            mov eax, dword ptr [gStorage_for_callbacks]
            cmp ebx, 8
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x68], eax
            mov dword ptr [gCurrent_car_spec], ebp
            jne L00488fce
            mov edi, dword ptr [esp + 0x1c]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gProgram_state+0x1a5e
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00488fce:
            mov eax, dword ptr [gMatchString_00657d04]
            mov cl, byte ptr [gMatchData_00657d08]
            mov edi, dword ptr [esp + 0x1c]
            mov byte ptr [gCurrent_load_directory+0x4], cl
            mov dword ptr [gCurrent_load_directory], eax
            or ecx, 0xffffffff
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
            lea edx, [esp + 0x878]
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
            lea edx, [esp + 0x778]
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
            lea ecx, [esp + 0x878]
            push ecx
            lea ecx, [esp + 0x278]
            call PathCat
            lea edx, [esp + 0x778]
            lea ecx, [esp + 0x274]
            push edx
            lea edx, [esp + 0x278]
            call PathCat
            lea ecx, [esp + 0x274]
            call OpenPackFileAndSetTiffLoading
            mov dword ptr [esp + 0x4c], eax
            mov eax, dword ptr [esp + 0x980]
            mov dword ptr [ebp + 0x18c4], 0
            mov dword ptr [ebp + 0xc], ebx
            cmp ebx, 8
            mov dword ptr [ebp], eax
            jne L004890e1
            mov dword ptr [gFunk_groove_flags], 1
            xor edx, edx
            jmp L0048911d
    L004890e1:
            or edx, 0xffffffff
            mov ecx, 1
            mov dword ptr [gGroove_funk_offset], edx
            mov eax, offset gFunk_groove_flags+0x4
    L004890f4:
            cmp dword ptr [eax], 0
            je L00489106
            add eax, 4
            inc ecx
            cmp eax, offset gMatchData_007635b8
            jl L004890f4
            jmp L00489123
    L00489106:
            lea edx, [ecx + ecx*8]
            mov dword ptr [ebp + 0x1ac], ecx
            mov dword ptr [ecx*4 + gFunk_groove_flags], 1
            shl edx, 2
    L0048911d:
            mov dword ptr [gGroove_funk_offset], edx
    L00489123:
            test edx, edx
            jge L00489131
            push 0x71
            call FatalError
            add esp, 4
    L00489131:
            mov edi, dword ptr [esp + 0x1c]
            mov esi, offset gMatchString_00657cf8
            mov eax, edi
    L0048913c:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00489164
            test cl, cl
            je L00489160
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00489164
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0048913c
    L00489160:
            xor eax, eax
            jmp L00489169
    L00489164:
            sbb eax, eax
            sbb eax, -1
    L00489169:
            test eax, eax
            je L00489175
            fld dword ptr [gMatchData_0058a250]
            jmp L0048917b
    L00489175:
            fld dword ptr [gMatchFloat_0058a268]
    L0048917b:
            fstp dword ptr [ebp + 0x170c]
            push edi
            lea edx, [esp + 0x278]
            lea ecx, [esp + 0x178]
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x174]
            call DRfopen
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jne L004891b8
            push 0x19
            call FatalError
            add esp, 4
    L004891b8:
            lea edi, [esp + 0x274]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x174]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [gGraf_spec_index]
            and ecx, 3
            rep movsb
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esp + 0x174]
            mov eax, dword ptr [edx*4 + gGraf_specs+0x1c]
            lea edx, [esp + 0x174]
            push eax
            call PathCat
            lea edx, [esp + 0x174]
            mov ecx, dword ptr [esp + 0x1c]
            push ecx
            lea ecx, [esp + 0x178]
            call PathCat
            call AllowOpenToFail
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x174]
            call DRfopen
            mov ebx, eax
            mov dword ptr [esp + 0x3c], ebx
            call DoNotAllowOpenToFail
            test ebx, ebx
            jne L004892bf
            push offset gMatchString_00657d04
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x178]
            call PathCat
            mov eax, dword ptr [gGraf_spec_index]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            lea edx, [esp + 0x174]
            mov ecx, dword ptr [eax*4 + gGraf_specs+0x1c]
            push ecx
            lea ecx, [esp + 0x178]
            call PathCat
            lea edx, [esp + 0x174]
            lea ecx, [esp + 0x174]
            push offset gBasic_car_name
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x174]
            call DRfopen
            mov ebx, eax
            test ebx, ebx
            mov dword ptr [esp + 0x3c], ebx
            jne L004892bf
            push 0x68
            call FatalError
            add esp, 4
    L004892bf:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov edi, 0x594d9c
            mov esi, eax
    L004892e5:
            mov cl, byte ptr [esi]
            mov dl, byte ptr [edi]
            mov al, cl
            cmp cl, dl
            jne L0048930d
            test al, al
            je L00489309
            mov dl, byte ptr [esi + 1]
            mov cl, byte ptr [edi + 1]
            mov al, dl
            cmp dl, cl
            jne L0048930d
            add esi, 2
            add edi, 2
            test al, al
            jne L004892e5
    L00489309:
            xor eax, eax
            jmp L00489312
    L0048930d:
            sbb eax, eax
            sbb eax, -1
    L00489312:
            test eax, eax
            jne L00489346
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x40]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            mov ecx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea edx, [esp + 0x74]
            call GetAString
            jmp L0048934e
    L00489346:
            mov dword ptr [esp + 0x40], 0
    L0048934e:
            mov edi, offset gMatchString_00657cf4
            lea esi, [esp + 0x74]
    L00489357:
            mov dl, byte ptr [esi]
            mov cl, byte ptr [edi]
            mov al, dl
            cmp dl, cl
            jne L0048937f
            test al, al
            je L0048937b
            mov cl, byte ptr [esi + 1]
            mov dl, byte ptr [edi + 1]
            mov al, cl
            cmp cl, dl
            jne L0048937f
            add esi, 2
            add edi, 2
            test al, al
            jne L00489357
    L0048937b:
            xor eax, eax
            jmp L00489384
    L0048937f:
            sbb eax, eax
            sbb eax, -1
    L00489384:
            test eax, eax
            jne L00489390
            mov dword ptr [ebp + 0x18c4], eax
            jmp L004893d4
    L00489390:
            mov edi, offset gMatchString_00657cec
            lea esi, [esp + 0x74]
    L00489399:
            mov dl, byte ptr [esi]
            mov cl, byte ptr [edi]
            mov al, dl
            cmp dl, cl
            jne L004893c1
            test al, al
            je L004893bd
            mov cl, byte ptr [esi + 1]
            mov dl, byte ptr [edi + 1]
            mov al, cl
            cmp cl, dl
            jne L004893c1
            add esi, 2
            add edi, 2
            test al, al
            jne L00489399
    L004893bd:
            xor eax, eax
            jmp L004893c6
    L004893c1:
            sbb eax, eax
            sbb eax, -1
    L004893c6:
            test eax, eax
            jne L004893e1
            mov dword ptr [ebp + 0x18c4], 1
    L004893d4:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            call GetAString
    L004893e1:
            lea edi, [esp + 0x74]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0xcc]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov edx, dword ptr [esp + 0x1c]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            je L00489428
            mov ecx, dword ptr [esp + 0x1c]
            push ecx
            push 0x73
            call FatalError
            add esp, 8
    L00489428:
            mov esi, dword ptr [esp + 0x984]
            cmp byte ptr [esi], 0
            je L0048944a
            lea edi, [ebp + 0xec]
            mov ecx, 8
            rep movsd
            mov byte ptr [ebp + 0x10b], 0
            jmp L00489458
    L0048944a:
            mov byte ptr [ebp + 0xec], 0x58
            mov byte ptr [ebp + 0xed], 0
    L00489458:
            xor eax, eax
            lea ecx, [ebp + 0x18b4]
            mov dword ptr [ebp + 0x1c8], eax
            mov dword ptr [ebp + 0x1cc], eax
            mov dword ptr [ebp + 0x1d4], eax
            mov dword ptr [ebp + 0x13e4], eax
            mov dword ptr [ebp + 0x13e8], eax
            mov dword ptr [ebp + 4], eax
            mov dword ptr [ebp + 0x1d0], 1
    L0048948b:
            mov edx, dword ptr [eax + gCurrent_APO_levels]
            add eax, 4
            mov dword ptr [ecx - 0xc], edx
            mov edx, dword ptr [eax + gCamera_to_world+0x2c]
            mov dword ptr [ecx], edx
            add ecx, 4
            cmp eax, 0xc
            jl L0048948b
            mov edi, dword ptr [esp + 0x10]
            mov ecx, edi
            call GetAFloat
            fstp dword ptr [ebp + 0x18d0]
            lea edx, [esp + 0x74]
            mov ecx, edi
            call GetALineAndDontArgue
            cmp dword ptr [esp + 0x18], 8
            jne L00489f55
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            jl L004894db
            call PackFileRevertTiffLoading
    L004894db:
            lea esi, [ebp + 0x1dc]
            mov edi, 3
    L004894e6:
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea edx, [esp + 0x74]
            mov ecx, ebx
            mov dword ptr [esi - 0xa4], 0
            call GetALineAndDontArgue
            lea ecx, [esp + 0x74]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esi + 0xc]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [esi + 0x18]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esi + 0x24]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            call PossibleService
            add esi, 4
            dec edi
            jne L004894e6
            push ebp
            xor edx, edx
            mov ecx, ebx
            call LoadSpeedo
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            call PossibleService
            xor edx, edx
            mov ecx, ebx
            push ebp
            call LoadTacho
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            call PossibleService
            lea edx, [esp + 0x474]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x474]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x2dc]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x2e4]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            lea edx, [esp + 0x74]
            mov ecx, ebx
            mov dword ptr [ebp + 0x1a8], eax
            call GetALineAndDontArgue
            call PossibleService
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea esi, [ebp + 0x360]
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            xor edi, edi
            test eax, eax
            jle L0048977c
            lea esi, [ebp + 0x30c]
    L004896ab:
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea ecx, [esp + 0x74]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            lea edx, [esi - 0x1c]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            mov dword ptr [esi - 0x1a0], eax
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [esi + 0x1c]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esi + 0x38]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            call PossibleService
            mov eax, dword ptr [ebp + 0x360]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L004896ab
    L0048977c:
            mov esi, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            mov ecx, esi
            mov dword ptr [ebp + 0x2ec], 0x1f40
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x47c]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x480]
            push edx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x484]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x498]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x49c]
            push edx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x488]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x48c]
            push edx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x490]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x494]
            push edx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x20c]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x210]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x214]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x218]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x21c]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x220]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x224]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x228]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetALineAndDontArgue
            call PossibleService
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            mov dword ptr [ebp + 0x144], eax
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            mov dword ptr [ebp + 0x148], eax
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            mov dword ptr [ebp + 0x14c], eax
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            mov dword ptr [ebp + 0x150], eax
            call PossibleService
            xor esi, esi
    L00489abe:
            cmp esi, 2
            je L00489baa
            mov ecx, dword ptr [esp + 0x3c]
            lea edx, [esp + 0x74]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x74]
            push 0x58f41c
            push ecx
            call strtok
            lea edx, [esi + esi*4]
            add esp, 8
            lea ecx, [esi + edx*2]
            lea edi, [ebp + ecx*4]
            lea edx, [edi + 0x4d8]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [edi + 0x4dc]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            lea ebx, [edi + 0x4ec]
            mov dword ptr [esp + 0x20], 5
    L00489b37:
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0x64]
            push edx
            push 0x65718c
            push eax
            call sscanf
            fld dword ptr [esp + 0x70]
            fdivr qword ptr [gMatchDouble_0058a270]
            add esp, 0xc
            fmul qword ptr [gMatchDouble_0058a278]
            call _ftol
            mov dword ptr [ebx], eax
            mov eax, dword ptr [esp + 0x20]
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x20], eax
            jne L00489b37
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            test eax, eax
            mov dword ptr [edi + 0x500], eax
            jne L00489bb4
            push 0x1b
            call FatalError
            add esp, 4
            jmp L00489bb4
    L00489baa:
            mov dword ptr [ebp + 0x558], 0
    L00489bb4:
            lea eax, [esi + esi*4]
            lea ecx, [esi + eax*2]
            mov dword ptr [ebp + ecx*4 + 0x4e0], 0
            call PossibleService
            inc esi
            cmp esi, 0xc
            jl L00489abe
            mov esi, dword ptr [esp + 0x3c]
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x368]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x36c]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [ebp + 0x370]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [ebp + 0x374]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            mov ecx, eax
            call LoadPixelmap
            mov ecx, esi
            mov dword ptr [ebp + 0x168], eax
            lea ebx, [ebp + 0x378]
            call GetAnInt
            mov dword ptr [ebx], eax
            lea eax, [ebp + 0x3c0]
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x14], 2
    L00489cb3:
            mov eax, dword ptr [ebx]
            xor edi, edi
            test eax, eax
            jle L00489cde
            mov esi, dword ptr [esp + 0x20]
    L00489cbf:
            lea ecx, [esi + 0x20]
            lea edx, [esi - 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x40]
            push esi
            push edx
            lea edx, [esi - 0x40]
            call GetFourInts
            mov eax, dword ptr [ebx]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L00489cbf
    L00489cde:
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x14]
            add ebx, 4
            add ecx, 0x10
            dec eax
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x14], eax
            jne L00489cb3
            mov eax, dword ptr [gGraf_spec_index]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esp + 0x174]
            mov eax, dword ptr [edx*4 + gGraf_specs+0x1c]
            mov edx, offset gApplication_path
            push eax
            call PathCat
            lea edx, [esp + 0x174]
            lea ecx, [esp + 0x174]
            push offset gMatchString_00657ce0
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x174]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L00489d54
            push 0x66
            call FatalError
            add esp, 4
    L00489d54:
            call PossibleService
            xor edx, edx
            mov ecx, esi
            push ebp
            call LoadHeadups
            mov edx, 1
            mov ecx, esi
            push ebp
            call LoadHeadups
            call PossibleService
            mov ecx, esi
            call PFfclose
            mov eax, dword ptr [gCurrent_graf_data]
            mov ecx, offset gProgram_state+0x294
    L00489d86:
            mov edx, dword ptr [eax + 0x104]
            mov edi, dword ptr [ecx - 0xc]
            sub edi, edx
            mov dword ptr [ecx - 0xc], edi
            mov edx, dword ptr [eax + 0x108]
            mov esi, dword ptr [ecx]
            add ecx, 4
            sub esi, edx
            mov dword ptr [ecx - 4], esi
            mov edx, dword ptr [eax + 0x104]
            mov ebx, dword ptr [ecx + 8]
            sub ebx, edx
            mov dword ptr [ecx + 8], ebx
            mov edx, dword ptr [eax + 0x108]
            mov edi, dword ptr [ecx + 0x14]
            sub edi, edx
            cmp ecx, offset gProgram_state+0x2a0
            mov dword ptr [ecx + 0x14], edi
            jl L00489d86
            mov ecx, dword ptr [eax + 0x104]
            mov edi, dword ptr [gProgram_state+0x2b8]
            mov esi, dword ptr [gProgram_state+0x2bc]
            sub edi, ecx
            mov dword ptr [gProgram_state+0x2b8], edi
            mov edx, dword ptr [eax + 0x108]
            sub esi, edx
            mov edx, dword ptr [gProgram_state+0x2c0]
            mov ebx, dword ptr [gProgram_state+0x2c4]
            mov dword ptr [gProgram_state+0x2bc], esi
            mov ecx, dword ptr [eax + 0x104]
            mov edi, dword ptr [gProgram_state+0x2ec]
            sub edx, ecx
            mov esi, dword ptr [gProgram_state+0x2f4]
            mov dword ptr [gProgram_state+0x2c0], edx
            mov edx, dword ptr [eax + 0x108]
            sub ebx, edx
            mov dword ptr [gProgram_state+0x2c4], ebx
            mov ecx, dword ptr [eax + 0x104]
            sub edi, ecx
            mov ebx, dword ptr [gProgram_state+0x34c]
            mov dword ptr [gProgram_state+0x2ec], edi
            mov edx, dword ptr [eax + 0x108]
            sub esi, edx
            mov edx, dword ptr [gProgram_state+0x344]
            mov dword ptr [gProgram_state+0x2f4], esi
            mov ecx, dword ptr [eax + 0x104]
            sub edx, ecx
            mov edi, dword ptr [gProgram_state+0x2dc]
            mov dword ptr [gProgram_state+0x344], edx
            mov edx, dword ptr [eax + 0x108]
            sub ebx, edx
            mov esi, dword ptr [gProgram_state+0x2e4]
            mov dword ptr [gProgram_state+0x34c], ebx
            mov ecx, dword ptr [eax + 0x104]
            sub edi, ecx
            mov dword ptr [gProgram_state+0x2dc], edi
            mov edx, dword ptr [eax + 0x108]
            sub esi, edx
            mov edx, dword ptr [gProgram_state+0x334]
            mov dword ptr [gProgram_state+0x2e4], esi
            mov ecx, dword ptr [eax + 0x104]
            sub edx, ecx
            mov ecx, dword ptr [gProgram_state+0x33c]
            mov dword ptr [gProgram_state+0x334], edx
            mov edx, dword ptr [eax + 0x108]
            sub ecx, edx
            mov dword ptr [gProgram_state+0x33c], ecx
            mov ecx, offset gProgram_state+0x3b8
    L00489ebd:
            mov edx, dword ptr [eax + 0x104]
            mov edi, dword ptr [ecx - 0x1c]
            sub edi, edx
            mov dword ptr [ecx - 0x1c], edi
            mov edx, dword ptr [eax + 0x108]
            mov esi, dword ptr [ecx]
            add ecx, 4
            sub esi, edx
            mov dword ptr [ecx - 4], esi
            mov edx, dword ptr [eax + 0x104]
            mov ebx, dword ptr [ecx + 0x18]
            sub ebx, edx
            mov dword ptr [ecx + 0x18], ebx
            mov edx, dword ptr [eax + 0x108]
            mov edi, dword ptr [ecx + 0x34]
            sub edi, edx
            cmp ecx, offset gProgram_state+0x3d4
            mov dword ptr [ecx + 0x34], edi
            jl L00489ebd
            mov ecx, offset gProgram_state+0x588
    L00489f04:
            mov edx, dword ptr [eax + 0x104]
            mov ebx, dword ptr [ecx - 4]
            sub ebx, edx
            mov dword ptr [ecx - 4], ebx
            mov edx, dword ptr [eax + 0x108]
            mov edi, dword ptr [ecx]
            add ecx, 0x2c
            sub edi, edx
            cmp ecx, offset gProgram_state+0x798
            mov dword ptr [ecx - 0x2c], edi
            jl L00489f04
            call AdjustRenderScreenSize
            call PossibleService
            call ReinitialiseRearviewCamera
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            call GetALineAndDontArgue
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            jl L00489faf
            call PackFileRerevertTiffLoading
            jmp L00489faf
    L00489f55:
            lea edx, [esp + 0x74]
            mov ecx, edi
            call GetALineAndDontArgue
            mov ecx, edi
            call PFfeof
            test eax, eax
            jne L00489fa5
            mov esi, offset gMatchFloat_00657cc8
            lea eax, [esp + 0x74]
    L00489f74:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00489f9c
            test cl, cl
            je L00489f98
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00489f9c
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00489f74
    L00489f98:
            xor eax, eax
            jmp L00489fa1
    L00489f9c:
            sbb eax, eax
            sbb eax, -1
    L00489fa1:
            test eax, eax
            jne L00489f55
    L00489fa5:
            mov dword ptr [ebp + 0x2ec], 0x1f40
    L00489faf:
            call PossibleService
            mov esi, dword ptr [esp + 0x10]
            lea eax, [ebp + 0x478]
            lea ecx, [ebp + 0x474]
            push eax
            push ecx
            lea edx, [ebp + 0x470]
            mov ecx, esi
            call GetThreeInts
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetAString
            mov esi, offset gMatchString_00657cbc
            lea eax, [esp + 0x74]
    L00489fe7:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0048a00f
            test cl, cl
            je L0048a00b
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0048a00f
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00489fe7
    L0048a00b:
            xor eax, eax
            jmp L0048a014
    L0048a00f:
            sbb eax, eax
            sbb eax, -1
    L0048a014:
            mov ebx, dword ptr [esp + 0x10]
            xor ecx, ecx
            test eax, eax
            sete cl
            mov dword ptr [ebp + 0x1c8], ecx
            push 0
            mov edx, ebp
            mov ecx, ebx
            call GetDamageProgram
            mov edx, ebp
            mov ecx, ebx
            push 1
            call GetDamageProgram
            mov edx, ebp
            mov ecx, ebx
            push 2
            call GetDamageProgram
            mov edx, ebp
            mov ecx, ebx
            push 3
            call GetDamageProgram
            mov edx, ebp
            mov ecx, ebx
            push 4
            call GetDamageProgram
            mov edx, ebp
            mov ecx, ebx
            push 5
            call GetDamageProgram
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0x10c]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 0x58f41c
            shr ecx, 2
            rep movsd
            mov ecx, eax
            push 0
            and ecx, 3
            rep movsb
            call strtok
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0x11a]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 0x58f41c
            shr ecx, 2
            rep movsd
            mov ecx, eax
            push 0
            and ecx, 3
            rep movsb
            call strtok
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            lea edx, [ebp + 0x128]
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x274]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov esi, dword ptr [esp + 0x988]
            mov dword ptr [ebp + 0x1a4], 0
            mov ecx, esi
            call LoadAllImagesInDirectory
            lea edx, [esp + 0x274]
            mov ecx, esi
            call LoadAllShadeTablesInDirectory
            lea edx, [esp + 0x274]
            mov ecx, esi
            push ebp
            call LoadCarMaterials
            mov ecx, dword ptr [esi + 4]
            lea edx, [esp + 0x74]
            mov dword ptr [esp + 0x20], ecx
            mov ecx, ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea ebx, [ebp + 0xe14]
            push ebx
            push 0x58f418
            push eax
            call sscanf
            mov ecx, dword ptr [ebx]
            add esp, 0xc
            inc ecx
            mov eax, ecx
            mov dword ptr [ebx], ecx
            cmp eax, 2
            jle L0048a19c
            mov ecx, offset gMatchFloat_00657ca0
            call PDFatalError
    L0048a19c:
            mov dword ptr [ebp + 0xe1c], 0
            mov eax, dword ptr [ebx]
            mov esi, 1
            cmp eax, esi
            jle L0048a1cc
            lea edi, [ebp + 0xe20]
    L0048a1b7:
            mov ecx, dword ptr [esp + 0x10]
            call GetAScalar
            _emit 0xd9
        _emit 0x1f
            mov eax, dword ptr [ebx]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L0048a1b7
    L0048a1cc:
            mov edi, dword ptr [esp + 0x988]
            lea edx, [esp + 0x274]
            mov ecx, edi
            call LoadAllModelsInDirectory
            mov eax, dword ptr [esp + 0x40]
            test eax, eax
            jle L0048a296
            call PossibleService
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea edx, [esp + 0x274]
            lea ecx, [esp + 0x174]
            push eax
            call PathCat
            lea esi, [ebp + 0x18d4]
            lea edx, [esp + 0x174]
            push esi
            push edi
            lea ecx, [esp + 0x57c]
            call LoadCarCrush
            test eax, eax
            je L0048a296
            mov ecx, dword ptr [esp + 0x1c]
            lea edx, [esp + 0x274]
            push ecx
            lea ecx, [esp + 0x178]
            call PathCat
            lea edi, [esp + 0x174]
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, dword ptr [gMatchString_00657c9c]
            repne scasb
            mov eax, dword ptr [esp + 0x988]
            push esi
            not ecx
            dec ecx
            push eax
            mov dword ptr [esp + ecx + 0x179], edx
            lea edx, [esp + 0x17c]
            lea ecx, [esp + 0x57c]
            call LoadCarCrush
    L0048a296:
            push 0
            push 0
            call BrActorAllocate
            add esp, 8
            mov dword ptr [ebp + 0x10], eax
            mov ecx, dword ptr [gNon_track_actor]
            push eax
            push ecx
            call BrActorAdd
            mov eax, dword ptr [esp + 0x20]
            add esp, 8
            cmp eax, 8
            jne L0048a2c7
            mov edx, dword ptr [ebp + 0x10]
            mov dword ptr [gPlayer_car_master_actor], edx
    L0048a2c7:
            lea eax, [esp + 0x778]
            lea edx, [esp + 0x274]
            push eax
            lea ecx, [esp + 0x67c]
            call PathCat
            mov edi, 0x594e9c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x678]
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
            lea eax, [esp + 0x678]
            and ecx, 3
            push eax
            rep movsb
            call BrActorLoad
            add esp, 4
            mov dword ptr [ebp + 0xe0c], eax
            test eax, eax
            jne L0048a337
            push 0x47
            call FatalError
            add esp, 4
    L0048a337:
            mov ecx, dword ptr [ebp + 0xe0c]
            mov edx, dword ptr [ebp + 0x10]
            push ecx
            push edx
            call BrActorAdd
            mov ecx, dword ptr [ebp + 0xe0c]
            add esp, 8
            mov edx, offset LinkCrushData
            push 0
            call DRActorEnumRecurse
            mov ebx, dword ptr [ebx]
            mov ecx, dword ptr [ebp + 0xe0c]
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x34], ebx
            mov ebx, dword ptr [esp + 0x988]
            lea esi, [eax*4]
            mov edx, dword ptr [ebx + 0x2c]
            add edx, esi
            mov dword ptr [esp + 0x2c], edx
            mov edx, dword ptr [ebx + 4]
            sub edx, eax
            lea eax, [esp + 0x2c]
            mov dword ptr [esp + 0x30], edx
            push eax
            mov edx, offset LinkCrushModel
            call DRActorEnumRecurse
            mov edi, dword ptr [ebx + 4]
            xor edx, edx
            mov eax, dword ptr [esp + 0x20]
            sub edi, eax
            mov eax, dword ptr [ebx + 0x2c]
            add eax, esi
            test edi, edi
            mov dword ptr [esp + 0x24], eax
            jle L0048a409
            mov dword ptr [esp + 0x14], eax
    L0048a3b7:
            mov ecx, dword ptr [eax]
            mov esi, offset gMatchString_00657c94
            mov eax, dword ptr [ecx + 4]
    L0048a3c1:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L0048a3e5
            test cl, cl
            je L0048a3e1
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L0048a3e5
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0048a3c1
    L0048a3e1:
            xor eax, eax
            jmp L0048a3ea
    L0048a3e5:
            sbb eax, eax
            sbb eax, -1
    L0048a3ea:
            test eax, eax
            je L0048b54d
            mov eax, dword ptr [esp + 0x14]
            inc edx
            add eax, 4
            cmp edx, edi
            mov dword ptr [esp + 0x14], eax
            jl L0048a3b7
            mov ebx, dword ptr [esp + 0x988]
    L0048a409:
            xor eax, eax
    L0048a40b:
            push 0
            push 1
            mov dword ptr [ebp + 0xe28], eax
            call BrActorAllocate
            mov dword ptr [ebp + 0xe10], eax
            mov ecx, dword ptr [ebp + 0xe0c]
            add esp, 8
            mov ecx, dword ptr [ecx + 0x60]
            test ecx, ecx
            je L0048a43b
            mov ecx, dword ptr [ecx]
            test ecx, ecx
            je L0048a43b
            mov dword ptr [eax + 0x18], ecx
            jmp L0048a445
    L0048a43b:
            mov ecx, offset gMatchFloat_00657c78
            call PDFatalError
    L0048a445:
            mov edx, dword ptr [ebp + 0xe0c]
            mov eax, dword ptr [ebp + 0xe10]
            add edx, 0x2c
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            mov eax, dword ptr [esp + 0x48]
            add esp, 8
            test eax, eax
            jle L0048a47b
            mov ecx, dword ptr [ebp + 0xe0c]
            lea edx, [esp + 0x574]
            call LinkCarCrushDatas
    L0048a47b:
            mov ecx, dword ptr [ebp + 0xe0c]
            push ebp
            mov edx, offset AllocateUserDetailLevel
            call DRActorEnumRecurse
            call PossibleService
            mov esi, dword ptr [esp + 0x20]
            mov eax, dword ptr [ebx + 4]
            cmp esi, eax
            jge L0048a4f2
            mov edi, dword ptr [esp + 0x980]
    L0048a4a3:
            mov ecx, dword ptr [ebx + 0x2c]
            mov eax, dword ptr [ecx + esi*4]
            test eax, eax
            je L0048a4ea
            cmp word ptr [eax + 0x12], 0
            je L0048a4ea
            cmp edi, 0x62
            je L0048a4c9
            mov ecx, dword ptr [gAusterity_mode]
            test ecx, ecx
            jne L0048a4c9
            or byte ptr [eax + 0x20], 0x83
            jmp L0048a4dc
    L0048a4c9:
            mov cx, word ptr [eax + 0x20]
            test cl, 0x80
            je L0048a4ea
            and ecx, 0xff7d
            mov word ptr [eax + 0x20], cx
    L0048a4dc:
            push 0x7fff
            push eax
            call BrModelUpdate
            add esp, 8
    L0048a4ea:
            mov eax, dword ptr [ebx + 4]
            inc esi
            cmp esi, eax
            jl L0048a4a3
    L0048a4f2:
            mov esi, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetAString
            cmp dword ptr [esp + 0x40], 2
            jl L0048a50f
            mov ecx, esi
            call GetAnInt
    L0048a50f:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea edi, [ebp + 0x404]
            push edi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [edi]
            add esp, 0xc
            xor ebx, ebx
            test eax, eax
            jle L0048a599
            lea esi, [ebp + 0x408]
    L0048a551:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            call GetALineAndDontArgue
            lea eax, [esp + 0x74]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            test eax, eax
            jl L0048a58f
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [esi], ecx
    L0048a58f:
            mov eax, dword ptr [edi]
            inc ebx
            add esi, 4
            cmp ebx, eax
            jl L0048a551
    L0048a599:
            mov ebx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea esi, [ebp + 0x420]
            mov edi, 4
    L0048a5c5:
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            test eax, eax
            jl L0048a5e4
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [esi], ecx
    L0048a5e4:
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            add esi, 4
            dec edi
            jne L0048a5c5
            call PossibleService
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea esi, [ebp + 0x430]
            mov edi, 4
    L0048a626:
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            test eax, eax
            jl L0048a645
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [esi], ecx
    L0048a645:
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            add esi, 4
            dec edi
            jne L0048a626
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea esi, [ebp + 0x440]
            mov edi, 2
    L0048a682:
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            test eax, eax
            jl L0048a6a1
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [esi], ecx
    L0048a6a1:
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            add esi, 4
            dec edi
            jne L0048a682
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea esi, [ebp + 0x448]
            mov edi, 2
    L0048a6de:
            push esi
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esi]
            add esp, 0xc
            test eax, eax
            jl L0048a6fd
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [esi], ecx
    L0048a6fd:
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            add esi, 4
            dec edi
            jne L0048a6de
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [ebp + 0x45c]
            lea edi, [ebp + 0x458]
            lea ebx, [ebp + 0x454]
            lea esi, [ebp + 0x450]
            push eax
            push edi
            push ebx
            mov edx, esi
            call GetFourInts
            mov eax, dword ptr [esi]
            test eax, eax
            jl L0048a748
            mov edx, dword ptr [gGroove_funk_offset]
            add edx, eax
            mov dword ptr [esi], edx
    L0048a748:
            mov eax, dword ptr [ebx]
            test eax, eax
            jl L0048a758
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [ebx], ecx
    L0048a758:
            mov eax, dword ptr [edi]
            test eax, eax
            jl L0048a768
            mov edx, dword ptr [gGroove_funk_offset]
            add edx, eax
            mov dword ptr [edi], edx
    L0048a768:
            mov eax, dword ptr [ebp + 0x45c]
            test eax, eax
            jl L0048a780
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [ebp + 0x45c], ecx
    L0048a780:
            call PossibleService
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [ebp + 0x46c]
            lea edi, [ebp + 0x468]
            lea ebx, [ebp + 0x464]
            lea esi, [ebp + 0x460]
            push eax
            push edi
            push ebx
            mov edx, esi
            call GetFourInts
            mov eax, dword ptr [esi]
            test eax, eax
            jl L0048a7bb
            mov edx, dword ptr [gGroove_funk_offset]
            add edx, eax
            mov dword ptr [esi], edx
    L0048a7bb:
            mov eax, dword ptr [ebx]
            test eax, eax
            jl L0048a7cb
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [ebx], ecx
    L0048a7cb:
            mov eax, dword ptr [edi]
            test eax, eax
            jl L0048a7db
            mov edx, dword ptr [gGroove_funk_offset]
            add edx, eax
            mov dword ptr [edi], edx
    L0048a7db:
            mov eax, dword ptr [ebp + 0x46c]
            test eax, eax
            jl L0048a7f3
            mov ecx, dword ptr [gGroove_funk_offset]
            add ecx, eax
            mov dword ptr [ebp + 0x46c], ecx
    L0048a7f3:
            mov esi, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea ecx, [esp + 0x48]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            fld dword ptr [esp + 0x54]
            fadd st(0), st(0)
            add esp, 0xc
            lea edx, [esp + 0x74]
            mov ecx, esi
            fmul qword ptr [gMatchDouble_0058a280]
            fstp dword ptr [ebp + 0x4b8]
            call GetALineAndDontArgue
            lea edx, [esp + 0x74]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea ecx, [esp + 0x48]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            fld dword ptr [esp + 0x54]
            mov edi, dword ptr [esp + 0x24]
            add esp, 0xc
            fadd st(0), st(0)
            xor edx, edx
            cmp edi, 8
            setne dl
            fmul qword ptr [gMatchDouble_0058a280]
            mov dword ptr [ebp + 0x400], edx
            fstp dword ptr [ebp + 0x4bc]
            call PossibleService
            lea edx, [esp + 0x74]
            mov ecx, esi
            call GetALineAndDontArgue
            mov ecx, dword ptr [gGroove_funk_offset]
            mov edx, dword ptr [esp + 0x980]
            lea eax, [esp + 0x574]
            push eax
            push ecx
            mov ecx, esi
            call AddFunkotronics
            call PossibleService
            mov esi, offset gWheel_actor_names
            lea ebx, [ebp + 0x12ec]
    L0048a8ca:
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [ebp + 0x10]
            call DRActorFindRecurse
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            cmp esi, offset gPivot_actor_names
            jl L0048a8ca
            mov esi, offset gPivot_actor_names
            lea ebx, [ebp + 0x1304]
    L0048a8ef:
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [ebp + 0x10]
            call DRActorFindRecurse
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            cmp esi, offset gRaces_file_names
            jl L0048a8ef
            lea eax, [ebp + 0x12ec]
            mov edi, 6
            mov ebx, eax
    L0048a916:
            mov edx, dword ptr [ebx]
            test edx, edx
            je L0048aa36
            mov ecx, dword ptr [edx + 0x18]
            test ecx, ecx
            je L0048aa36
            fld dword ptr [ecx + 0x34]
            fadd dword ptr [ecx + 0x40]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x3c]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a288]
            fxch st(1)
            fadd dword ptr [ecx + 0x44]
            fxch st(2)
            fadd dword ptr [ecx + 0x48]
            fld st(1)
            fcomp dword ptr [gMatchData_0058a250]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a288]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a288]
            fnstsw ax
            fstp dword ptr [esp + 0x34]
            test ah, 0x40
            fxch st(1)
            je L0048a990
            fcom dword ptr [gMatchData_0058a250]
            fnstsw ax
            test ah, 0x40
            je L0048a990
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gMatchData_0058a250]
            fnstsw ax
            test ah, 0x40
            jne L0048aa32
    L0048a990:
            fld st(1)
            fld st(1)
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fadd dword ptr [edx + 0x50]
            fxch st(1)
            fadd dword ptr [edx + 0x54]
            fxch st(2)
            fadd dword ptr [edx + 0x58]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fstp dword ptr [edx + 0x50]
            fxch st(2)
            fstp dword ptr [edx + 0x54]
            fxch st(1)
            fstp dword ptr [edx + 0x58]
            fxch st(2)
            fchs
            fxch st(1)
            fchs
            fxch st(2)
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            cmp word ptr [ecx + 0x10], 0
            mov edx, 0
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            jbe L0048aa25
    L0048a9e2:
            mov esi, dword ptr [ecx + 8]
            mov eax, edx
            and eax, 0xffff
            fld dword ptr [esp + 0x2c]
            lea eax, [eax + eax*4]
            shl eax, 3
            add esi, eax
            inc edx
            _emit 0xd8
        _emit 0x06
            _emit 0xd9
        _emit 0x1e
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [eax + esi + 4]
            lea esi, [eax + esi + 4]
            _emit 0xd9
        _emit 0x1e
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x34]
            fadd dword ptr [eax + esi + 8]
            lea eax, [eax + esi + 8]
            _emit 0xd9
        _emit 0x18
            cmp dx, word ptr [ecx + 0x10]
            jb L0048a9e2
    L0048aa25:
            push 1
            push ecx
            call BrModelUpdate
            add esp, 8
            jmp L0048aa36
    L0048aa32:
            fstp st(0)
            fstp st(0)
    L0048aa36:
            add ebx, 4
            dec edi
            jne L0048a916
            lea edx, [ebp + 0x1304]
            mov esi, 6
            xor edi, edi
    L0048aa4d:
            mov eax, dword ptr [edx]
            cmp eax, edi
            je L0048aa7e
            mov ecx, dword ptr [eax + 8]
            cmp ecx, edi
            je L0048aa7e
            fld dword ptr [ecx + 0x50]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            fld dword ptr [ecx + 0x54]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            fld dword ptr [ecx + 0x58]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov dword ptr [ecx + 0x50], edi
            mov dword ptr [ecx + 0x54], edi
            mov dword ptr [ecx + 0x58], edi
    L0048aa7e:
            add edx, 4
            dec esi
            jne L0048aa4d
            mov ebx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov edx, dword ptr [gGroove_funk_offset]
            mov eax, dword ptr [ebp + 0x10]
            push 1
            push edx
            mov edx, dword ptr [esp + 0x988]
            push eax
            mov ecx, ebx
            call AddGroovidelics
            cmp dword ptr [esp + 0x40], edi
            jne L0048ab11
    L0048aab4:
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
            cmp eax, edi
            mov dword ptr [esp + 0x24], eax
            je L0048ab05
            lea esi, [esp + 0x74]
            mov ecx, offset gMatchFloat_00657c5c
    L0048aad0:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0048aaf4
            test dl, dl
            je L0048aaf0
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0048aaf4
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0048aad0
    L0048aaf0:
            xor ecx, ecx
            jmp L0048aaf9
    L0048aaf4:
            sbb ecx, ecx
            sbb ecx, -1
    L0048aaf9:
            cmp ecx, edi
            jne L0048aab4
            mov eax, dword ptr [esp + 0x24]
            cmp eax, edi
            jne L0048ab1c
    L0048ab05:
            mov ecx, offset gMatchFloat_00657c30
            call PDFatalError
            jmp L0048ab1c
    L0048ab11:
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetALineAndDontArgue
    L0048ab1c:
            call PossibleService
            lea edi, [esp + 0x74]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            add ecx, -2
            lea eax, [esp + ecx + 0x74]
            mov cl, byte ptr [esp + ecx + 0x74]
            cmp cl, 0x20
            jne L0048ab47
    L0048ab3e:
            mov cl, byte ptr [eax - 1]
            dec eax
            cmp cl, 0x20
            je L0048ab3e
    L0048ab47:
            mov ebx, dword ptr [esp + 0x10]
            mov ecx, ebx
            call GetAScalar
            fdivr qword ptr [gMatchDouble_0058a258]
            mov ecx, ebx
            fstp dword ptr [ebp + 0x1258]
            call GetAScalar
            fstp dword ptr [ebp + 0x12ac]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp + 0x12b0]
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov dword ptr [ebp + 0x1364], eax
            call GetAScalar
            fstp dword ptr [esp + 0x54]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x44]
            push 0xf6
            push 0x4d8
            call BrMemAllocate
            mov dword ptr [ebp + 8], eax
            mov dword ptr [eax + 0x23c], ebp
            mov ecx, dword ptr [ebp + 8]
            add esp, 8
            mov byte ptr [ecx + 0x238], 1
            mov edx, dword ptr [ebp + 8]
            mov ecx, ebx
            mov dword ptr [edx + 0x1a0], 0xffff
            mov eax, dword ptr [ebp + 8]
            lea edx, [esp + 0x374]
            mov dword ptr [eax + 0x1a4], 0
            mov esi, dword ptr [ebp + 8]
            mov edi, dword ptr [esi + 0x23c]
            call GetAString
            lea edx, [esp + 0x374]
            mov ecx, ebx
            call GetAString
            lea edx, [esp + 0x374]
            mov ecx, ebx
            call GetAString
            mov ecx, dword ptr [edi + 0x10]
            lea edx, [esp + 0x374]
            mov dword ptr [esi], ecx
            mov ecx, ebx
            call GetAString
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x28]
            push edx
            push eax
            lea edx, [esp + 0x2c]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esi + 0x14], ecx
            mov ecx, ebx
            mov dword ptr [esi + 0x18], edx
            mov dword ptr [esi + 0x1c], eax
            call GetAScalar
            lea ecx, [esp + 0x18]
            lea edx, [esp + 0x14]
            push ecx
            push edx
            fstp dword ptr [esi + 4]
            lea edx, [esp + 0x28]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esi + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esi + 4]
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            mov ecx, ebx
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(3)
            fmulp st(2), st(0)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(2)
            fstp dword ptr [esi + 0x10]
            fxch st(1)
            fstp dword ptr [esi + 0xc]
            fmul dword ptr [esi + 4]
            fmul dword ptr [gMatchFloat_0058a24c]
            fstp dword ptr [esi + 8]
            call GetAScalar
            fstp dword ptr [edi + 0x12a4]
            mov ecx, ebx
            call GetAnInt
            mov esi, eax
            cmp esi, 4
            je L0048acfc
            push 0
            call FatalError
            add esp, 4
    L0048acfc:
            test esi, esi
            jle L0048af1c
            mov dword ptr [esp + 0x24], esi
    L0048ad08:
            mov ecx, ebx
            call GetAnInt
            lea edx, [esp + 0x474]
            mov ecx, ebx
            call GetAString
            lea edx, [esp + 0x474]
            mov ecx, ebx
            call GetAString
            lea eax, [esp + 0x20]
            lea ecx, [esp + 0x18]
            push eax
            push ecx
            lea edx, [esp + 0x1c]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gMatchData_0058a250]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x34], ecx
            fnstsw ax
            test ah, 0x40
            je L0048ae19
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gMatchData_0058a250]
            fnstsw ax
            test ah, 0x40
            je L0048ae19
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchData_0058a250]
            fnstsw ax
            test ah, 0x40
            je L0048ae19
            xor esi, esi
            lea edi, [ebp + 0x12ec]
    L0048ad9f:
            mov eax, dword ptr [edi]
            test eax, eax
            je L0048adb8
            mov edx, dword ptr [eax + 0x14]
            lea ecx, [esp + 0x474]
            call DRStricmp
            test eax, eax
            je L0048adc3
    L0048adb8:
            inc esi
            add edi, 4
            cmp esi, 4
            jl L0048ad9f
            jmp L0048ae19
    L0048adc3:
            mov eax, dword ptr [ebp + esi*4 + 0x12ec]
            fld dword ptr [eax + 0x50]
            fst dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x54]
            fst dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x58]
            mov eax, dword ptr [eax + 0xc]
            fst dword ptr [esp + 0x34]
            test eax, eax
            je L0048ae05
            mov ecx, dword ptr [ebp + 0x10]
    L0048ade9:
            cmp eax, ecx
            je L0048ae0d
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fxch st(1)
            faddp st(4), st(0)
            faddp st(2), st(0)
            fadd dword ptr [eax + 0x58]
            mov eax, dword ptr [eax + 0xc]
            test eax, eax
            jne L0048ade9
            jmp L0048ae0d
    L0048ae05:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L0048ae19
    L0048ae0d:
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x2c]
    L0048ae19:
            mov ecx, ebx
            call GetAnInt
            mov ecx, ebx
            mov esi, eax
            call GetAnInt
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x1c]
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x70]
            mov ecx, ebx
            call GetAScalar
            lea edx, [esp + 0x58]
            mov ecx, ebx
            push edx
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x54]
            call GetPairOfFloats
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x60]
            mov ecx, ebx
            call GetAScalar
            test esi, esi
            je L0048ae8f
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x1c]
            fstp dword ptr [ebp + 0x12c8]
            mov dword ptr [esp + 0x5c], ecx
            mov dword ptr [ebp + 0x1210], eax
            mov ecx, 2
            jmp L0048aebb
    L0048ae8f:
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x58]
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [ebp + 0x1214], edx
            mov edx, dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x38], ecx
            fstp dword ptr [ebp + 0x12cc]
            mov dword ptr [esp + 0x6c], eax
            mov dword ptr [ebp + 0x12a0], edx
            xor ecx, ecx
    L0048aebb:
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchData_0058a250]
            fnstsw ax
            test ah, 0x41
            jne L0048aecd
            inc ecx
    L0048aecd:
            fld dword ptr [esp + 0x2c]
            lea eax, [ecx + 0x183]
            mov edx, dword ptr [esp + 0x30]
            lea ecx, [ecx + ecx*2]
            lea eax, [eax + eax*2]
            fstp dword ptr [ebp + eax*4]
            lea eax, [ebp + ecx*4]
            mov ecx, dword ptr [esp + 0x34]
            mov dword ptr [eax + 0x1228], edx
            mov edx, dword ptr [esp + 0x70]
            mov dword ptr [eax + 0x122c], ecx
            mov eax, dword ptr [esp + 0x50]
            mov dword ptr [ebp + 0x12b4], eax
            mov eax, dword ptr [esp + 0x24]
            dec eax
            mov dword ptr [ebp + 0x11fc], edx
            mov dword ptr [esp + 0x24], eax
            jne L0048ad08
    L0048af1c:
            mov ecx, dword ptr [ebp + 8]
            mov edx, ebx
            mov dword ptr [ecx + 0x64], 0x3ecccccd
            mov ecx, dword ptr [ebp + 8]
            add ecx, 0x20
            call ReadMechanicsShapes
            mov ecx, dword ptr [ebp + 8]
            call UpdateCollisionObject
            fld dword ptr [esp + 0x5c]
            fmul qword ptr [gMatchDouble_0058a240]
            fld dword ptr [esp + 0x6c]
            fmul qword ptr [gMatchDouble_0058a240]
            fxch st(1)
            fptan
            mov ecx, dword ptr [ebp + 8]
            fxch st(2)
            fptan
            fld dword ptr [ebp + 0x1258]
            fmul qword ptr [gMatchDouble_0058a290]
            fld dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [ebp + 0x1258]
            fld dword ptr [ecx + 0x28]
            fsub qword ptr [gMatchDouble_0058a298]
            fld st(0)
            fmul qword ptr [gMatchDouble_0058a2a0]
            fstp dword ptr [ebp + 0x1220]
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x1c], edx
            fld dword ptr [esp + 0x1c]
            fld dword ptr [ebp + 0x12ac]
            fmul dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_0058a2a8]
            fstp dword ptr [ebp + 0x12ac]
            fld dword ptr [ebp + 0x12b0]
            fmul dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_0058a2a8]
            fstp dword ptr [ebp + 0x12b0]
            fld dword ptr [ecx + 0x14]
            fmul dword ptr [gMatchFloat_0058a2ac]
            fstp dword ptr [ebp + 0x58]
            fld dword ptr [ecx + 0x18]
            fmul dword ptr [gMatchFloat_0058a2ac]
            fstp dword ptr [ebp + 0x5c]
            fld dword ptr [ecx + 0x1c]
            fmul dword ptr [gMatchFloat_0058a2ac]
            fstp dword ptr [ebp + 0x60]
            fild dword ptr [ebp + 0x1364]
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a2b0]
            fdiv dword ptr [esp + 0x24]
            fmul dword ptr [gMatchFloat_0058a2b4]
            fstp dword ptr [ebp + 0x1368]
            fxch st(4)
            fmul qword ptr [gMatchDouble_0058a2b8]
            fxch st(5)
            fstp st(0)
            fmul dword ptr [esp + 0x44]
            fxch st(4)
            fst dword ptr [esp + 0x44]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058a2b8]
            fxch st(4)
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [ebp + 0x136c]
            fxch st(1)
            fstp dword ptr [ebp + 0x1298]
            fxch st(2)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp st(1)
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fmul qword ptr [gMatchDouble_0058a240]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            fptan
            lea eax, [ebp + 0x122c]
            mov edx, 4
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a2b8]
            fld dword ptr [ebp + 0x1244]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fld st(1)
            fxch st(4)
            _emit 0xd8
        _emit 0x20
            fld dword ptr [ebp + 0x1244]
            fxch st(2)
            fstp dword ptr [ebp + 0x1294]
            fxch st(4)
            fstp dword ptr [ebp + 0x129c]
            fsub dword ptr [ecx + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fdiv dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [gMatchFloat_0058a2c0]
            _emit 0xd9
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [ebp + 0x1244]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [ebp + 0x1244]
            fxch st(4)
            fstp st(0)
            fstp dword ptr [ebp + 0x1294]
            fxch st(3)
            fsub dword ptr [ecx + 0x1c]
            fxch st(3)
            fdivp st(3), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fsqrt
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x28]
            fstp dword ptr [ebp + 0x1298]
            fsub dword ptr [ecx + 0x1c]
            fdiv dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x18]
            fsqrt
            fmul st(0), st(1)
            fstp dword ptr [ebp + 0x129c]
            fstp st(0)
    L0048b120:
            fld dword ptr [eax - 8]
            fmul qword ptr [gMatchDouble_0058a2a0]
            fstp dword ptr [eax - 8]
            fld dword ptr [eax - 4]
            lea ecx, [eax - 4]
            add eax, 0xc
            fmul qword ptr [gMatchDouble_0058a2a0]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [eax - 0xc]
            fmul qword ptr [gMatchDouble_0058a2a0]
            fstp dword ptr [eax - 0xc]
            mov esi, dword ptr [ebp + 0x1220]
            dec edx
            mov dword ptr [ecx], esi
            jne L0048b120
            mov ecx, ebx
            call GetAnInt
            mov eax, dword ptr [ebp + 8]
            mov ecx, 6
            lea edx, [esp + 0x474]
            lea esi, [eax + 0x24]
            lea edi, [eax + 0x3c]
            rep movsd
            mov ecx, ebx
            call GetAString
            call PossibleService
            mov ecx, ebx
            call GetAnInt
            xor edi, edi
            mov dword ptr [ebp + 0x6c], eax
            test eax, eax
            jle L0048b1d1
            lea esi, [ebp + 0x84]
    L0048b194:
            lea edx, [esp + 0x474]
            mov ecx, ebx
            call GetALineAndDontArgue
            test ebp, ebp
            je L0048b1b3
            mov eax, dword ptr [ebp + 0xc]
            mov edx, 2
            cmp eax, 5
            jg L0048b1b8
    L0048b1b3:
            mov edx, 1
    L0048b1b8:
            lea ecx, [esp + 0x474]
            call GetSimpleMaterial
            mov dword ptr [esi], eax
            mov eax, dword ptr [ebp + 0x6c]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L0048b194
    L0048b1d1:
            mov eax, dword ptr [ebp + 0xe10]
            xor ecx, ecx
            xor edx, edx
            mov esi, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x24], esi
            mov eax, dword ptr [esi + 0x4c]
            mov cx, word ptr [eax + 8]
            test ecx, ecx
            jle L0048b208
            mov eax, dword ptr [eax + 0x18]
            add eax, 0x1e
    L0048b1f7:
            xor edi, edi
            mov di, word ptr [eax]
            add eax, 0x24
            add edx, edi
            dec ecx
            jne L0048b1f7
            mov dword ptr [esp + 0x20], edx
    L0048b208:
            lea eax, [ebp + 0xac]
            mov dword ptr [esp + 0x14], 1
            mov ebx, eax
            mov dword ptr [esp + 0x28], 0xc
            mov dword ptr [esp + 0x1c], ebx
    L0048b224:
            mov ecx, dword ptr [esp + 0x10]
            call GetAnInt
            mov ecx, dword ptr [esp + 0x20]
            mov word ptr [ebx], ax
            and eax, 0xffff
            cmp eax, ecx
            jl L0048b242
            mov word ptr [ebx], 0
    L0048b242:
            xor edi, edi
            cmp word ptr [ebx], di
            je L0048b24d
            mov dword ptr [esp + 0x14], edi
    L0048b24d:
            mov eax, dword ptr [esi + 0x4c]
            xor ecx, ecx
            mov dword ptr [esp + 0x18], edi
            mov cx, word ptr [eax + 8]
            cmp ecx, edi
            jle L0048b2ca
    L0048b25e:
            mov eax, dword ptr [esi + 0x4c]
            lea ebx, [edi + edi*8]
            xor edx, edx
            mov eax, dword ptr [eax + 0x18]
            lea ebx, [eax + ebx*4]
            xor eax, eax
            mov ax, word ptr [ebx + 0x1e]
            test eax, eax
            jle L0048b2c1
            mov esi, dword ptr [esp + 0x1c]
            mov si, word ptr [esi]
            mov word ptr [esp + 0x38], si
            mov esi, dword ptr [ebx + 0x18]
    L0048b285:
            mov bx, word ptr [esp + 0x38]
            cmp word ptr [esi], bx
            je L0048b2a6
            mov ebx, dword ptr [esp + 0x18]
            add esi, 2
            inc ebx
            inc edx
            cmp edx, eax
            mov dword ptr [esp + 0x18], ebx
            jl L0048b285
            mov esi, dword ptr [esp + 0x24]
            jmp L0048b2c1
    L0048b2a6:
            mov edx, dword ptr [esp + 0x1c]
            mov cx, word ptr [esp + 0x18]
            mov esi, dword ptr [esp + 0x24]
            mov word ptr [edx], cx
            xor ecx, ecx
            mov eax, dword ptr [esi + 0x4c]
            mov cx, word ptr [eax + 8]
            mov edi, ecx
    L0048b2c1:
            inc edi
            cmp edi, ecx
            jl L0048b25e
            mov ebx, dword ptr [esp + 0x1c]
    L0048b2ca:
            mov eax, dword ptr [esp + 0x28]
            add ebx, 2
            dec eax
            mov dword ptr [esp + 0x1c], ebx
            mov dword ptr [esp + 0x28], eax
            jne L0048b224
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0048b30c
            mov eax, dword ptr [esp + 0x20]
            lea esi, [ebp + 0xac]
            mov edi, 0xc
            lea ebx, [eax - 1]
    L0048b2fa:
            mov edx, ebx
            xor ecx, ecx
            call IRandomBetween
            mov word ptr [esi], ax
            add esi, 2
            dec edi
            jne L0048b2fa
    L0048b30c:
            mov esi, dword ptr [esp + 0x10]
            mov ecx, esi
            call PFfeof
            test eax, eax
            jne L0048b442
    L0048b31f:
            lea edx, [esp + 0x374]
            mov ecx, esi
            call GetAString
            mov edx, 0x657b40
            lea ecx, [esp + 0x374]
            call DRStricmp
            test eax, eax
            je L0048b442
            mov edx, offset gMatchFloat_00657c1c
            lea ecx, [esp + 0x374]
            call DRStricmp
            test eax, eax
            jne L0048b37a
            lea edx, [ebp + 0x18d8]
            mov ecx, esi
            call GetAVector3
            lea edx, [ebp + 0x18e4]
            mov ecx, esi
            call GetAVector3
            jmp L0048b42d
    L0048b37a:
            mov edx, offset gMatchFloat_00657c00
            lea ecx, [esp + 0x374]
            call DRStricmp
            test eax, eax
            jne L0048b42d
            mov ecx, dword ptr [esp + 0x10]
            call GetAnInt
            test eax, eax
            mov dword ptr [ebp + 0x18f0], eax
            mov dword ptr [esp + 0x24], 0
            jle L0048b42d
            lea esi, [ebp + 0x18f8]
    L0048b3b4:
            mov edi, dword ptr [esp + 0x10]
            lea edx, [esp + 0x374]
            mov ecx, edi
            call GetAString
            lea ecx, [esp + 0x374]
            push ecx
            call BrMaterialFind
            add esp, 4
            mov ecx, edi
            mov dword ptr [esi - 4], eax
            call GetAnInt
            xor edi, edi
            mov dword ptr [esi], eax
            test eax, eax
            jle L0048b417
            lea ebx, [esi + 4]
    L0048b3eb:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x374]
            call GetAString
            lea edx, [esp + 0x374]
            push edx
            call BrMapFind
            add esp, 4
            mov dword ptr [ebx], eax
            mov eax, dword ptr [esi]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L0048b3eb
    L0048b417:
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [ebp + 0x18f0]
            inc eax
            add esi, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x24], eax
            jl L0048b3b4
    L0048b42d:
            mov ecx, dword ptr [esp + 0x10]
            call PFfeof
            mov esi, dword ptr [esp + 0x10]
            test eax, eax
            je L0048b31f
    L0048b442:
            mov ecx, esi
            call PFfclose
            mov ecx, dword ptr [esp + 0x3c]
            call PFfclose
            mov dword ptr [gCurrent_car_spec], 0
            mov ecx, dword ptr [ebp + 0xe0c]
            push 0
            mov edx, offset AttachGroovidelic
            mov byte ptr [ebp + 0x18c8], 0
            call DRActorEnumRecurse
            mov ecx, dword ptr [ebp + 0xe0c]
            mov edx, ebp
            call AttachCrushDataToActorModels
            mov ecx, ebp
            call InitPhysModCrushData
            mov ecx, dword ptr [esp + 0x4c]
            call ClosePackFileAndSetTiffLoading
            push offset gMatchString_00657bf0
            call BrMaterialAllocate
            mov edi, dword ptr [esp + 0x98c]
            mov esi, eax
            add esp, 4
            mov edx, esi
            mov ecx, edi
            call AddMaterialToStorage
            test eax, eax
            jne L0048b4bf
            push 0x45
            call FatalError
            add esp, 4
    L0048b4bf:
            push esi
            call BrMaterialAdd
            mov eax, dword ptr [ebp + 0x10]
            add esp, 4
            mov ecx, 2
            mov dword ptr [eax + 0x1c], esi
            call AutoFogificateMaterials
            xor esi, esi
            xor ecx, ecx
            mov si, word ptr [ebp + 0x1958]
            mov cx, word ptr [ebp + 0x195a]
            cmp esi, ecx
            jge L0048b536
    L0048b4ee:
            cmp esi, dword ptr [edi + 8]
            jge L0048b536
            mov edx, dword ptr [edi + 0x38]
            mov eax, dword ptr [edx + esi*4]
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            je L0048b528
            cmp byte ptr [ecx], 0
            je L0048b528
            mov edx, dword ptr [eax + 0x20]
            push 0x7fff
            and edx, 0x1000
            push eax
            neg edx
            sbb dl, dl
            and dl, 0xf1
            add dl, 0x53
            mov byte ptr [ecx], dl
            call BrMaterialUpdate
            add esp, 8
    L0048b528:
            xor eax, eax
            inc esi
            mov ax, word ptr [ebp + 0x195a]
            cmp esi, eax
            jl L0048b4ee
    L0048b536:
            mov ecx, dword ptr [esp + 0x68]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [gStorage_for_callbacks], ecx
            pop ebx
            add esp, 0x968
            ret 0x10
    L0048b54d:
            mov eax, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x988]
            mov eax, dword ptr [eax + edx*4]
            jmp L0048a40b
    }
}
