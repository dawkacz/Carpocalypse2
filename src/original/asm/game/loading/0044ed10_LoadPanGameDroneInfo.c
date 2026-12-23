/* Original assembly of LoadPanGameDroneInfo. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044ed10
void C2_NAKED C2_HOOK_FASTCALL LoadPanGameDroneInfo(void) {
    __asm {
            sub esp, 0x41c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x22c]
            repne scasb
            not ecx
            sub edi, ecx
            push 0x594db0
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x230]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x230]
            call PathCat
            lea edx, [esp + 0x22c]
            lea ecx, [esp + 0x22c]
            push offset gMatchString_00594da4
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x22c]
            call DRfopen
            mov ebp, eax
            test ebp, ebp
            mov dword ptr [esp + 0x1c], ebp
            jne L0044eda3
            lea ecx, [esp + 0x22c]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L0044eda3:
            lea edx, [esp + 0x2c]
            mov ecx, ebp
            call GetALineAndDontArgue
            lea edx, [esp + 0x2c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, 0x594d9c
            lea eax, [esp + 0x2c]
    L0044edc9:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0044edf1
            test cl, cl
            je L0044eded
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0044edf1
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044edc9
    L0044eded:
            xor eax, eax
            jmp L0044edf6
    L0044edf1:
            sbb eax, eax
            sbb eax, -1
    L0044edf6:
            test eax, eax
            jne L0044ee2a
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x28]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            cmp eax, 1
            je L0044ee3f
            lea edx, [esp + 0x22c]
            push edx
            jmp L0044ee32
    L0044ee2a:
            lea eax, [esp + 0x22c]
            push eax
    L0044ee32:
            push 0xaf
            call FatalError
            add esp, 8
    L0044ee3f:
            mov ecx, 0x880
            xor eax, eax
            mov edi, offset gDrone_forms
            lea edx, [esp + 0x2c]
            rep stosd
            mov ecx, ebp
            mov dword ptr [gCount_drone_forms], 0
            call GetALineAndDontArgue
            cmp dword ptr [gCount_drone_forms], 0x40
            jge L0044f623
    L0044ee6f:
            mov esi, offset gMatchString_00594d8c
            lea eax, [esp + 0x2c]
    L0044ee78:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0044eea0
            test cl, cl
            je L0044ee9c
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0044eea0
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044ee78
    L0044ee9c:
            xor eax, eax
            jmp L0044eea5
    L0044eea0:
            sbb eax, eax
            sbb eax, -1
    L0044eea5:
            test eax, eax
            je L0044f623
            mov ecx, ebp
            call PFfeof
            test eax, eax
            jne L0044f623
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x32c]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 0x594db0
            shr ecx, 2
            rep movsd
            mov ecx, eax
            lea edx, [esp + 0x330]
            and ecx, 3
            mov dword ptr [esp + 0x24], 0xffffffff
            rep movsb
            lea ecx, [esp + 0x330]
            call PathCat
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x32c]
            push ecx
            lea ecx, [esp + 0x330]
            call PathCat
            lea ecx, [esp + 0x32c]
            call OpenPackFileAndSetTiffLoading
            lea ecx, [esp + 0x2c]
            mov dword ptr [esp + 0x24], eax
            call OpenDroneFile
            mov edi, eax
            mov eax, dword ptr [gCount_drone_forms]
            mov edx, eax
            mov ecx, edi
            shl edx, 4
            add edx, eax
            mov dword ptr [esp + 0x10], edi
            lea ebp, [edx*8 + gDrone_forms]
            lea edx, [esp + 0x12c]
            mov dword ptr [esp + 0x14], ebp
            call GetALineAndDontArgue
            lea eax, [esp + 0x12c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, 0x594d9c
            lea eax, [esp + 0x12c]
    L0044ef80:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0044efa8
            test cl, cl
            je L0044efa4
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0044efa8
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044ef80
    L0044efa4:
            xor eax, eax
            jmp L0044efad
    L0044efa8:
            sbb eax, eax
            sbb eax, -1
    L0044efad:
            test eax, eax
            jne L0044efde
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x18]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            cmp eax, 1
            je L0044eff0
            lea edx, [esp + 0x2c]
            push edx
            jmp L0044efe3
    L0044efde:
            lea eax, [esp + 0x2c]
            push eax
    L0044efe3:
            push 0xaf
            call FatalError
            add esp, 8
    L0044eff0:
            cmp dword ptr [esp + 0x18], 2
            jge L0044f009
            lea ecx, [esp + 0x2c]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L0044f009:
            lea edx, [esp + 0x12c]
            mov ecx, edi
            call GetALineAndDontArgue
            lea edx, [esp + 0x12c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, eax
            lea ecx, [esp + 0x2c]
    L0044f032:
            mov dl, byte ptr [ecx]
            mov bl, byte ptr [esi]
            mov al, dl
            cmp dl, bl
            jne L0044f05a
            test al, al
            je L0044f056
            mov dl, byte ptr [ecx + 1]
            mov bl, byte ptr [esi + 1]
            mov al, dl
            cmp dl, bl
            jne L0044f05a
            add ecx, 2
            add esi, 2
            test al, al
            jne L0044f032
    L0044f056:
            xor eax, eax
            jmp L0044f05f
    L0044f05a:
            sbb eax, eax
            sbb eax, -1
    L0044f05f:
            test eax, eax
            je L0044f075
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044f075:
            lea ecx, [esp + 0x2c]
            push 0xc
            push ecx
            push ebp
            call strncpy
            add esp, 0xc
            lea edx, [esp + 0x12c]
            mov ecx, edi
            call GetALineAndDontArgue
            lea edx, [esp + 0x12c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            xor ebp, ebp
            mov edi, offset gDrone_type_names
    L0044f0af:
            mov ecx, dword ptr [edi]
            mov esi, eax
    L0044f0b3:
            mov bl, byte ptr [ecx]
            mov dl, bl
            cmp bl, byte ptr [esi]
            jne L0044f0d7
            test dl, dl
            je L0044f0d3
            mov bl, byte ptr [ecx + 1]
            mov dl, bl
            cmp bl, byte ptr [esi + 1]
            jne L0044f0d7
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f0b3
    L0044f0d3:
            xor ecx, ecx
            jmp L0044f0dc
    L0044f0d7:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f0dc:
            test ecx, ecx
            je L0044f0f0
            add edi, 4
            inc ebp
            cmp edi, offset gGroove_funk_type_names
            jl L0044f0af
            mov ebp, dword ptr [esp + 0x20]
    L0044f0f0:
            test ebp, ebp
            jge L0044f10c
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            mov ebx, dword ptr [esp + 0x1c]
            add esp, 8
            jmp L0044f113
    L0044f10c:
            mov ebx, dword ptr [esp + 0x14]
            mov dword ptr [ebx + 0x10], ebp
    L0044f113:
            mov esi, dword ptr [esp + 0x10]
            mov ecx, esi
            call GetAScalar
            lea ecx, [ebx + 0x38]
            lea edx, [ebx + 0x34]
            push ecx
            push edx
            fstp dword ptr [ebx + 0x14]
            lea edx, [ebx + 0x30]
            mov ecx, esi
            call GetThreeFloats
            lea edx, [esp + 0x12c]
            mov ecx, esi
            call GetALineAndDontArgue
            lea eax, [esp + 0x12c]
            push 0x58f41c
            push eax
            call strtok
            mov edi, eax
            add esp, 8
            mov esi, offset gMatchString_00594d84
            mov ecx, edi
    L0044f15f:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0044f183
            test dl, dl
            je L0044f17f
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0044f183
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f15f
    L0044f17f:
            xor ecx, ecx
            jmp L0044f188
    L0044f183:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f188:
            test ecx, ecx
            jne L0044f196
            mov eax, dword ptr [ebx + 0x2c]
            or al, 1
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f1e6
    L0044f196:
            mov esi, offset gMatchString_00594d7c
            mov eax, edi
    L0044f19d:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044f1c1
            test cl, cl
            je L0044f1bd
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044f1c1
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044f19d
    L0044f1bd:
            xor eax, eax
            jmp L0044f1c6
    L0044f1c1:
            sbb eax, eax
            sbb eax, -1
    L0044f1c6:
            test eax, eax
            jne L0044f1d4
            mov eax, dword ptr [ebx + 0x2c]
            and al, 0xfe
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f1e6
    L0044f1d4:
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044f1e6:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x12c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x12c]
            push 0x58f41c
            push ecx
            call strtok
            mov edi, eax
            add esp, 8
            mov esi, offset gMatchString_00594d70
            mov ecx, edi
    L0044f214:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0044f238
            test dl, dl
            je L0044f234
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0044f238
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f214
    L0044f234:
            xor ecx, ecx
            jmp L0044f23d
    L0044f238:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f23d:
            test ecx, ecx
            jne L0044f251
            mov esi, dword ptr [esp + 0x10]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [ebx + 0x18]
            jmp L0044f2c6
    L0044f251:
            mov esi, offset gMatchString_00594d64
            mov eax, edi
    L0044f258:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044f27c
            test cl, cl
            je L0044f278
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044f27c
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044f258
    L0044f278:
            xor eax, eax
            jmp L0044f281
    L0044f27c:
            sbb eax, eax
            sbb eax, -1
    L0044f281:
            test eax, eax
            jne L0044f2b0
            mov esi, dword ptr [esp + 0x10]
            mov dword ptr [ebx + 0x18], 0xbf800000
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [ebx + 0x24]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [ebx + 0x20]
            mov ecx, esi
            call GetAScalar
            fstp dword ptr [ebx + 0x1c]
            jmp L0044f2c6
    L0044f2b0:
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            mov esi, dword ptr [esp + 0x18]
            add esp, 8
    L0044f2c6:
            mov ecx, esi
            call GetAScalar
            fcom dword ptr [gDrone_render_zero]
            fstp dword ptr [ebx + 0x28]
            fnstsw ax
            test ah, 0x40
            jne L0044f307
            lea ecx, [ebx + 0x40]
            lea edx, [ebx + 0x3c]
            push ecx
            mov ecx, esi
            call GetPairOfFloats
            lea edx, [ebx + 0x48]
            mov ecx, esi
            push edx
            lea edx, [ebx + 0x44]
            call GetPairOfFloats
            lea eax, [ebx + 0x50]
            lea edx, [ebx + 0x4c]
            push eax
            mov ecx, esi
            call GetPairOfFloats
    L0044f307:
            lea edx, [esp + 0x12c]
            mov ecx, esi
            call GetALineAndDontArgue
            lea ecx, [esp + 0x12c]
            push 0x58f41c
            push ecx
            call strtok
            mov edi, eax
            add esp, 8
            mov esi, offset gMatchString_00594d5c
            mov ecx, edi
    L0044f333:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0044f357
            test dl, dl
            je L0044f353
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0044f357
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f333
    L0044f353:
            xor ecx, ecx
            jmp L0044f35c
    L0044f357:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f35c:
            test ecx, ecx
            jne L0044f36a
            mov eax, dword ptr [ebx + 0x2c]
            or al, 2
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f3ba
    L0044f36a:
            mov esi, offset gMatchString_00594d50
            mov eax, edi
    L0044f371:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044f395
            test cl, cl
            je L0044f391
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044f395
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044f371
    L0044f391:
            xor eax, eax
            jmp L0044f39a
    L0044f395:
            sbb eax, eax
            sbb eax, -1
    L0044f39a:
            test eax, eax
            jne L0044f3a8
            mov eax, dword ptr [ebx + 0x2c]
            and al, 0xfd
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f3ba
    L0044f3a8:
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044f3ba:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x12c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x12c]
            push 0x58f41c
            push ecx
            call strtok
            mov edi, eax
            add esp, 8
            mov esi, offset gMatchString_00594d44
            mov ecx, edi
    L0044f3e8:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0044f40c
            test dl, dl
            je L0044f408
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0044f40c
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f3e8
    L0044f408:
            xor ecx, ecx
            jmp L0044f411
    L0044f40c:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f411:
            test ecx, ecx
            jne L0044f41f
            mov eax, dword ptr [ebx + 0x2c]
            or al, 0x10
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f46f
    L0044f41f:
            mov esi, offset gMatchString_00594d3c
            mov eax, edi
    L0044f426:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044f44a
            test cl, cl
            je L0044f446
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044f44a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044f426
    L0044f446:
            xor eax, eax
            jmp L0044f44f
    L0044f44a:
            sbb eax, eax
            sbb eax, -1
    L0044f44f:
            test eax, eax
            jne L0044f45d
            mov eax, dword ptr [ebx + 0x2c]
            and al, 0xef
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f46f
    L0044f45d:
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044f46f:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x12c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x12c]
            push 0x58f41c
            push ecx
            call strtok
            mov edi, eax
            add esp, 8
            mov esi, offset gMatchString_00594d34
            mov ecx, edi
    L0044f49d:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0044f4c1
            test dl, dl
            je L0044f4bd
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0044f4c1
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f49d
    L0044f4bd:
            xor ecx, ecx
            jmp L0044f4c6
    L0044f4c1:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f4c6:
            test ecx, ecx
            jne L0044f4d4
            mov eax, dword ptr [ebx + 0x2c]
            or al, 4
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f524
    L0044f4d4:
            mov esi, offset gMatchString_00594d28
            mov eax, edi
    L0044f4db:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044f4ff
            test cl, cl
            je L0044f4fb
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044f4ff
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044f4db
    L0044f4fb:
            xor eax, eax
            jmp L0044f504
    L0044f4ff:
            sbb eax, eax
            sbb eax, -1
    L0044f504:
            test eax, eax
            jne L0044f512
            mov eax, dword ptr [ebx + 0x2c]
            and al, 0xfb
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f524
    L0044f512:
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044f524:
            mov ecx, dword ptr [ebx + 0x2c]
            mov ebp, 0xfffffff7
            and ecx, ebp
            mov dword ptr [ebx + 0x2c], ecx
            mov eax, dword ptr [esp + 0x18]
            cmp eax, 3
            jl L0044f5ee
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x12c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x12c]
            push 0x58f41c
            push ecx
            call strtok
            mov edi, eax
            add esp, 8
            mov esi, offset gMatchString_00594d1c
            mov ecx, edi
    L0044f56c:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L0044f590
            test dl, dl
            je L0044f58c
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L0044f590
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L0044f56c
    L0044f58c:
            xor ecx, ecx
            jmp L0044f595
    L0044f590:
            sbb ecx, ecx
            sbb ecx, -1
    L0044f595:
            test ecx, ecx
            jne L0044f5a3
            mov eax, dword ptr [ebx + 0x2c]
            or al, 8
            mov dword ptr [ebx + 0x2c], eax
            jmp L0044f5ee
    L0044f5a3:
            mov esi, offset gMatchString_00594d0c
            mov eax, edi
    L0044f5aa:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044f5ce
            test cl, cl
            je L0044f5ca
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044f5ce
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044f5aa
    L0044f5ca:
            xor eax, eax
            jmp L0044f5d3
    L0044f5ce:
            sbb eax, eax
            sbb eax, -1
    L0044f5d3:
            test eax, eax
            jne L0044f5dc
            and dword ptr [ebx + 0x2c], ebp
            jmp L0044f5ee
    L0044f5dc:
            lea eax, [esp + 0x2c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044f5ee:
            mov ecx, dword ptr [esp + 0x10]
            call PFfclose
            mov ecx, dword ptr [esp + 0x24]
            call ClosePackFileAndSetTiffLoading
            mov ebp, dword ptr [esp + 0x1c]
            lea edx, [esp + 0x2c]
            mov ecx, ebp
            call GetALineAndDontArgue
            mov eax, dword ptr [gCount_drone_forms]
            inc eax
            cmp eax, 0x40
            mov dword ptr [gCount_drone_forms], eax
            jl L0044ee6f
    L0044f623:
            mov ecx, ebp
            call PFfclose
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x41c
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
            nop
            nop
    }
}
