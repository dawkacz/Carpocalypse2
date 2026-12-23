/* Original assembly of AddGroovidelics. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00476470
void C2_NAKED C2_HOOK_FASTCALL AddGroovidelics(FILE* pF, int pOwner, br_actor* pParent_actor, int pRef_offset, int pAllowed_to_be_absent) {
    __asm {
            sub esp, 0x208
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x74], edx
            mov dword ptr [esp + 0x84], ebx
            mov dword ptr [esp + 0x30], 1
            call PFfeof
            test eax, eax
            jne L0047711f
    L0047649c:
            call PossibleService
            lea edx, [esp + 0x118]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov esi, 0x655dac
            lea eax, [esp + 0x118]
    L004764bb:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004764df
            test cl, cl
            je L004764db
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004764df
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004764bb
    L004764db:
            xor eax, eax
            jmp L004764e4
    L004764df:
            sbb eax, eax
            sbb eax, -1
    L004764e4:
            test eax, eax
            je L0047711f
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            jne L00476547
            mov esi, 0x655da0
            lea eax, [esp + 0x118]
    L00476500:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00476524
            test cl, cl
            je L00476520
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00476524
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00476500
    L00476520:
            xor eax, eax
            jmp L00476529
    L00476524:
            sbb eax, eax
            sbb eax, -1
    L00476529:
            test eax, eax
            je L00476539
            push 0x3f
            call FatalError
            add esp, 4
            jmp L00476547
    L00476539:
            lea edx, [esp + 0x118]
            mov ecx, ebx
            call GetALineAndDontArgue
    L00476547:
            lea eax, [esp + 0x118]
            push 0x58f41c
            push eax
            mov dword ptr [esp + 0x38], 0
            call strtok
            mov ecx, dword ptr ds:[gGroovidelics_array_size]
            mov ebp, eax
            add esp, 8
            xor eax, eax
            test ecx, ecx
            mov dword ptr [esp + 0x10], ebp
            jle L00476595
            mov esi, dword ptr ds:[gGroovidelics_array]
            mov edx, esi
    L0047657e:
            cmp dword ptr [edx], 0xfffffc19
            je L0047712c
            inc eax
            add edx, 0x84
            cmp eax, ecx
            jl L0047657e
    L00476595:
            add ecx, 0x10
            push 0xdd
            push 0x84
            push ecx
            mov dword ptr ds:[gGroovidelics_array_size], ecx
            call BrMemCalloc
            mov esi, dword ptr ds:[gGroovidelics_array]
            add esp, 0xc
            test esi, esi
            mov ebp, eax
            je L0047662f
            mov edx, dword ptr ds:[gGroovidelics_array_size]
            mov edi, ebp
            lea eax, [edx - 0x10]
            mov ecx, eax
            shl ecx, 5
            add ecx, eax
            shl ecx, 2
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov eax, dword ptr ds:[gGroovidelics_array_size]
            mov edx, dword ptr ds:[gGroovidelics_array]
            add eax, -0x10
            mov ecx, ebp
            mov esi, eax
            sub ecx, edx
            shl esi, 5
            add esi, eax
            mov eax, offset gGroove_funk_bindings
            lea edi, [edx + esi*4]
    L00476601:
            mov esi, dword ptr [eax]
            cmp esi, edx
            jl L0047661c
            cmp esi, edi
            jge L0047661c
            mov ebx, ecx
            shr ebx, 2
            lea esi, [esi + ebx*4]
            mov ebx, dword ptr [esp + 0x84]
            mov dword ptr [eax], esi
    L0047661c:
            add eax, 8
            cmp eax, offset gFunk_temp_vertices
            jl L00476601
            push edx
            call BrMemFree
            add esp, 4
    L0047662f:
            mov dword ptr ds:[gGroovidelics_array], ebp
            xor eax, eax
    L00476637:
            mov ecx, dword ptr ds:[gGroovidelics_array_size]
            lea ecx, [eax + ecx - 0x10]
            mov edx, ecx
            shl edx, 5
            add edx, ecx
            mov ecx, dword ptr ds:[gGroovidelics_array]
            inc eax
            cmp eax, 0x10
            mov dword ptr [ecx + edx*4], 0xfffffc19
            jl L00476637
            mov edx, dword ptr ds:[gGroovidelics_array_size]
            mov ebp, dword ptr [esp + 0x10]
            lea eax, [edx - 0x10]
            mov edx, dword ptr ds:[gGroovidelics_array]
            mov ecx, eax
            shl ecx, 5
            add ecx, eax
            lea esi, [edx + ecx*4]
    L00476678:
            mov eax, dword ptr [esp + 0x74]
            mov ecx, dword ptr [esp + 0x21c]
            xor edi, edi
            mov edx, ebp
            mov dword ptr [esi], eax
            mov dword ptr [esi + 8], edi
            call DRActorFindRecurse
            cmp eax, edi
            mov dword ptr [esi + 0xc], eax
            jne L00476711
            cmp dword ptr [esp + 0x224], edi
            jne L004766b6
            cmp dword ptr ds:[gAusterity_mode], edi
            jne L004766b6
            push ebp
            push 0x41
            call FatalError
            add esp, 8
            jmp L00476711
    L004766b6:
            cmp dword ptr ds:[gGroove_by_proxy_actor], edi
            jne L00476709
            push edi
            push 1
            call BrActorAllocate
            add esp, 8
            mov ecx, 0x655d94
            mov dword ptr ds:[gGroove_by_proxy_actor], eax
            call LoadModel
            mov ecx, dword ptr ds:[gGroove_by_proxy_actor]
            mov dword ptr [ecx + 0x18], eax
            mov edx, dword ptr ds:[gGroove_by_proxy_actor]
            mov eax, dword ptr [edx + 0x18]
            push eax
            call BrModelAdd
            mov ecx, dword ptr ds:[gGroove_by_proxy_actor]
            mov edx, dword ptr ds:[gDont_render_actor]
            add esp, 4
            push ecx
            push edx
            call BrActorAdd
            add esp, 8
    L00476709:
            mov eax, dword ptr ds:[gGroove_by_proxy_actor]
            mov dword ptr [esi + 0xc], eax
    L00476711:
            push 3
            mov edx, offset gLollipop_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov edx, offset gGroove_nature_names
            mov ecx, ebx
            push 2
            mov dword ptr [esi + 0x10], eax
            call GetALineAndInterpretCommand
            mov edx, offset gGroove_path_names
            mov ecx, ebx
            push 2
            mov dword ptr [esi + 0x14], eax
            call GetALineAndInterpretCommand
            cmp eax, -1
            mov dword ptr [esi + 0x18], eax
            mov dword ptr [esi + 0x20], edi
            mov dword ptr [esi + 0x64], edi
            je L00476760
            push 7
            mov edx, offset gFunk_move_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x1c], eax
    L00476760:
            mov eax, dword ptr [esi + 0x18]
            sub eax, edi
            je L0047690d
            dec eax
            jne L00476a94
            lea ecx, [esp + 0x34]
            lea edx, [esp + 0x88]
            push ecx
            push edx
            lea edx, [esp + 0x4c]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x34]
            fcomp dword ptr ds:[0x58a118]
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x88]
            mov edx, dword ptr [esp + 0x34]
            mov dword ptr [esi + 0x30], eax
            mov dword ptr [esi + 0x34], ecx
            mov dword ptr [esi + 0x38], edx
            fnstsw ax
            test ah, 0x40
            je L004767ea
            fld dword ptr [esi + 0x3c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            je L004767ea
            fld dword ptr [esi + 0x40]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            je L004767ea
            mov eax, dword ptr [esi + 0xc]
            add eax, 0x50
            mov ecx, dword ptr [eax]
            mov dword ptr [esi + 0x38], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esi + 0x3c], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esi + 0x40], eax
    L004767ea:
            mov eax, dword ptr [esi + 0x1c]
            cmp eax, 3
            je L004768ae
            cmp eax, 4
            je L004768ae
            cmp eax, 6
            jne L00476878
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov ecx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x28], ecx
            add esp, 8
            lea edx, [esp + 0x98]
            mov ecx, ebx
            mov dword ptr [esp + 0x10], ebp
            call GetAString
            lea edi, [esp + 0x98]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L0047686d
    L00476846:
            mov cl, byte ptr [esp + edx + 0x98]
            xor eax, eax
    L0047684f:
            cmp cl, byte ptr [eax + 0x655d68]
            je L0047685f
            inc eax
            cmp eax, 7
            jl L0047684f
            jmp L00476863
    L0047685f:
            mov byte ptr [edx + ebp + 1], al
    L00476863:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L00476846
    L0047686d:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L004768ed
    L00476878:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004768a3
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x28]
            jmp L004768ed
    L004768a3:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x28]
            jmp L004768ed
    L004768ae:
            mov ecx, ebx
            lea ebp, [esi + 0x28]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x220]
            add edi, eax
            js L004768cd
            cmp edi, 0x5a0
            jl L004768d7
    L004768cd:
            push 0x48
            call FatalError
            add esp, 4
    L004768d7:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L004768ed:
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esi + 0x2c]
            push 3
            mov edx, 0x655bb8
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x3c], eax
            jmp L00476a94
    L0047690d:
            lea edx, [esp + 0x7c]
            lea eax, [esp + 0x4c]
            push edx
            push eax
            lea edx, [esp + 0x24]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            mov eax, dword ptr [esp + 0x7c]
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [esi + 0x40], eax
            mov dword ptr [esi + 0x38], ecx
            mov dword ptr [esi + 0x3c], edx
            fnstsw ax
            test ah, 0x40
            je L0047697f
            fld dword ptr [esi + 0x3c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            je L0047697f
            fld dword ptr [esi + 0x40]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            je L0047697f
            mov ecx, dword ptr [esi + 0xc]
            add ecx, 0x50
            mov edx, dword ptr [ecx]
            mov dword ptr [esi + 0x38], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [esi + 0x3c], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esi + 0x40], ecx
    L0047697f:
            mov eax, dword ptr [esi + 0x1c]
            cmp eax, 3
            je L00476a43
            cmp eax, 4
            je L00476a43
            cmp eax, 6
            jne L00476a0d
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov edx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x28], edx
            add esp, 8
            lea edx, [esp + 0xf8]
            mov ecx, ebx
            mov dword ptr [esp + 0x10], ebp
            call GetAString
            lea edi, [esp + 0xf8]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L00476a02
    L004769db:
            mov cl, byte ptr [esp + edx + 0xf8]
            xor eax, eax
    L004769e4:
            cmp cl, byte ptr [eax + 0x655d68]
            je L004769f4
            inc eax
            cmp eax, 7
            jl L004769e4
            jmp L004769f8
    L004769f4:
            mov byte ptr [edx + ebp + 1], al
    L004769f8:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L004769db
    L00476a02:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L00476a82
    L00476a0d:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00476a38
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x28]
            jmp L00476a82
    L00476a38:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x28]
            jmp L00476a82
    L00476a43:
            mov ecx, ebx
            lea ebp, [esi + 0x28]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x220]
            add edi, eax
            js L00476a62
            cmp edi, 0x5a0
            jl L00476a6c
    L00476a62:
            push 0x48
            call FatalError
            add esp, 4
    L00476a6c:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00476a82:
            lea edx, [esi + 0x34]
            lea eax, [esi + 0x30]
            push edx
            push eax
            lea edx, [esi + 0x2c]
            mov ecx, ebx
            call GetThreeFloats
    L00476a94:
            push 4
            mov edx, offset gGroove_object_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [esi + 0x5c], eax
            add ecx, 0x50
            lea edx, [esi + 0x50]
            cmp eax, -1
            mov edi, dword ptr [ecx]
            mov dword ptr [edx], edi
            mov edi, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], edi
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            je L00476ad4
            push 7
            mov edx, offset gFunk_move_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x60], eax
    L00476ad4:
            mov eax, dword ptr [esi + 0x5c]
            cmp eax, 3
            ja L00477110
            jmp dword ptr [eax*4 + 0x477150]
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 3
            je L00476bab
            cmp eax, 4
            je L00476bab
            cmp eax, 6
            jne L00476b75
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov edx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x6c], edx
            add esp, 8
            lea edx, [esp + 0xb8]
            mov ecx, ebx
            mov dword ptr [esp + 0x10], ebp
            call GetAString
            lea edi, [esp + 0xb8]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L00476b6a
    L00476b43:
            mov cl, byte ptr [esp + edx + 0xb8]
            xor eax, eax
    L00476b4c:
            cmp cl, byte ptr [eax + 0x655d68]
            je L00476b5c
            inc eax
            cmp eax, 7
            jl L00476b4c
            jmp L00476b60
    L00476b5c:
            mov byte ptr [edx + ebp + 1], al
    L00476b60:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L00476b43
    L00476b6a:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L00476bea
    L00476b75:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00476ba0
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x6c]
            jmp L00476bea
    L00476ba0:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x6c]
            jmp L00476bea
    L00476bab:
            mov ecx, ebx
            lea ebp, [esi + 0x6c]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x220]
            add edi, eax
            js L00476bca
            cmp edi, 0x5a0
            jl L00476bd4
    L00476bca:
            push 0x48
            call FatalError
            add esp, 4
    L00476bd4:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00476bea:
            lea edx, [esp + 0x5c]
            lea eax, [esp + 0x8c]
            push edx
            push eax
            lea edx, [esp + 0x5c]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x8c]
            mov eax, dword ptr [esp + 0x5c]
            mov dword ptr [esi + 0x44], ecx
            mov dword ptr [esi + 0x48], edx
            push 3
            mov edx, 0x655bb8
            mov ecx, ebx
            mov dword ptr [esi + 0x4c], eax
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x70], eax
            jmp L00477110
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 3
            je L00476cf4
            cmp eax, 4
            je L00476cf4
            cmp eax, 6
            jne L00476cbe
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov ecx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x6c], ecx
            add esp, 8
            lea edx, [esp + 0xd8]
            mov ecx, ebx
            mov dword ptr [esp + 0x10], ebp
            call GetAString
            lea edi, [esp + 0xd8]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L00476cb3
    L00476c8c:
            mov cl, byte ptr [esp + edx + 0xd8]
            xor eax, eax
    L00476c95:
            cmp cl, byte ptr [eax + 0x655d68]
            je L00476ca5
            inc eax
            cmp eax, 7
            jl L00476c95
            jmp L00476ca9
    L00476ca5:
            mov byte ptr [edx + ebp + 1], al
    L00476ca9:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L00476c8c
    L00476cb3:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L00476d33
    L00476cbe:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00476ce9
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x6c]
            jmp L00476d33
    L00476ce9:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x6c]
            jmp L00476d33
    L00476cf4:
            mov ecx, ebx
            lea ebp, [esi + 0x6c]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x220]
            add edi, eax
            js L00476d13
            cmp edi, 0x5a0
            jl L00476d1d
    L00476d13:
            push 0x48
            call FatalError
            add esp, 4
    L00476d1d:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00476d33:
            lea edx, [esp + 0x94]
            lea eax, [esp + 0x64]
            push edx
            push eax
            lea edx, [esp + 0x40]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x64]
            mov eax, dword ptr [esp + 0x94]
            mov dword ptr [esi + 0x44], ecx
            mov dword ptr [esi + 0x48], edx
            push 3
            mov edx, 0x655bb8
            mov ecx, ebx
            mov dword ptr [esi + 0x4c], eax
            call GetALineAndInterpretCommand
            mov ecx, ebx
            mov dword ptr [esi + 0x78], eax
            call GetAScalar
            fstp dword ptr [esi + 0x70]
            jmp L00477110
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 3
            je L00476e36
            cmp eax, 4
            je L00476e36
            lea ecx, [esp + 0x18]
            lea edx, [esp + 0x20]
            push ecx
            push edx
            lea edx, [esp + 0x30]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00476dca
            fld dword ptr [esp + 0x28]
            fdivr qword ptr ds:[0x58a128]
            jmp L00476dd0
    L00476dca:
            fld qword ptr ds:[0x58a130]
    L00476dd0:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr ds:[0x58a118]
            fstp dword ptr [esi + 0x6c]
            fnstsw ax
            test ah, 0x40
            jne L00476df0
            fld dword ptr [esp + 0x20]
            fdivr qword ptr ds:[0x58a128]
            jmp L00476df6
    L00476df0:
            fld qword ptr ds:[0x58a130]
    L00476df6:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            fstp dword ptr ds:[0x688b28]
            fnstsw ax
            test ah, 0x40
            jne L00476e28
            fld dword ptr [esp + 0x18]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x74]
            jmp L00476f14
    L00476e28:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x74]
            jmp L00476f14
    L00476e36:
            lea eax, [esp + 0x3c]
            lea ecx, [esp + 0x90]
            push eax
            push ecx
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetThreeInts
            mov eax, dword ptr [esp + 0x6c]
            test eax, eax
            jl L00476e8f
            mov edx, dword ptr [esp + 0x220]
            lea ebp, [esi + 0x6c]
            lea edi, [eax + edx]
            test edi, edi
            jl L00476e6f
            cmp edi, 0x5a0
            jl L00476e79
    L00476e6f:
            push 0x48
            call FatalError
            add esp, 4
    L00476e79:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00476e8f:
            mov eax, dword ptr [esp + 0x90]
            test eax, eax
            jl L00476ed3
            mov ecx, dword ptr [esp + 0x220]
            lea ebp, [esi + 0x70]
            lea edi, [eax + ecx]
            test edi, edi
            jl L00476eb3
            cmp edi, 0x5a0
            jl L00476ebd
    L00476eb3:
            push 0x48
            call FatalError
            add esp, 4
    L00476ebd:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00476ed3:
            mov eax, dword ptr [esp + 0x3c]
            test eax, eax
            jl L00476f14
            mov edx, dword ptr [esp + 0x220]
            lea ebp, [esi + 0x74]
            lea edi, [eax + edx]
            test edi, edi
            jl L00476ef4
            cmp edi, 0x5a0
            jl L00476efe
    L00476ef4:
            push 0x48
            call FatalError
            add esp, 4
    L00476efe:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00476f14:
            lea eax, [esp + 0x50]
            lea ecx, [esp + 0x48]
            push eax
            push ecx
            lea edx, [esp + 0x48]
            mov ecx, ebx
            call GetThreeFloats
            mov edx, dword ptr [esp + 0x40]
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esi + 0x44], edx
            mov dword ptr [esi + 0x48], eax
            jmp L004770f8
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 3
            je L00476ff3
            cmp eax, 4
            je L00476ff3
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x2c]
            push ecx
            push edx
            lea edx, [esp + 0x2c]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x24]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00476f87
            fld dword ptr [esp + 0x24]
            fdivr qword ptr ds:[0x58a128]
            jmp L00476f8d
    L00476f87:
            fld qword ptr ds:[0x58a130]
    L00476f8d:
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr ds:[0x58a118]
            fstp dword ptr [esi + 0x6c]
            fnstsw ax
            test ah, 0x40
            jne L00476fad
            fld dword ptr [esp + 0x2c]
            fdivr qword ptr ds:[0x58a128]
            jmp L00476fb3
    L00476fad:
            fld qword ptr ds:[0x58a130]
    L00476fb3:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr ds:[0x58a118]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            fstp dword ptr ds:[0x688b28]
            fnstsw ax
            test ah, 0x40
            jne L00476fe5
            fld dword ptr [esp + 0x14]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x74]
            jmp L004770cb
    L00476fe5:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x74]
            jmp L004770cb
    L00476ff3:
            lea eax, [esp + 0x68]
            lea ecx, [esp + 0x60]
            push eax
            push ecx
            lea edx, [esp + 0x60]
            mov ecx, ebx
            call GetThreeInts
            mov eax, dword ptr [esp + 0x58]
            test eax, eax
            jl L00477049
            mov edx, dword ptr [esp + 0x220]
            lea ebp, [esi + 0x6c]
            lea edi, [eax + edx]
            test edi, edi
            jl L00477029
            cmp edi, 0x5a0
            jl L00477033
    L00477029:
            push 0x48
            call FatalError
            add esp, 4
    L00477033:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00477049:
            mov eax, dword ptr [esp + 0x60]
            test eax, eax
            jl L0047708a
            mov ecx, dword ptr [esp + 0x220]
            lea ebp, [esi + 0x70]
            lea edi, [eax + ecx]
            test edi, edi
            jl L0047706a
            cmp edi, 0x5a0
            jl L00477074
    L0047706a:
            push 0x48
            call FatalError
            add esp, 4
    L00477074:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L0047708a:
            mov eax, dword ptr [esp + 0x68]
            test eax, eax
            jl L004770cb
            mov edx, dword ptr [esp + 0x220]
            lea ebp, [esi + 0x74]
            lea edi, [eax + edx]
            test edi, edi
            jl L004770ab
            cmp edi, 0x5a0
            jl L004770b5
    L004770ab:
            push 0x48
            call FatalError
            add esp, 4
    L004770b5:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L004770cb:
            lea eax, [esp + 0x80]
            lea ecx, [esp + 0x78]
            push eax
            push ecx
            lea edx, [esp + 0x78]
            mov ecx, ebx
            call GetThreeFloats
            mov edx, dword ptr [esp + 0x70]
            mov eax, dword ptr [esp + 0x78]
            mov ecx, dword ptr [esp + 0x80]
            mov dword ptr [esi + 0x44], edx
            mov dword ptr [esi + 0x48], eax
    L004770f8:
            lea edx, [esi + 0x80]
            lea eax, [esi + 0x7c]
            mov dword ptr [esi + 0x4c], ecx
            push edx
            push eax
            lea edx, [esi + 0x78]
            mov ecx, ebx
            call GetThreeFloatPercents
    L00477110:
            mov ecx, ebx
            call PFfeof
            test eax, eax
            je L0047649c
    L0047711f:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x208
            ret 0xc
    L0047712c:
            mov edx, eax
            mov ecx, 0x21
            shl edx, 5
            add edx, eax
            shl edx, 2
            xor eax, eax
            lea edi, [esi + edx]
            rep stosd
            mov ecx, dword ptr ds:[gGroovidelics_array]
            lea esi, [ecx + edx]
            jmp L00476678
            _emit 0xe7
            _emit 0x6a
            _emit 0x47
            _emit 0x00
            _emit 0x30
            _emit 0x6c
            _emit 0x47
            _emit 0x00
            _emit 0x83
            _emit 0x6d
            _emit 0x47
            _emit 0x00
            _emit 0x40
            _emit 0x6f
            _emit 0x47
            _emit 0x00
    }
}
