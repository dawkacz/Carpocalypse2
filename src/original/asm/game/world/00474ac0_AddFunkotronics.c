/* Original assembly of AddFunkotronics. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00474ac0
void C2_NAKED C2_HOOK_FASTCALL AddFunkotronics(FILE* pF, int pOwner, int pRef_offset, tCar_crush_buffer* pCar_crush_datas) {
    __asm {
            sub esp, 0x270
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            push 0x80
            mov dword ptr [esp + 0xc4], edx
            push 0x5dc0
            mov dword ptr [esp + 0x20], ebx
            mov edi, 1
            call BrMemAllocate
            add esp, 8
            mov ecx, ebx
            mov dword ptr ds:[gFunk_temp_vertices], eax
            call PFfeof
            test eax, eax
            jne L0047616e
            jmp L00474b0f
    L00474b04:
            mov edi, dword ptr [esp + 0xa8]
            mov ebx, dword ptr [esp + 0x18]
    L00474b0f:
            call PossibleService
            lea edx, [esp + 0x180]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov esi, 0x655d88
            lea eax, [esp + 0x180]
    L00474b2e:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00474b52
            test cl, cl
            je L00474b4e
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00474b52
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00474b2e
    L00474b4e:
            xor eax, eax
            jmp L00474b57
    L00474b52:
            sbb eax, eax
            sbb eax, -1
    L00474b57:
            test eax, eax
            je L0047616e
            test edi, edi
            jne L00474bb6
            mov esi, 0x655d7c
            lea eax, [esp + 0x180]
    L00474b6f:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00474b93
            test cl, cl
            je L00474b8f
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00474b93
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00474b6f
    L00474b8f:
            xor eax, eax
            jmp L00474b98
    L00474b93:
            sbb eax, eax
            sbb eax, -1
    L00474b98:
            test eax, eax
            je L00474ba8
            push 0x3e
            call FatalError
            add esp, 4
            jmp L00474bb6
    L00474ba8:
            lea edx, [esp + 0x180]
            mov ecx, ebx
            call GetALineAndDontArgue
    L00474bb6:
            lea eax, [esp + 0x180]
            push 0x58f41c
            push eax
            mov dword ptr [esp + 0xb0], 0
            call strtok
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr ds:[gFunkotronics_array_size]
            add esp, 8
            xor ecx, ecx
            test eax, eax
            jle L00474c04
            mov esi, dword ptr ds:[gFunkotronics_array]
            mov edx, esi
    L00474bed:
            cmp dword ptr [edx], 0xfffffc19
            je L0047618a
            inc ecx
            add edx, 0x158
            cmp ecx, eax
            jl L00474bed
    L00474c04:
            add eax, 0x10
            push 0xdc
            push 0x158
            push eax
            mov dword ptr ds:[gFunkotronics_array_size], eax
            call BrMemCalloc
            mov esi, dword ptr ds:[gFunkotronics_array]
            add esp, 0xc
            test esi, esi
            mov ebp, eax
            je L00474ca3
            mov ecx, dword ptr ds:[gFunkotronics_array_size]
            mov edi, ebp
            add ecx, -0x10
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea ecx, [ecx + edx*2]
            mov edx, ebp
            shl ecx, 3
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr ds:[gFunkotronics_array_size]
            mov esi, dword ptr ds:[gFunkotronics_array]
            add ecx, -0x10
            sub edx, esi
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, offset gGroove_funk_bindings
            lea edi, [esi + ecx*8]
    L00474c7c:
            mov ecx, dword ptr [eax]
            cmp ecx, esi
            jl L00474c90
            cmp ecx, edi
            jge L00474c90
            mov ebx, edx
            shr ebx, 2
            lea ecx, [ecx + ebx*4]
            mov dword ptr [eax], ecx
    L00474c90:
            add eax, 8
            cmp eax, offset gFunk_temp_vertices
            jl L00474c7c
            push esi
            call BrMemFree
            add esp, 4
    L00474ca3:
            mov dword ptr ds:[gFunkotronics_array], ebp
            xor edx, edx
    L00474cab:
            mov eax, dword ptr ds:[gFunkotronics_array_size]
            lea ecx, [edx + eax - 0x10]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            inc edx
            cmp edx, 0x10
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr ds:[gFunkotronics_array]
            mov dword ptr [eax + ecx*8], 0xfffffc19
            jl L00474cab
            mov ecx, dword ptr ds:[gFunkotronics_array_size]
            mov ebx, dword ptr [esp + 0x18]
            add ecx, -0x10
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr ds:[gFunkotronics_array]
            lea esi, [ecx + eax*8]
    L00474cf6:
            mov eax, dword ptr [esp + 0x288]
            mov edx, dword ptr [esp + 0xc0]
            test eax, eax
            mov dword ptr [esi], edx
            je L00474e07
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x14], 0
            test ecx, ecx
            jle L00474dfe
            add eax, 4
            mov dword ptr [esp + 0x10], eax
    L00474d27:
            mov ecx, dword ptr [eax]
            test ecx, ecx
            mov dword ptr [esp + 0x1c], ecx
            je L00474dd3
            xor eax, eax
            xor ebp, ebp
            mov ax, word ptr [ecx + 0x38]
            test eax, eax
            mov dword ptr [esp + 0xa4], eax
            jle L00474dd3
            mov edx, dword ptr [ecx + 0x3c]
    L00474d4f:
            mov edi, dword ptr [esp + 0x20]
            mov eax, edx
    L00474d55:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [edi]
            jne L00474d79
            test cl, cl
            je L00474d75
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [edi + 1]
            jne L00474d79
            add eax, 2
            add edi, 2
            test cl, cl
            jne L00474d55
    L00474d75:
            xor eax, eax
            jmp L00474d7e
    L00474d79:
            sbb eax, eax
            sbb eax, -1
    L00474d7e:
            test eax, eax
            je L00474d97
            mov eax, dword ptr [esp + 0xa4]
            inc ebp
            add edx, 0x7c
            cmp ebp, eax
            jl L00474d4f
            mov ebx, dword ptr [esp + 0x18]
            jmp L00474dd3
    L00474d97:
            mov eax, dword ptr ds:[gFunkotronics_array]
            mov edx, esi
            sub edx, eax
            mov eax, 0x2fa0be83
            imul edx
            mov edi, dword ptr [esp + 0x1c]
            mov ecx, ebp
            sar edx, 6
            shl ecx, 5
            mov eax, edx
            sub ecx, ebp
            shr eax, 0x1f
            shl ecx, 2
            add edx, eax
            mov eax, dword ptr [edi + 0x3c]
            mov ebx, dword ptr [esp + 0x18]
            mov dword ptr [eax + ecx + 0x40], edx
            mov edx, dword ptr [edi + 0x3c]
            mov ecx, dword ptr [edx + ecx + 0x44]
            jmp L00474dd5
    L00474dd3:
            xor ecx, ecx
    L00474dd5:
            test ecx, ecx
            jne L00474e00
            mov edx, dword ptr [esp + 0x288]
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x10]
            inc ecx
            mov edi, dword ptr [edx]
            add eax, 4
            cmp ecx, edi
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x10], eax
            jl L00474d27
    L00474dfe:
            xor ecx, ecx
    L00474e00:
            test ecx, ecx
            mov dword ptr [esi + 8], ecx
            jne L00474e26
    L00474e07:
            mov edi, dword ptr [esp + 0x20]
            push edi
            call BrMaterialFind
            add esp, 4
            mov dword ptr [esi + 8], eax
            test eax, eax
            jne L00474e26
            push edi
            push 0x40
            call FatalError
            add esp, 8
    L00474e26:
            xor edi, edi
            push 0x58f41c
            push edi
            call strtok
            add esp, 8
            cmp eax, edi
            je L00474e87
            mov edi, 0x655d70
    L00474e3f:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [edi]
            jne L00474e63
            test cl, cl
            je L00474e5f
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [edi + 1]
            jne L00474e63
            add eax, 2
            add edi, 2
            test cl, cl
            jne L00474e3f
    L00474e5f:
            xor eax, eax
            jmp L00474e68
    L00474e63:
            sbb eax, eax
            sbb eax, -1
    L00474e68:
            xor edi, edi
            cmp eax, edi
            jne L00474e87
            mov eax, dword ptr [esi + 8]
            mov eax, dword ptr [eax + 4]
            cmp eax, edi
            je L00474e87
            push eax
            call BrResFree
            mov ecx, dword ptr [esi + 8]
            add esp, 4
            mov dword ptr [ecx + 4], edi
    L00474e87:
            push 4
            mov edx, offset gFunk_nature_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            cmp eax, 1
            mov dword ptr [esi + 0xc], eax
            mov dword ptr [esi + 0x150], edi
            mov dword ptr [esi + 0x154], edi
            jne L00474ef8
            mov ecx, dword ptr ds:[gUniverse_actor]
            push esi
            push offset CalcProximities
            xor edx, edx
            call DRActorEnumRecurseWithMat
            mov eax, dword ptr [esi + 0x150]
            push 0xce
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            shl eax, 2
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [esi + 0x154], eax
            mov dword ptr [esi + 0x150], edi
            mov ecx, dword ptr ds:[gUniverse_actor]
            push esi
            push offset AddProximities
            xor edx, edx
            call DRActorEnumRecurseWithMat
    L00474ef8:
            push 5
            mov edx, offset gFunk_type_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov edx, dword ptr [esi + 4]
            mov dword ptr [esi + 0x10], eax
            and edx, 0xfffffffe
            cmp eax, -1
            mov dword ptr [esi + 4], edx
            je L00474f28
            push 7
            mov edx, offset gFunk_move_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x14], eax
    L00474f28:
            mov eax, dword ptr [esi + 0x10]
            cmp eax, 4
            ja L00475577
            jmp dword ptr [eax*4 + 0x4761b4]
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 3
            je L00475008
            cmp eax, 4
            je L00475008
            cmp eax, 6
            jne L00474fcc
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov ecx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x18], ecx
            add esp, 8
            lea edx, [esp + 0x100]
            mov ecx, ebx
            mov dword ptr [esp + 0x1c], ebp
            call GetAString
            lea edi, [esp + 0x100]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L00474fbe
    L00474f97:
            mov cl, byte ptr [esp + edx + 0x100]
            xor eax, eax
    L00474fa0:
            cmp cl, byte ptr [eax + 0x655d68]
            je L00474fb0
            inc eax
            cmp eax, 7
            jl L00474fa0
            jmp L00474fb4
    L00474fb0:
            mov byte ptr [edx + ebp + 1], al
    L00474fb4:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L00474f97
    L00474fbe:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L00475577
    L00474fcc:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00474ffa
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x18]
            jmp L00475577
    L00474ffa:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x18]
            jmp L00475577
    L00475008:
            mov ecx, ebx
            lea ebp, [esi + 0x18]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x284]
            add edi, eax
            js L00475557
            cmp edi, 0x5a0
            jl L00475561
            jmp L00475557
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 3
            je L004750f8
            cmp eax, 4
            je L004750f8
            cmp eax, 6
            jne L004750c2
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov edx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x18], edx
            add esp, 8
            lea edx, [esp + 0x140]
            mov ecx, ebx
            mov dword ptr [esp + 0x1c], ebp
            call GetAString
            lea edi, [esp + 0x140]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L004750b7
    L00475090:
            mov cl, byte ptr [esp + edx + 0x140]
            xor eax, eax
    L00475099:
            cmp cl, byte ptr [eax + 0x655d68]
            je L004750a9
            inc eax
            cmp eax, 7
            jl L00475099
            jmp L004750ad
    L004750a9:
            mov byte ptr [edx + ebp + 1], al
    L004750ad:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L00475090
    L004750b7:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L00475137
    L004750c2:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004750ed
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x18]
            jmp L00475137
    L004750ed:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x18]
            jmp L00475137
    L004750f8:
            mov ecx, ebx
            lea ebp, [esi + 0x18]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x284]
            add edi, eax
            js L00475117
            cmp edi, 0x5a0
            jl L00475121
    L00475117:
            push 0x48
            call FatalError
            add esp, 4
    L00475121:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00475137:
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esi + 0x24]
            lea eax, [esp + 0x6c]
            lea edx, [esp + 0x78]
            push eax
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x78]
            fmul dword ptr ds:[0x58a138]
            fxch st(1)
            fmul dword ptr ds:[0x58a138]
            fxch st(1)
            fstp dword ptr [esi + 0x1c]
            fstp dword ptr [esi + 0x20]
            jmp L00475577
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 3
            je L004751f4
            cmp eax, 4
            je L004751f4
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x5c]
            push ecx
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x5c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004751ae
            fld dword ptr [esp + 0x5c]
            fdivr qword ptr ds:[0x58a128]
            jmp L004751b4
    L004751ae:
            fld qword ptr ds:[0x58a130]
    L004751b4:
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr ds:[0x58a118]
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fstp dword ptr ds:[0x688b28]
            fnstsw ax
            test ah, 0x40
            jne L004751e6
            fld dword ptr [esp + 0x2c]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x1c]
            jmp L00475291
    L004751e6:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x1c]
            jmp L00475291
    L004751f4:
            lea edx, [esp + 0xb8]
            mov ecx, ebx
            push edx
            lea edx, [esp + 0x84]
            call GetPairOfInts
            mov eax, dword ptr [esp + 0x80]
            cmp eax, edi
            jl L0047524e
            mov ecx, dword ptr [esp + 0x284]
            lea ebp, [esi + 0x18]
            lea edi, [eax + ecx]
            test edi, edi
            jl L0047522e
            cmp edi, 0x5a0
            jl L00475238
    L0047522e:
            push 0x48
            call FatalError
            add esp, 4
    L00475238:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L0047524e:
            mov edi, dword ptr [esp + 0xb8]
            test edi, edi
            jl L00475291
            mov edx, dword ptr [esp + 0x284]
            lea ebp, [esi + 0x1c]
            add edi, edx
            test edi, edi
            jl L00475271
            cmp edi, 0x5a0
            jl L0047527b
    L00475271:
            push 0x48
            call FatalError
            add esp, 4
    L0047527b:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00475291:
            lea ebp, [esi + 0x2c]
            lea edi, [esi + 0x28]
            push ebp
            mov edx, edi
            mov ecx, ebx
            call GetPairOfFloatPercents
            lea eax, [esp + 0xc8]
            lea edx, [esp + 0x88]
            push eax
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x88]
            fmul dword ptr ds:[0x58a138]
            cmp dword ptr [esi + 0x14], 3
            fstp dword ptr [esi + 0x20]
            fld dword ptr [esp + 0xc8]
            fmul dword ptr ds:[0x58a138]
            fstp dword ptr [esi + 0x24]
            je L00475577
            jmp L00475413
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 3
            je L00475366
            cmp eax, 4
            je L00475366
            lea ecx, [esp + 0x34]
            lea edx, [esp + 0x38]
            push ecx
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x38]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00475320
            fld dword ptr [esp + 0x38]
            fdivr qword ptr ds:[0x58a128]
            jmp L00475326
    L00475320:
            fld qword ptr ds:[0x58a130]
    L00475326:
            fld dword ptr [esp + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fld dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fstp dword ptr ds:[0x688b28]
            fnstsw ax
            test ah, 0x40
            jne L00475358
            fld dword ptr [esp + 0x34]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x1c]
            jmp L00475403
    L00475358:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x1c]
            jmp L00475403
    L00475366:
            lea edx, [esp + 0xcc]
            mov ecx, ebx
            push edx
            lea edx, [esp + 0x94]
            call GetPairOfInts
            mov eax, dword ptr [esp + 0x90]
            cmp eax, edi
            jl L004753c0
            mov ecx, dword ptr [esp + 0x284]
            lea ebp, [esi + 0x18]
            lea edi, [eax + ecx]
            test edi, edi
            jl L004753a0
            cmp edi, 0x5a0
            jl L004753aa
    L004753a0:
            push 0x48
            call FatalError
            add esp, 4
    L004753aa:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L004753c0:
            mov edi, dword ptr [esp + 0xcc]
            test edi, edi
            jl L00475403
            mov edx, dword ptr [esp + 0x284]
            lea ebp, [esi + 0x1c]
            add edi, edx
            test edi, edi
            jl L004753e3
            cmp edi, 0x5a0
            jl L004753ed
    L004753e3:
            push 0x48
            call FatalError
            add esp, 4
    L004753ed:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00475403:
            lea ebp, [esi + 0x24]
            lea edi, [esi + 0x20]
            push ebp
            mov edx, edi
            mov ecx, ebx
            call GetPairOfFloatPercents
    L00475413:
            cmp dword ptr [esi + 0x14], 3
            je L00475577
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            je L0047543a
            mov dword ptr [esi + 0x18], 0x3f800000
            mov dword ptr [edi], 0
    L0047543a:
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            je L00475577
            mov dword ptr [esi + 0x1c], 0x3f800000
            jmp L00475570
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 3
            je L004754da
            cmp eax, 4
            je L004754da
            lea eax, [esp + 0x30]
            lea edx, [esp + 0x40]
            push eax
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x40]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00475494
            fld dword ptr [esp + 0x40]
            fdivr qword ptr ds:[0x58a128]
            jmp L0047549a
    L00475494:
            fld qword ptr ds:[0x58a130]
    L0047549a:
            fld dword ptr [esp + 0x30]
            fcomp dword ptr ds:[0x58a118]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            fstp dword ptr ds:[0x688b28]
            fnstsw ax
            test ah, 0x40
            jne L004754cc
            fld dword ptr [esp + 0x30]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x1c]
            jmp L00475577
    L004754cc:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x1c]
            jmp L00475577
    L004754da:
            lea ecx, [esp + 0xc4]
            lea edx, [esp + 0x98]
            push ecx
            mov ecx, ebx
            call GetPairOfInts
            mov eax, dword ptr [esp + 0x98]
            cmp eax, edi
            jl L00475534
            mov edx, dword ptr [esp + 0x284]
            lea ebp, [esi + 0x18]
            lea edi, [eax + edx]
            test edi, edi
            jl L00475514
            cmp edi, 0x5a0
            jl L0047551e
    L00475514:
            push 0x48
            call FatalError
            add esp, 4
    L0047551e:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00475534:
            mov edi, dword ptr [esp + 0xc4]
            test edi, edi
            jl L00475577
            mov eax, dword ptr [esp + 0x284]
            lea ebp, [esi + 0x1c]
            add edi, eax
            test edi, edi
            jl L00475557
            cmp edi, 0x5a0
            jl L00475561
    L00475557:
            push 0x48
            call FatalError
            add esp, 4
    L00475561:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
    L00475570:
            mov dword ptr [ebp], 0
    L00475577:
            push 7
            mov edx, offset gFunk_move_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            cmp eax, -1
            mov dword ptr [esi + 0x30], eax
            je L00475721
            cmp eax, 3
            je L00475652
            cmp eax, 4
            je L00475652
            cmp eax, 6
            jne L0047561c
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov ecx, eax
            mov ebp, eax
            mov dword ptr [esi + 0x34], ecx
            add esp, 8
            lea edx, [esp + 0x160]
            mov ecx, ebx
            mov dword ptr [esp + 0x1c], ebp
            call GetAString
            lea edi, [esp + 0x160]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L00475611
    L004755ea:
            mov cl, byte ptr [esp + edx + 0x160]
            xor eax, eax
    L004755f3:
            cmp cl, byte ptr [eax + 0x655d68]
            je L00475603
            inc eax
            cmp eax, 7
            jl L004755f3
            jmp L00475607
    L00475603:
            mov byte ptr [edx + ebp + 1], al
    L00475607:
            xor eax, eax
            inc edx
            mov al, byte ptr [ebp]
            cmp edx, eax
            jl L004755ea
    L00475611:
            mov ecx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], ecx
            jmp L00475691
    L0047561c:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00475647
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x34]
            jmp L00475691
    L00475647:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x34]
            jmp L00475691
    L00475652:
            mov ecx, ebx
            lea ebp, [esi + 0x34]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x284]
            add edi, eax
            js L00475671
            cmp edi, 0x5a0
            jl L0047567b
    L00475671:
            push 0x48
            call FatalError
            add esp, 4
    L0047567b:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L00475691:
            lea edx, [esp + 0x44]
            lea eax, [esp + 0x50]
            push edx
            push eax
            lea edx, [esp + 0x50]
            mov ecx, ebx
            call GetThreeFloatPercents
            lea ecx, [esp + 0x3c]
            lea edx, [esp + 0x58]
            push ecx
            push edx
            lea edx, [esp + 0x68]
            mov ecx, ebx
            call GetThreeFloatPercents
            fld dword ptr [esp + 0x60]
            fadd dword ptr [esp + 0x48]
            fmul dword ptr ds:[0x58a13c]
            fstp dword ptr [esi + 0x38]
            fld dword ptr [esp + 0x58]
            fadd dword ptr [esp + 0x50]
            fmul dword ptr ds:[0x58a13c]
            fstp dword ptr [esi + 0x40]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x44]
            fmul dword ptr ds:[0x58a13c]
            fstp dword ptr [esi + 0x48]
            fld dword ptr [esp + 0x60]
            fsub dword ptr [esp + 0x48]
            fmul dword ptr ds:[0x58a13c]
            fstp dword ptr [esi + 0x3c]
            fld dword ptr [esp + 0x58]
            fsub dword ptr [esp + 0x50]
            fmul dword ptr ds:[0x58a13c]
            fstp dword ptr [esi + 0x44]
            fld dword ptr [esp + 0x3c]
            fsub dword ptr [esp + 0x44]
            fmul dword ptr ds:[0x58a13c]
            fstp dword ptr [esi + 0x4c]
    L00475721:
            push 4
            mov edx, offset gFunk_anim_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            cmp eax, -1
            mov dword ptr [esi + 0x50], eax
            je L00475752
            cmp eax, 3
            je L00475752
            cmp eax, 2
            je L00475752
            push 2
            mov edx, offset gTime_mode_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov dword ptr [esi + 0x54], eax
    L00475752:
            cmp dword ptr [esi + 0x50], 1
            jne L00475776
            mov eax, dword ptr ds:[gAusterity_mode]
            test eax, eax
            je L00475776
            lea edx, [esp + 0x180]
            mov ecx, ebx
            mov dword ptr [esi + 0x50], 0xffffffff
            call GetALineAndDontArgue
    L00475776:
            mov eax, dword ptr [esi + 0x50]
            mov dword ptr [esi + 0x58], 0
            cmp eax, 3
            ja L0047615d
            jmp dword ptr [eax*4 + 0x4761c8]
            mov ebx, dword ptr [esp + 0x18]
            push 7
            mov edx, offset gFunk_move_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            cmp eax, 3
            mov dword ptr [esi + 0x5c], eax
            je L00475864
            cmp eax, 4
            je L00475864
            cmp eax, 6
            jne L0047582e
            push 0xdc
            push 0x28
            call BrMemAllocate
            mov ebp, eax
            add esp, 8
            lea edx, [esp + 0x120]
            mov ecx, ebx
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esi + 0x60], eax
            call GetAString
            lea edi, [esp + 0x120]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test cl, cl
            mov byte ptr [ebp], cl
            jbe L00475823
    L004757fc:
            mov cl, byte ptr [esp + edx + 0x120]
            xor eax, eax
    L00475805:
            cmp cl, byte ptr [eax + 0x655d68]
            je L00475815
            inc eax
            cmp eax, 7
            jl L00475805
            jmp L00475819
    L00475815:
            mov byte ptr [edx + ebp + 1], al
    L00475819:
            xor ecx, ecx
            inc edx
            mov cl, byte ptr [ebp]
            cmp edx, ecx
            jl L004757fc
    L00475823:
            mov edx, dword ptr ds:[gCurrent_car_spec]
            mov dword ptr [ebp + 0x24], edx
            jmp L004758a3
    L0047582e:
            mov ecx, ebx
            call GetAScalar
            fst dword ptr ds:[0x688b28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00475859
            fld dword ptr ds:[0x688b28]
            fdivr qword ptr ds:[0x58a128]
            fstp dword ptr [esi + 0x60]
            jmp L004758a3
    L00475859:
            fld qword ptr ds:[0x58a130]
            fstp dword ptr [esi + 0x60]
            jmp L004758a3
    L00475864:
            mov ecx, ebx
            lea ebp, [esi + 0x60]
            call GetAnInt
            mov edi, eax
            mov eax, dword ptr [esp + 0x284]
            add edi, eax
            js L00475883
            cmp edi, 0x5a0
            jl L0047588d
    L00475883:
            push 0x48
            call FatalError
            add esp, 4
    L0047588d:
            mov dword ptr [edi*8 + gGroove_funk_bindings], ebp
            mov byte ptr [edi*8 + 0x688b34], 0
            mov dword ptr [ebp], 0
    L004758a3:
            mov ecx, ebx
            call GetAScalar
            call _ftol
            mov dword ptr [esi + 0x64], eax
            xor eax, eax
            mov dword ptr [esi + 0x68], eax
            mov dword ptr [esi + 0x6c], eax
            mov ecx, dword ptr [esi + 0x64]
            mov dword ptr [esp + 0x10], eax
            cmp ecx, eax
            jle L0047615d
            lea ebp, [esi + 0x90]
            lea ebx, [esi + 0x70]
    L004758d2:
            mov ecx, dword ptr [esp + 0x18]
            lea edx, [esp + 0x180]
            call GetALineAndDontArgue
            lea eax, [esp + 0x180]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            push eax
            call BrMapFind
            add esp, 4
            mov dword ptr [ebx], eax
            test eax, eax
            jne L00475910
            push 0x42
            call FatalError
            add esp, 4
    L00475910:
            push ebp
            call BrMatrix23Identity
            add esp, 4
            push 0x58f41c
            push 0
            call strtok
            mov edx, eax
            add esp, 8
            test edx, edx
            je L00475a00
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            je L00475a00
            lea ecx, [esp + 0x4c]
            mov dword ptr [esi + 0x6c], 1
            push ecx
            push 0x58f418
            push edx
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0xa0]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [esp + 0x54]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0xbc]
            push edx
            push 0x58f418
            push eax
            call sscanf
            fild dword ptr [esp + 0x58]
            add esp, 0xc
            fdivr qword ptr ds:[0x58a120]
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fild dword ptr [esp + 0x54]
            fdivr qword ptr ds:[0x58a120]
            fstp dword ptr [ebp + 0xc]
            fild dword ptr [esp + 0xa0]
            fidiv dword ptr [esp + 0x4c]
            fstp dword ptr [ebp + 0x10]
            fild dword ptr [esp + 0xbc]
            fidiv dword ptr [esp + 0x54]
            fstp dword ptr [ebp + 0x14]
    L00475a00:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x64]
            inc eax
            add ebx, 4
            add ebp, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004758d2
            jmp L0047615d
            mov ecx, dword ptr [esp + 0x18]
            lea edx, [esp + 0x180]
            call GetAString
            lea edi, [esi + 0x5c]
            lea ebx, [esi + 0x60]
            push ebx
            mov edx, edi
            lea ecx, [esp + 0x184]
            mov dword ptr [edi], 0
            call LoadFlicData
            test eax, eax
            jne L00475a5a
            mov dword ptr [esi + 0x50], 0xffffffff
            jmp L0047615d
    L00475a5a:
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [ebx]
            push 0
            push 0
            push 0
            push 0
            lea ebp, [esi + 0x64]
            push eax
            push ecx
            push ebp
            or edx, 0xffffffff
            lea ecx, [esp + 0x19c]
            mov dword ptr [esi + 0x68], 0
            call StartFlic
            mov edx, dword ptr [esi + 0xa8]
            mov dword ptr [esi + 0x58], 0
            add edx, 3
            push 0xcd
            and edx, 0xfffffffc
            imul edx, dword ptr [esi + 0xac]
            push edx
            call BrMemAllocate
            mov edi, eax
            mov eax, dword ptr ds:[gScreen]
            add esp, 8
            cmp word ptr [eax + 0x28], 0
            jge L00475ad4
            push 0x2dc
            push 0x655d28
            push 0x2dc
            push 0x655d04
            call BrFatal
            add esp, 0x10
    L00475ad4:
            mov cx, word ptr [esi + 0xac]
            mov eax, dword ptr ds:[gScreen]
            mov dx, word ptr [esi + 0xa8]
            push 0
            push edi
            push ecx
            mov cl, byte ptr [eax + 0x2c]
            call DRPixelmapAllocate
            mov edi, eax
            mov ecx, ebp
            mov edx, edi
            call AssertFlicPixelmap
            mov ecx, dword ptr [esi + 8]
            push 0x7fff
            mov dword ptr [ecx + 0x40], edi
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x94], edi
            mov eax, dword ptr [esi + 8]
            push eax
            call BrMaterialUpdate
            add esp, 8
            jmp L0047615d
            mov edi, dword ptr [esp + 0x18]
            push 2
            mov edx, offset gCamera_animation_names
            mov ecx, edi
            call GetALineAndInterpretCommand
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x74]
            push ecx
            mov ecx, edi
            mov dword ptr [esi + 0x5c], eax
            call GetPairOfFloats
            mov ecx, edi
            call GetAnInt
            mov ecx, edi
            mov dword ptr [esi + 0x60], eax
            call GetAnInt
            test eax, eax
            mov dword ptr [esi + 0x64], eax
            mov dword ptr [esp + 0x10], 0
            jle L0047615d
            lea edx, [esi + 0x68]
            mov dword ptr [esp + 0x14], edx
    L00475b73:
            push 0
            push 3
            call BrActorAllocate
            mov ebx, eax
            mov eax, dword ptr [esp + 0x1c]
            add esp, 8
            test ebx, ebx
            mov dword ptr [eax], ebx
            jne L00475b95
            push 5
            call FatalError
            add esp, 4
    L00475b95:
            mov ecx, dword ptr ds:[gCamera]
            mov edi, dword ptr [ebx + 0x5c]
            xor edx, edx
            mov ebp, dword ptr [ecx + 0x5c]
            mov byte ptr [edi + 4], 1
            mov dx, word ptr [ebp + 6]
            mov dword ptr [esp + 0x1c], edx
            fild dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x70]
            call _ftol
            mov word ptr [edi + 6], ax
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [edi + 8], eax
            push ebx
            fld dword ptr [ebp + 0xc]
            fmul dword ptr [esp + 0x78]
            fstp dword ptr [edi + 0xc]
            mov ecx, dword ptr ds:[gUniverse_actor]
            push ecx
            call BrActorAdd
            mov edi, eax
            add esp, 8
            test edi, edi
            jne L00475bf0
            push 5
            call FatalError
            add esp, 4
    L00475bf0:
            mov ebx, dword ptr [esp + 0x18]
            lea edx, [esp + 0x8c]
            lea eax, [esp + 0x84]
            push edx
            push eax
            lea edx, [esp + 0x84]
            mov ecx, ebx
            call GetThreeFloats
            mov eax, dword ptr [esp + 0x8c]
            mov ecx, dword ptr [esp + 0x7c]
            mov edx, dword ptr [esp + 0x84]
            mov dword ptr [esp + 0xb4], eax
            mov eax, dword ptr [esi + 0x5c]
            mov dword ptr [esp + 0xac], ecx
            test eax, eax
            mov dword ptr [esp + 0xb0], edx
            jne L00475ca7
            lea ecx, [esp + 0x9c]
            lea edx, [esp + 0x94]
            push ecx
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x94]
            fmul qword ptr ds:[0x58a140]
            mov byte ptr [esp + 0x6a], 0x12
            call _ftol
            fld dword ptr ds:[0x58a148]
            fsub dword ptr [esp + 0x9c]
            mov word ptr [esp + 0x64], ax
            fmul qword ptr ds:[0x58a140]
            call _ftol
            mov word ptr [esp + 0x66], ax
            lea edx, [esp + 0x64]
            lea eax, [edi + 0x2c]
            push edx
            push eax
            mov word ptr [esp + 0x70], 0
            call BrEulerToMatrix34
            add esp, 8
    L00475ca7:
            mov ecx, dword ptr [esp + 0xac]
            mov edx, dword ptr [esp + 0xb0]
            mov eax, dword ptr [esp + 0xb4]
            add edi, 0x50
            mov dword ptr [edi], ecx
            mov dword ptr [edi + 4], edx
            mov edx, dword ptr [esp + 0x14]
            add edx, 4
            mov dword ptr [edi + 8], eax
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x64]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edx
            jl L00475b73
            jmp L0047615d
            mov eax, dword ptr [esi + 0x150]
            test eax, eax
            jne L00475d21
            mov dword ptr [esi + 0x64], 0
            mov esi, dword ptr [esp + 0x18]
            lea edx, [esp + 0x180]
            mov ecx, esi
            call GetALineAndDontArgue
            lea edx, [esp + 0x180]
            mov ecx, esi
            call GetALineAndDontArgue
            jmp L0047615d
    L00475d21:
            mov ecx, dword ptr ds:[gCamera]
            mov ebx, dword ptr [esp + 0x18]
            mov edi, dword ptr [ecx + 0x5c]
            mov ecx, ebx
            call GetAScalar
            fmul dword ptr [edi + 0xc]
            mov ecx, ebx
            fstp dword ptr [esi + 0x60]
            call GetAnInt
            mov dword ptr [esi + 0x5c], eax
            push 0
            push 3
            call BrActorAllocate
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            mov dword ptr [esi + 0x64], ebp
            jne L00475d64
            push 5
            call FatalError
            add esp, 4
    L00475d64:
            mov eax, dword ptr [ebp + 0x5c]
            push ebp
            mov byte ptr [eax + 4], 1
            mov dx, word ptr [edi + 6]
            mov word ptr [eax + 6], dx
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [eax + 8], ecx
            fld dword ptr [edi + 0xc]
            fadd st(0), st(0)
            fstp dword ptr [eax + 0xc]
            mov edx, dword ptr ds:[gUniverse_actor]
            push edx
            call BrActorAdd
            add esp, 8
            test eax, eax
            jne L00475d9f
            push 5
            call FatalError
            add esp, 4
    L00475d9f:
            mov eax, dword ptr [esi + 0x154]
            mov ecx, dword ptr [eax + 0x28]
            mov edx, dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x24]
            mov dword ptr [esp + 0x28], ecx
            mov dword ptr [esp + 0x24], edx
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fxch st(5)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fsubr dword ptr ds:[0x58a150]
            fstp dword ptr [esi + 0x68]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fadd st(0), st(0)
            fst dword ptr [esi + 0x6c]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fstp dword ptr [esi + 0x74]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esi + 0x80]
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [esp + 0x28]
            fxch st(4)
            fadd st(0), st(0)
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fsubr dword ptr ds:[0x58a150]
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esi + 0x70], ecx
            fstp dword ptr [esi + 0x78]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fsubr dword ptr ds:[0x58a150]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esi + 0x7c]
            fxch st(1)
            fstp dword ptr [esi + 0x84]
            fstp dword ptr [esi + 0x88]
            fxch st(1)
            fmul dword ptr [eax + 0x30]
            fmul dword ptr ds:[0x58a154]
            fstp dword ptr [esi + 0x8c]
            fxch st(1)
            fmul dword ptr [eax + 0x30]
            fmul dword ptr ds:[0x58a154]
            fstp dword ptr [esi + 0x90]
            fmul dword ptr [eax + 0x30]
            fmul dword ptr ds:[0x58a154]
            fstp dword ptr [esi + 0x94]
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x20
            fstp dword ptr [esp + 0xd0]
            mov eax, dword ptr [esi + 0x154]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [eax + 4]
            fstp dword ptr [esp + 0xd4]
            mov eax, dword ptr [esi + 0x154]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [eax + 8]
            fld dword ptr [esp + 0xd4]
            fxch st(1)
            fstp dword ptr [esp + 0xd8]
            mov edx, dword ptr [esi + 0x154]
            push 0x4f000000
            fld dword ptr [esp + 0xdc]
            add edx, 0x24
            push 0x4f000000
            push 0x4f000000
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0xe8], eax
            lea eax, [esi + 0x98]
            mov ecx, dword ptr [edx + 4]
            push eax
            mov dword ptr [esp + 0xf0], ecx
            mov edx, dword ptr [edx + 8]
            fmul dword ptr [esp + 0xf0]
            fxch st(1)
            mov dword ptr [esp + 0xf4], edx
            fmul dword ptr [esp + 0xf4]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xf8]
            fld dword ptr [esp + 0xe8]
            fmul dword ptr [esp + 0xec]
            fld dword ptr [esp + 0xe0]
            fmul dword ptr [esp + 0xf4]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xfc]
            fld dword ptr [esp + 0xe0]
            fmul dword ptr [esp + 0xf0]
            fld dword ptr [esp + 0xe4]
            fmul dword ptr [esp + 0xec]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x100]
            call BrVector3SetFloat
            add esp, 0x10
            lea eax, [esi + 0xa4]
            push 0xcf000000
            push 0xcf000000
            push 0xcf000000
            push eax
            call BrVector3SetFloat
            mov eax, dword ptr [esi + 0x150]
            add esp, 0x10
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L00476064
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
            mov dword ptr [esp + 0x14], 0xc
    L00475fc6:
            mov edi, dword ptr [esp + 0x14]
            xor ebp, ebp
    L00475fcc:
            lea eax, [esp + 0xd0]
            mov edx, ebp
            push eax
            mov eax, dword ptr [esi + 0x154]
            add edx, eax
            add ecx, edi
            push edx
            push ecx
            call BrMatrix34ApplyP
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
            mov edx, edi
            add esp, 0xc
            lea edi, [esi + 0xa4]
            mov ebx, 3
    L00475ffd:
            fld dword ptr [ecx + edx]
            fcomp dword ptr [edi - 0xc]
            fnstsw ax
            test ah, 1
            je L00476016
            mov eax, dword ptr [ecx + edx]
            mov dword ptr [edi - 0xc], eax
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
    L00476016:
            fld dword ptr [ecx + edx]
            _emit 0xd8
        _emit 0x1f
            fnstsw ax
            test ah, 0x41
            jne L0047602d
            mov ecx, dword ptr [ecx + edx]
            mov dword ptr [edi], ecx
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
    L0047602d:
            add edx, 4
            add edi, 4
            dec ebx
            jne L00475ffd
            add ebp, 0xc
            mov edi, edx
            cmp ebp, 0x24
            jl L00475fcc
            mov eax, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 0x150]
            inc eax
            add edi, 0x30
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edi
            jl L00475fc6
            jmp L0047606a
    L00476064:
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
    L0047606a:
            mov eax, dword ptr [esi + 0x150]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L0047615d
            xor edx, edx
            mov dword ptr [esp + 0x14], edx
            jmp L0047608c
    L00476088:
            mov edx, dword ptr [esp + 0x14]
    L0047608c:
            mov ebp, edx
            add edx, 0xc
            mov dword ptr [esp + 0x20], 3
    L00476099:
            fld dword ptr [ecx + edx]
            fld dword ptr [esi + 0xa4]
            fxch st(1)
            fsub dword ptr [esi + 0x98]
            fxch st(1)
            fsub dword ptr [esi + 0x98]
            lea edi, [esi + 0xa4]
            mov eax, dword ptr [ecx + ebp]
            fdivp st(1), st(0)
            mov ebx, 3
            fstp dword ptr [eax + 0xc]
            mov eax, dword ptr ds:[gFunk_temp_vertices]
            fld dword ptr [esi + 0xac]
            fld dword ptr [eax + edx + 8]
            fsub dword ptr [esi + 0xa0]
            fxch st(1)
            fsub dword ptr [esi + 0x98]
            mov ecx, dword ptr [eax + ebp]
            fdivp st(1), st(0)
            fstp dword ptr [ecx + 0x10]
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
    L004760f0:
            fld dword ptr [ecx + edx]
            fcomp dword ptr [edi - 0xc]
            fnstsw ax
            test ah, 1
            je L00476109
            mov eax, dword ptr [ecx + edx]
            mov dword ptr [edi - 0xc], eax
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
    L00476109:
            fld dword ptr [ecx + edx]
            _emit 0xd8
        _emit 0x1f
            fnstsw ax
            test ah, 0x41
            jne L00476120
            mov ecx, dword ptr [ecx + edx]
            mov dword ptr [edi], ecx
            mov ecx, dword ptr ds:[gFunk_temp_vertices]
    L00476120:
            add edx, 4
            add edi, 4
            dec ebx
            jne L004760f0
            mov eax, dword ptr [esp + 0x20]
            add ebp, 4
            dec eax
            mov dword ptr [esp + 0x20], eax
            jne L00476099
            mov eax, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 0x150]
            inc eax
            add edi, 0x30
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edi
            jl L00476088
    L0047615d:
            mov ecx, dword ptr [esp + 0x18]
            call PFfeof
            test eax, eax
            je L00474b04
    L0047616e:
            mov edx, dword ptr ds:[gFunk_temp_vertices]
            push edx
            call BrMemFree
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x270
            ret 8
    L0047618a:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea edx, [ecx + edx*2]
            mov ecx, 0x56
            shl edx, 3
            xor eax, eax
            lea edi, [esi + edx]
            rep stosd
            mov eax, dword ptr ds:[gFunkotronics_array]
            lea esi, [eax + edx]
            jmp L00474cf6
            nop
            _emit 0x3b
            _emit 0x4f
            _emit 0x47
            _emit 0x00
            _emit 0x34
            _emit 0x50
            _emit 0x47
            _emit 0x00
            _emit 0x74
            _emit 0x51
            _emit 0x47
            _emit 0x00
            _emit 0xe6
            _emit 0x52
            _emit 0x47
            _emit 0x00
            _emit 0x5a
            _emit 0x54
            _emit 0x47
            _emit 0x00
            _emit 0x90
            _emit 0x57
            _emit 0x47
            _emit 0x00
            _emit 0x1f
            _emit 0x5a
            _emit 0x47
            _emit 0x00
            _emit 0x23
            _emit 0x5b
            _emit 0x47
            _emit 0x00
            _emit 0xeb
            _emit 0x5c
            _emit 0x47
            _emit 0x00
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
