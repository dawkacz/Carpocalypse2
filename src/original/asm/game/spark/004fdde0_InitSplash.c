/* Original assembly of InitSplash. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fdde0
void C2_NAKED C2_HOOK_FASTCALL InitSplash(FILE* pF) {
    __asm {
            sub esp, 0x254
            push ebx
            push ebp
            push esi
            push edi
            push 2
            xor esi, esi
            push 4
            mov ebx, ecx
            push offset gMatchString_0066024c
            mov dword ptr [gSplash_flags], esi
            call BrModelAllocate
            _emit 0x66
        _emit 0x8b
        _emit 0x0d
        _emit 0x0c
        _emit 0x01
        _emit 0x66
        _emit 0x00
            _emit 0x8a
        _emit 0x15
        _emit 0x0e
        _emit 0x01
        _emit 0x66
        _emit 0x00
            mov dword ptr [gSplash_model], eax
            _emit 0xa1
        _emit 0x08
        _emit 0x01
        _emit 0x66
        _emit 0x00
            add esp, 0xc
            cmp ebx, esi
            mov dword ptr [gCurrent_load_directory], eax
            mov word ptr [gCurrent_load_directory+0x4], cx
            mov byte ptr [gCurrent_load_directory+0x6], dl
            je L004fdede
            mov ecx, ebx
            call GetAnInt
            cmp eax, esi
            mov dword ptr [gNum_splash_types], esi
            jle L004fdf18
            mov ebp, eax
    L004fde4d:
            lea edx, [esp + 0x164]
            mov ecx, ebx
            call GetAString
            lea eax, [esp + 0x164]
            lea edx, [esp + 0x64]
            push eax
            lea ecx, [esp + 0x68]
            call PathCat
            lea edi, [esp + 0x164]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x64]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [gNum_splash_types]
            and ecx, 3
            rep movsb
            mov ecx, 0x14
            lea edx, [esp + eax*4 + 0x14]
            sub ecx, eax
            push ecx
            lea ecx, [esp + 0x68]
            call LoadTextureTryAllLocations
            mov esi, eax
            test esi, esi
            jne L004fdec7
            lea edx, [esp + 0x64]
            push edx
            push 0x4f
            call FatalError
            add esp, 8
    L004fdec7:
            mov ecx, dword ptr [gNum_splash_types]
            add ecx, esi
            dec ebp
            mov dword ptr [gNum_splash_types], ecx
            jne L004fde4d
            jmp L004fdf18
    L004fdede:
            mov eax, dword ptr [gMatchString_0066023c]
            mov ecx, dword ptr [gMatchString_00660240]
            mov edx, dword ptr [gMatchString_00660244]
            mov dword ptr [esp + 0x64], eax
            mov al, byte ptr [gMatchData_00660248]
            mov dword ptr [esp + 0x68], ecx
            mov dword ptr [esp + 0x6c], edx
            push 0x14
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x68]
            mov byte ptr [esp + 0x74], al
            call LoadTextureTryAllLocations
            mov dword ptr [gNum_splash_types], eax
    L004fdf18:
            mov ecx, dword ptr [gNum_splash_types]
            lea edx, [esp + 0x14]
            push ecx
            push edx
            call BrMapAddMany
            mov eax, dword ptr [gNum_splash_types]
            add esp, 8
            xor esi, esi
            test eax, eax
            jle L004fdf91
            mov ebx, 0xfffffffe
            mov edi, 0x800
    L004fdf41:
            push 0
            call BrMaterialAllocate
            mov dword ptr [esi*4 + gSplash_material], eax
            mov edx, dword ptr [eax + 0x20]
            and edx, ebx
            add esp, 4
            mov dword ptr [eax + 0x20], edx
            mov eax, dword ptr [esi*4 + gSplash_material]
            mov ecx, dword ptr [eax + 0x20]
            or ecx, edi
            mov dword ptr [eax + 0x20], ecx
            mov eax, dword ptr [esi*4 + gSplash_material]
            mov ecx, dword ptr [esp + esi*4 + 0x14]
            mov dword ptr [eax + 0x40], ecx
            mov edx, dword ptr [esi*4 + gSplash_material]
            push edx
            call BrMaterialAdd
            mov eax, dword ptr [gNum_splash_types]
            add esp, 4
            inc esi
            cmp esi, eax
            jl L004fdf41
    L004fdf91:
            mov eax, dword ptr [gSplash_model]
            xor edi, edi
            push edi
            push edi
            mov word ptr [eax + 0x10], 4
            mov ecx, dword ptr [gSplash_model]
            push 0xbf000000
            mov edx, dword ptr [ecx + 8]
            push edx
            call BrVector3SetFloat
            mov eax, dword ptr [gSplash_model]
            add esp, 0x10
            mov ecx, dword ptr [eax + 8]
            push edi
            push edi
            add ecx, 0x28
            push 0x3f000000
            push ecx
            call BrVector3SetFloat
            mov edx, dword ptr [gSplash_model]
            add esp, 0x10
            mov esi, 0x3f800000
            mov eax, dword ptr [edx + 8]
            push edi
            push esi
            add eax, 0x50
            push 0x3f000000
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [gSplash_model]
            add esp, 0x10
            mov edx, dword ptr [ecx + 8]
            push edi
            push esi
            add edx, 0x78
            push 0xbf000000
            push edx
            call BrVector3SetFloat
            mov eax, dword ptr [gSplash_model]
            mov ebx, 1
            add esp, 0x10
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0xc], edi
            mov edx, dword ptr [gSplash_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x10], esi
            mov ecx, dword ptr [gSplash_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x34], esi
            mov eax, dword ptr [gSplash_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x38], esi
            mov edx, dword ptr [gSplash_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x5c], esi
            mov ecx, dword ptr [gSplash_model]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x60], edi
            mov eax, dword ptr [gSplash_model]
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x84], edi
            mov edx, dword ptr [gSplash_model]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x88], edi
            mov ecx, dword ptr [gSplash_model]
            mov eax, 2
            mov word ptr [ecx + 0x12], ax
            mov edx, dword ptr [gSplash_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx], di
            mov edx, dword ptr [gSplash_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 2], bx
            mov edx, dword ptr [gSplash_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 4], ax
            mov edx, dword ptr [gSplash_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 0x28], di
            mov edx, dword ptr [gSplash_model]
            mov ecx, dword ptr [edx + 0xc]
            mov word ptr [ecx + 0x2a], ax
            mov edx, dword ptr [gSplash_model]
            mov eax, dword ptr [edx + 0xc]
            mov word ptr [eax + 0x2c], 3
            mov ecx, dword ptr [gSplash_model]
            mov edx, dword ptr [ecx + 0xc]
            mov word ptr [edx + 6], bx
            mov eax, dword ptr [gSplash_model]
            mov ecx, dword ptr [eax + 0xc]
            mov word ptr [ecx + 0x2e], bx
            mov edx, dword ptr [gSplash_model]
            push edx
            call BrModelAdd
            add esp, 4
            mov esi, offset gSplash+0x18
    L004fe102:
            push 0
            push ebx
            call BrActorAllocate
            mov edi, eax
            mov eax, dword ptr [gSplash_model]
            mov dword ptr [esi - 0x18], edi
            add esp, 8
            mov dword ptr [edi + 0x18], eax
            mov eax, dword ptr [gNum_splash_types]
            test eax, eax
            je L004fe136
            lea edx, [eax - 1]
            xor ecx, ecx
            call IRandomBetween
            mov eax, dword ptr [eax*4 + gSplash_material]
            jmp L004fe138
    L004fe136:
            xor eax, eax
    L004fe138:
            mov edx, ebx
            xor ecx, ecx
            mov dword ptr [edi + 0x1c], eax
            call IRandomBetween
            lea ecx, [eax + eax - 1]
            mov dword ptr [esp + 0x10], ecx
            push 0x3f8ccccd
            fild dword ptr [esp + 0x14]
            push 0x3f666666
            fstp dword ptr [esp + 0x18]
            call SRandomBetween
            add esi, 0x1c
            fmul dword ptr [esp + 0x10]
            cmp esi, offset gFlame_map+0x18
            fstp dword ptr [esi - 0x1c]
            jl L004fe102
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x254
            ret
    }
}
