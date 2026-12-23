/* Original assembly of ReadPersonality. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00406ab0
C2_NAKED tPed_personality* C2_HOOK_FASTCALL ReadPersonality(const char* pName) {
    __asm {
            sub esp, 0x1cc
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x44], edi
            call BonerOpenPersonality
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            jne L00406add
            push edi
            push 0x86
            call FatalError
            add esp, 8
    L00406add:
            push 0x98
            push 0x68
            call BrMemAllocate
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            mov dword ptr [esp + 0x30], ebp
            jne L00406b04
            push eax
            push 0x87
            call FatalError
            add esp, 8
    L00406b04:
            lea edx, [esp + 0x8c]
            mov ecx, esi
            call GetALineAndDontArgue
            xor edx, edx
            mov edi, offset gPed_forms
    L00406b19:
            mov esi, dword ptr [edi]
            test esi, esi
            je L00406b57
            lea eax, [esp + 0x8c]
    L00406b26:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L00406b4a
            test cl, cl
            je L00406b46
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00406b4a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00406b26
    L00406b46:
            xor eax, eax
            jmp L00406b4f
    L00406b4a:
            sbb eax, eax
            sbb eax, -1
    L00406b4f:
            test eax, eax
            je L004077dd
    L00406b57:
            add edi, 4
            inc edx
            cmp edi, offset gPed_overall_movement_disabled
            jl L00406b19
            lea ecx, [esp + 0x8c]
            call SetUpCharacterForm
    L00406b6f:
            test eax, eax
            mov dword ptr [ebp + 0x28], eax
            jne L00406b8b
            lea eax, [esp + 0x8c]
            push eax
            push 0x88
            call FatalError
            add esp, 8
    L00406b8b:
            mov esi, dword ptr [esp + 0x10]
            lea edx, [esp + 0x18c]
            mov ecx, esi
            call GetALineAndDontArgue
            mov ecx, dword ptr [esp + 0x44]
            call BonerReadPersonalityModels
            lea edx, [esp + 0x8c]
            mov ecx, esi
            call GetALineAndDontArgue
            lea esi, [esp + 0x8c]
            mov eax, 0x58f408
    L00406bc0:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00406be8
            test cl, cl
            je L00406be4
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00406be8
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00406bc0
    L00406be4:
            xor eax, eax
            jmp L00406bed
    L00406be8:
            sbb eax, eax
            sbb eax, -1
    L00406bed:
            test eax, eax
            je L00406c03
            push 0x58f408
            push 0x8f
            call FatalError
            add esp, 8
    L00406c03:
            mov eax, dword ptr [ebp + 0x28]
            xor ecx, ecx
            push 0x99
            mov cl, byte ptr [eax + 0x29]
            mov eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [eax + eax*4]
            shl edx, 2
            push edx
            call BrMemAllocate
            mov dword ptr [ebp + 0x2c], eax
            mov eax, dword ptr [ebp + 0x28]
            add esp, 8
            mov dword ptr [esp + 0x48], 0
            mov cl, byte ptr [eax + 0x29]
            test cl, cl
            jbe L00407258
    L00406c3d:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x1b4]
            call GetALineAndDontArgue
            mov eax, dword ptr [ebp + 0x28]
            xor ecx, ecx
            xor edi, edi
            mov cl, byte ptr [eax + 0x29]
            mov dword ptr [esp + 0x2c], edi
            test ecx, ecx
            mov dword ptr [esp + 0x1c], ecx
            jle L00406cac
            mov edx, dword ptr [eax + 0x3c]
    L00406c66:
            mov esi, edx
            lea eax, [esp + 0x1b4]
    L00406c6f:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L00406c93
            test cl, cl
            je L00406c8f
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00406c93
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00406c6f
    L00406c8f:
            xor eax, eax
            jmp L00406c98
    L00406c93:
            sbb eax, eax
            sbb eax, -1
    L00406c98:
            test eax, eax
            je L00406ca8
            mov eax, dword ptr [esp + 0x1c]
            inc edi
            add edx, 0x34
            cmp edi, eax
            jl L00406c66
    L00406ca8:
            mov dword ptr [esp + 0x2c], edi
    L00406cac:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x8c]
            call GetALineAndDontArgue
            mov edx, offset gMatchString_0058f460
            lea ecx, [esp + 0x8c]
            call DRStricmp
            test eax, eax
            je L00406cf2
            mov ecx, dword ptr [ebp + 0x28]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x29]
            cmp edi, edx
            jl L00406cf2
            lea eax, [esp + 0x1b4]
            push eax
            push 0x8a
            call FatalError
            add esp, 8
    L00406cf2:
            lea ecx, [esp + 0x8c]
            xor ebx, ebx
            mov dword ptr [esp + 0x18], ecx
    L00406cff:
            mov edx, dword ptr [esp + 0x18]
            push 0x2c
            push edx
            call strchr
            mov esi, eax
            add esp, 8
            test esi, esi
            je L00406d1a
            mov byte ptr [esi], 0
            inc esi
            jmp L00406d1c
    L00406d1a:
            xor esi, esi
    L00406d1c:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, offset gMatchString_0058f460
            mov dword ptr [esp + 0x20], esi
            call DRStricmp
            test eax, eax
            je L00406e3e
            lea eax, [edi + edi*2]
            lea esi, [eax + eax*4]
            mov eax, dword ptr [esp + 0x18]
            push eax
            shl esi, 2
            call BrModelFind
            mov edx, dword ptr [ebp + 0x2c]
            mov ecx, ebx
            add ecx, edx
            mov edx, ebx
            add esp, 4
            add ebx, 8
            mov dword ptr [ecx + esi], eax
            mov eax, dword ptr [ebp + 0x2c]
            add edx, eax
            mov dword ptr [esp + 0x14], ebx
            cmp dword ptr [edx + esi], 0
            jne L00406d7c
            mov eax, dword ptr [esp + 0x18]
            push eax
            push 0x89
            call FatalError
            add esp, 8
    L00406d7c:
            mov eax, dword ptr [ebp + 0x28]
            lea ecx, [edi + edi*2]
            lea edx, [edi + ecx*4]
            mov ecx, dword ptr [eax + 0x3c]
            mov ecx, dword ptr [ecx + edx*4 + 0x2c]
            mov edx, dword ptr [ebp + 0x2c]
            add ebx, edx
            mov dword ptr [esp + 0x1c], ecx
            test ecx, ecx
            mov esi, dword ptr [ebx + esi - 8]
            mov dword ptr [esp + 0x18], esi
            je L00406e28
            cmp word ptr [esi + 0x10], 0
            mov ebx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x24], 0
            jbe L00406e28
            jmp L00406dbd
    L00406db9:
            mov ecx, dword ptr [esp + 0x1c]
    L00406dbd:
            mov edx, ebx
            mov edi, ebx
            add ecx, 0x28
            mov esi, 3
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x58], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [esp + 0x5c], eax
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0x60], edx
    L00406ddd:
            mov eax, dword ptr [ecx]
            mov ebp, 3
            cdq
            idiv ebp
            fld dword ptr [esp + edx*4 + 0x58]
            fst dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x1f
            cmp dword ptr [ecx], ebp
            jl L00406dfd
            fld dword ptr [esp + 0x28]
            fchs
            _emit 0xd9
        _emit 0x1f
    L00406dfd:
            add ecx, 4
            add edi, 4
            dec esi
            jne L00406ddd
            mov esi, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x24]
            xor ecx, ecx
            inc eax
            mov cx, word ptr [esi + 0x10]
            add ebx, 0x28
            cmp eax, ecx
            mov dword ptr [esp + 0x24], eax
            jl L00406db9
            mov edi, dword ptr [esp + 0x2c]
            mov ebp, dword ptr [esp + 0x30]
    L00406e28:
            push 0x7fff
            push esi
            call BrModelUpdate
            mov esi, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x1c]
            add esp, 8
    L00406e3e:
            test esi, esi
            mov dword ptr [esp + 0x18], esi
            jne L00406cff
            lea esi, [edi + edi*2]
            lea esi, [esi + esi*4]
            shl esi, 2
            xor eax, eax
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x1c], eax
    L00406e61:
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [ebp + 0x2c]
            add edx, ecx
            cmp dword ptr [edx + esi], 0
            je L004070c2
            mov dword ptr [esp + 0x18], 1
    L00406e7c:
            mov ecx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x20]
            push 0x58f45c
            mov edx, dword ptr [ecx + 0x2c]
            or ecx, 0xffffffff
            add eax, edx
            mov edx, dword ptr [esp + 0x28]
            mov ebx, dword ptr [eax + edx]
            xor eax, eax
            lea edx, [esp + 0x68]
            mov edi, dword ptr [ebx + 4]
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
            lea ecx, [esp + 0x68]
            push ecx
            call strtok
            mov esi, eax
            or ecx, 0xffffffff
            mov edi, esi
            xor eax, eax
            add esp, 8
            mov edx, dword ptr [esp + 0x18]
            repne scasb
            not ecx
            dec ecx
            push edx
            add ecx, esi
            push offset gMatchString_0058f454
            push ecx
            call sprintf
            xor eax, eax
            add esp, 0xc
            mov ax, word ptr [ebx + 0x12]
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x10]
            push eax
            push ecx
            push esi
            call BrModelAllocate
            mov ebp, eax
            xor eax, eax
            mov ax, word ptr [ebx + 0x10]
            mov esi, dword ptr [ebx + 8]
            mov edi, dword ptr [ebp + 8]
            add esp, 0xc
            lea ecx, [eax + eax*4]
            xor eax, eax
            shl ecx, 3
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x64]
            and ecx, 3
            rep movsb
            mov ax, word ptr [ebx + 0x12]
            mov esi, dword ptr [ebx + 0xc]
            mov edi, dword ptr [ebp + 0xc]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [ebx + 0xc]
            mov eax, dword ptr [ecx + 8]
            or ecx, 0xffffffff
            mov edi, dword ptr [eax + 4]
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            push 0x58f45c
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x68]
            push ecx
            call strtok
            mov esi, eax
            or ecx, 0xffffffff
            mov edi, esi
            xor eax, eax
            add esp, 8
            mov edx, dword ptr [esp + 0x18]
            repne scasb
            not ecx
            dec ecx
            push edx
            add ecx, esi
            push offset gMatchString_0058f44c
            push ecx
            call sprintf
            mov eax, dword ptr [ebx + 0xc]
            add esp, 0xc
            mov ecx, dword ptr [eax + 8]
            push esi
            mov dword ptr [esp + 0x2c], ecx
            call BrMaterialFind
            mov edi, eax
            add esp, 4
            test edi, edi
            jne L00406ffd
            cmp dword ptr [gCount_pedestrian_personality_cloned_materials], 0x32
            jge L00406ffd
            mov ecx, dword ptr [esp + 0x28]
            xor edx, edx
            call DRMaterialClone
            mov edi, eax
            push esi
            push edi
            call BrResStrDup
            add esp, 8
            mov dword ptr [edi + 4], eax
            push 0x7fff
            push edi
            call BrMaterialUpdate
            mov eax, dword ptr [gCount_pedestrian_personality_cloned_materials]
            add esp, 8
            mov dword ptr [eax*4 + gPedestrian_character_cloned_materials], edi
            inc eax
            mov dword ptr [gCount_pedestrian_personality_cloned_materials], eax
    L00406ffd:
            mov eax, dword ptr [ebp + 0xc]
            xor esi, esi
            cmp word ptr [ebp + 0x12], si
            jbe L00407031
            lea edx, [eax + 8]
            xor ecx, ecx
    L0040700d:
            mov eax, dword ptr [ebx + 0xc]
            mov eax, dword ptr [ecx + eax + 8]
            cmp eax, dword ptr [esp + 0x28]
            jne L0040701e
            mov dword ptr [edx], edi
            jmp L00407020
    L0040701e:
            mov dword ptr [edx], eax
    L00407020:
            xor eax, eax
            inc esi
            mov ax, word ptr [ebp + 0x12]
            add ecx, 0x28
            add edx, 0x28
            cmp esi, eax
            jl L0040700d
    L00407031:
            mov ebx, 0x80
            push ebp
            or word ptr [ebp + 0x20], bx
            call BrModelAdd
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x20]
            add esp, 4
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*4]
            add eax, edx
            mov edx, dword ptr [esp + 0x30]
            add eax, esi
            inc ecx
            mov edi, dword ptr [edx + 0x2c]
            cmp ecx, 2
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [edi + eax*4], ebp
            jl L00406e7c
            mov edi, dword ptr [esp + 0x20]
            mov ecx, dword ptr [edx + 0x2c]
            mov eax, edi
            push 0x7fff
            add eax, ecx
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [eax + ecx]
            or word ptr [eax + 0x20], bx
            mov ebx, dword ptr [edx + 0x2c]
            mov eax, edi
            add eax, ebx
            mov ecx, dword ptr [eax + ecx]
            push ecx
            call BrModelUpdate
            mov ebp, dword ptr [esp + 0x38]
            add esi, 2
            add edi, 8
            add esp, 8
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x20], edi
            mov edi, dword ptr [esp + 0x2c]
            cmp esi, 8
            mov esi, dword ptr [esp + 0x24]
            jl L00406e61
    L004070c2:
            mov eax, dword ptr [ebp + 0x28]
            lea edx, [edi + edi*2]
            mov ecx, dword ptr [eax + 0x3c]
            lea edi, [edi + edx*4]
            shl edi, 2
            mov dword ptr [esp + 0x28], edi
            mov al, byte ptr [ecx + edi + 0x28]
            test al, al
            jl L0040723f
            mov edx, dword ptr [ebp + 0x2c]
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [edx + esi + 0x20]
            call GetAVector3
            mov eax, dword ptr [ebp + 0x28]
            mov edx, dword ptr [ebp + 0x2c]
            mov ecx, dword ptr [eax + 0x3c]
            lea ebx, [edx + esi + 0x20]
            mov ecx, dword ptr [ecx + edi + 0x2c]
            test ecx, ecx
            je L0040715c
            mov eax, ebx
            add ecx, 0x28
            mov dword ptr [esp + 0x1c], 3
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x4c], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x50], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x54], eax
    L00407127:
            mov eax, dword ptr [ecx]
            mov edi, 3
            cdq
            idiv edi
            fld dword ptr [esp + edx*4 + 0x4c]
            fst dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1b
            cmp dword ptr [ecx], edi
            jl L00407147
            fld dword ptr [esp + 0x14]
            fchs
            _emit 0xd9
        _emit 0x1b
    L00407147:
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 4
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L00407127
            mov edi, dword ptr [esp + 0x28]
    L0040715c:
            mov ecx, dword ptr [ebp + 0x2c]
            lea edx, [ecx + esi + 0x2c]
            mov ecx, dword ptr [esp + 0x10]
            call GetAVector3
            mov edx, dword ptr [ebp + 0x28]
            mov ecx, dword ptr [edx + 0x3c]
            movsx eax, byte ptr [ecx + edi + 0x28]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [ebp + 0x2c]
            mov ecx, dword ptr [ecx + eax*4 + 0x2c]
            lea ebx, [edx + esi + 0x2c]
            test ecx, ecx
            je L004071e2
            mov eax, ebx
            add ecx, 0x28
            mov dword ptr [esp + 0x1c], 3
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x34], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x38], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x3c], eax
    L004071ad:
            mov eax, dword ptr [ecx]
            mov edi, 3
            cdq
            idiv edi
            fld dword ptr [esp + edx*4 + 0x34]
            fst dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1b
            cmp dword ptr [ecx], edi
            jl L004071cd
            fld dword ptr [esp + 0x14]
            fchs
            _emit 0xd9
        _emit 0x1b
    L004071cd:
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 4
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L004071ad
            mov edi, dword ptr [esp + 0x28]
    L004071e2:
            mov ecx, dword ptr [ebp + 0x28]
            mov edx, dword ptr [ecx + 0x3c]
            mov edi, dword ptr [edx + edi + 0x30]
            test edi, edi
            je L0040723f
            mov edx, 0xdb
            mov ecx, edi
            call ClonePhysicsJoint
            mov ecx, dword ptr [ebp + 0x2c]
            mov edx, dword ptr [ecx + esi + 0x20]
            mov dword ptr [eax + 8], edx
            mov ecx, dword ptr [ebp + 0x2c]
            mov edx, dword ptr [ecx + esi + 0x24]
            mov dword ptr [eax + 0xc], edx
            mov ecx, dword ptr [ebp + 0x2c]
            mov edx, dword ptr [ecx + esi + 0x28]
            mov dword ptr [eax + 0x10], edx
            mov ecx, dword ptr [ebp + 0x2c]
            mov edx, dword ptr [ecx + esi + 0x2c]
            mov dword ptr [eax + 0x14], edx
            mov ecx, dword ptr [ebp + 0x2c]
            mov edx, dword ptr [ecx + esi + 0x30]
            mov dword ptr [eax + 0x18], edx
            mov ecx, dword ptr [ebp + 0x2c]
            mov edx, dword ptr [ecx + esi + 0x34]
            mov dword ptr [eax + 0x1c], edx
            mov ecx, dword ptr [ebp + 0x2c]
            mov dword ptr [ecx + esi + 0x38], eax
    L0040723f:
            mov edx, dword ptr [ebp + 0x28]
            mov eax, dword ptr [esp + 0x48]
            xor ecx, ecx
            inc eax
            mov cl, byte ptr [edx + 0x29]
            mov dword ptr [esp + 0x48], eax
            cmp eax, ecx
            jl L00406c3d
    L00407258:
            mov edx, dword ptr [ebp + 0x28]
            mov edi, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0x38]
            mov ecx, dword ptr [eax + 4]
            mov edx, dword ptr [ecx + 4]
            mov ecx, edi
            mov dword ptr [ebp + 0x4c], edx
            lea edx, [esp + 0x8c]
            call GetALineAndDontArgue
            lea esi, [esp + 0x8c]
            mov eax, 0x58f3f8
    L00407285:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L004072ad
            test cl, cl
            je L004072a9
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L004072ad
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00407285
    L004072a9:
            xor eax, eax
            jmp L004072b2
    L004072ad:
            sbb eax, eax
            sbb eax, -1
    L004072b2:
            test eax, eax
            je L004072c8
            push 0x58f3f8
            push 0x8f
            call FatalError
            add esp, 8
    L004072c8:
            lea edx, [esp + 0x8c]
            mov ecx, edi
            call GetALineAndDontArgue
            lea esi, [esp + 0x8c]
            mov eax, offset gMatchString_0058f434
    L004072e2:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0040730a
            test cl, cl
            je L00407306
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0040730a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004072e2
    L00407306:
            xor eax, eax
            jmp L0040730f
    L0040730a:
            sbb eax, eax
            sbb eax, -1
    L0040730f:
            test eax, eax
            je L00407325
            push offset gMatchString_0058f434
            push 0x8f
            call FatalError
            add esp, 8
    L00407325:
            mov eax, dword ptr [ebp + 0x28]
            xor ecx, ecx
            push 0x9a
            mov cl, byte ptr [eax + 0x28]
            mov eax, ecx
            lea edx, [eax + eax*2]
            shl edx, 2
            push edx
            call BrMemAllocate
            mov dword ptr [ebp + 0x30], eax
            mov eax, dword ptr [ebp + 0x28]
            add esp, 8
            xor ecx, ecx
            mov dl, byte ptr [eax + 0x28]
            test dl, dl
            jbe L0040737a
            xor eax, eax
            mov esi, 0x3f800000
    L00407359:
            mov edx, dword ptr [ebp + 0x30]
            xor ebx, ebx
            inc ecx
            mov dword ptr [eax + edx + 8], esi
            mov edx, dword ptr [ebp + 0x30]
            mov dword ptr [eax + edx], 0xffffffff
            mov edx, dword ptr [ebp + 0x28]
            add eax, 0xc
            mov bl, byte ptr [edx + 0x28]
            cmp ecx, ebx
            jl L00407359
    L0040737a:
            lea ecx, [esp + 0x18c]
            call BonerOpenDefaultMoves
            mov ebx, eax
            test ebx, ebx
            jne L004073a1
            lea eax, [esp + 0x18c]
            push eax
            push 0x86
            call FatalError
            add esp, 8
    L004073a1:
            lea edx, [esp + 0x8c]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea esi, [esp + 0x8c]
            mov eax, offset gMatchString_0058f434
    L004073bb:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004073df
            test cl, cl
            je L004073db
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004073df
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004073bb
    L004073db:
            xor eax, eax
            jmp L004073e4
    L004073df:
            sbb eax, eax
            sbb eax, -1
    L004073e4:
            test eax, eax
            je L004073fa
            push offset gMatchString_0058f434
            push 0x8f
            call FatalError
            add esp, 8
    L004073fa:
            lea edx, [esp + 0x8c]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov esi, offset gMatchString_0058f424
            lea eax, [esp + 0x8c]
    L00407414:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00407438
            test cl, cl
            je L00407434
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00407438
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00407414
    L00407434:
            xor eax, eax
            jmp L0040743d
    L00407438:
            sbb eax, eax
            sbb eax, -1
    L0040743d:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov esi, ecx
            test esi, esi
            mov dword ptr [esp + 0x14], esi
            jne L00407513
            lea edx, [esp + 0x8c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            lea ecx, [esp + 0x40]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            mov ecx, dword ptr [ebp + 0x28]
            xor eax, eax
            add esp, 0xc
            xor edi, edi
            mov al, byte ptr [ecx + 0x28]
            test eax, eax
            jle L004074d7
            mov ecx, dword ptr [ecx + 0x40]
            mov edx, dword ptr [esp + 0x40]
    L0040748f:
            cmp dword ptr [ecx], edx
            je L0040749d
            inc edi
            add ecx, 8
            cmp edi, eax
            jl L0040748f
            jmp L004074d7
    L0040749d:
            lea esi, [edi + edi*2]
            mov ecx, ebx
            shl esi, 2
            call GetAScalar
            mov edx, dword ptr [ebp + 0x30]
            mov ecx, ebx
            push 1
            fstp dword ptr [esi + edx + 8]
            mov edx, offset gPed_personality_grounding_type_names
            call GetALineAndInterpretCommand
            mov ecx, dword ptr [ebp + 0x30]
            mov dword ptr [esi + ecx], eax
            mov ecx, ebx
            call GetAScalar
            mov edx, dword ptr [ebp + 0x30]
            fstp dword ptr [esi + edx + 4]
            mov esi, dword ptr [esp + 0x14]
    L004074d7:
            mov eax, dword ptr [ebp + 0x28]
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x28]
            cmp edi, ecx
            jne L00407513
            mov edx, dword ptr [esp + 0x40]
            lea eax, [esp + 0x8c]
            push edx
            push ebp
            push offset gMatchString_0058f444
            push eax
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x8c]
            push ecx
            push 0x90
            call FatalError
            add esp, 8
    L00407513:
            mov ecx, ebx
            call PFfeof
            test eax, eax
            jne L00407526
            test esi, esi
            je L004073fa
    L00407526:
            mov esi, dword ptr [esp + 0x10]
            cmp ebx, esi
            je L00407539
            mov ecx, ebx
            call PFfclose
            mov ebx, esi
            jmp L0040753b
    L00407539:
            xor ebx, ebx
    L0040753b:
            test ebx, ebx
            jne L004073fa
            mov edi, dword ptr [esp + 0x10]
            lea esi, [ebp + 0x34]
            mov edx, esi
            mov ecx, edi
            call GetAVector3
            lea edx, [ebp + 0x40]
            mov ecx, edi
            call GetAVector3
            mov edx, dword ptr [ebp + 0x28]
            mov eax, dword ptr [edx + 0x3c]
            mov eax, dword ptr [eax + 0x2c]
            test eax, eax
            je L004075b5
            mov ecx, esi
            mov edi, 3
            mov edx, dword ptr [ecx]
            mov dword ptr [esp + 0x34], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x38], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x3c], ecx
            lea ecx, [eax + 0x28]
    L00407588:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            fld dword ptr [esp + edx*4 + 0x34]
            fst dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1e
            cmp dword ptr [ecx], ebx
            jl L004075a8
            fld dword ptr [esp + 0x14]
            fchs
            _emit 0xd9
        _emit 0x1e
    L004075a8:
            add ecx, 4
            add esi, 4
            dec edi
            jne L00407588
            mov edi, dword ptr [esp + 0x10]
    L004075b5:
            mov edx, dword ptr [ebp + 0x28]
            mov eax, dword ptr [edx + 0x3c]
            mov ecx, dword ptr [eax + 0x2c]
            test ecx, ecx
            je L00407610
            lea esi, [ebp + 0x40]
            add ecx, 0x28
            mov edx, esi
            mov edi, 3
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [esp + 0x38], eax
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0x3c], edx
    L004075e3:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            fld dword ptr [esp + edx*4 + 0x34]
            fst dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1e
            cmp dword ptr [ecx], ebx
            jl L00407603
            fld dword ptr [esp + 0x14]
            fchs
            _emit 0xd9
        _emit 0x1e
    L00407603:
            add ecx, 4
            add esi, 4
            dec edi
            jne L004075e3
            mov edi, dword ptr [esp + 0x10]
    L00407610:
            fld dword ptr [ebp + 0x34]
            fcomp dword ptr [ebp + 0x40]
            fnstsw ax
            test ah, 0x41
            jne L00407629
            fld dword ptr [ebp + 0x34]
            mov eax, dword ptr [ebp + 0x40]
            fstp dword ptr [ebp + 0x40]
            mov dword ptr [ebp + 0x34], eax
    L00407629:
            fld dword ptr [ebp + 0x38]
            fcomp dword ptr [ebp + 0x44]
            fnstsw ax
            test ah, 0x41
            jne L00407642
            fld dword ptr [ebp + 0x38]
            mov ecx, dword ptr [ebp + 0x44]
            fstp dword ptr [ebp + 0x44]
            mov dword ptr [ebp + 0x38], ecx
    L00407642:
            fld dword ptr [ebp + 0x3c]
            fcomp dword ptr [ebp + 0x48]
            fnstsw ax
            test ah, 0x41
            jne L0040765b
            fld dword ptr [ebp + 0x3c]
            mov edx, dword ptr [ebp + 0x48]
            fstp dword ptr [ebp + 0x48]
            mov dword ptr [ebp + 0x3c], edx
    L0040765b:
            lea esi, [ebp + 0x54]
            mov ecx, edi
            mov edx, esi
            call GetAVector3
            mov eax, dword ptr [ebp + 0x28]
            mov ecx, dword ptr [eax + 0x3c]
            mov eax, dword ptr [ecx + 0x2c]
            test eax, eax
            je L004076bf
            mov edx, esi
            mov edi, 3
            mov ecx, dword ptr [edx]
            mov dword ptr [esp + 0x34], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x38], ecx
            lea ecx, [eax + 0x28]
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0x3c], edx
    L00407692:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            fld dword ptr [esp + edx*4 + 0x34]
            fst dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1e
            cmp dword ptr [ecx], ebx
            jl L004076b2
            fld dword ptr [esp + 0x14]
            fchs
            _emit 0xd9
        _emit 0x1e
    L004076b2:
            add ecx, 4
            add esi, 4
            dec edi
            jne L00407692
            mov edi, dword ptr [esp + 0x10]
    L004076bf:
            fld dword ptr [ebp + 0x34]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gFloat_00589358]
            fld dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x41
            jne L004076e1
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004076e1:
            fld dword ptr [ebp + 0x38]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004076f9
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004076f9:
            fld dword ptr [ebp + 0x3c]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L00407711
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00407711:
            fld dword ptr [ebp + 0x40]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L00407729
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00407729:
            fld dword ptr [ebp + 0x44]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L00407741
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00407741:
            fld dword ptr [ebp + 0x48]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L00407759
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00407759:
            fstp dword ptr [ebp + 0x60]
            mov eax, dword ptr [gPed_67697c]
            mov eax, dword ptr [eax + 0x1c]
            test eax, eax
            je L0040776e
            mov edx, edi
            mov ecx, ebp
            call eax
    L0040776e:
            mov ecx, edi
            call PFfclose
            mov edi, dword ptr [esp + 0x44]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, offset gPed_personalities
            mov edx, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            xor ecx, ecx
    L0040779d:
            cmp dword ptr [eax], 0
            je L004077af
            add eax, 4
            inc ecx
            cmp eax, offset gPed_sin_table
            jl L0040779d
            jmp L004077c3
    L004077af:
            mov dword ptr [ecx*4 + gPed_personalities], ebp
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1cc
            ret
    L004077c3:
            push 0
            push 0x8c
            call FatalError
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1cc
            ret
    L004077dd:
            mov eax, dword ptr [edx*4 + gPed_forms]
            jmp L00406b6f
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
