/* Original assembly of ProcessPursueAndTwat. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ab190
void C2_NAKED C2_HOOK_FASTCALL ProcessPursueAndTwat(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    __asm {
            sub esp, 0x148
            mov eax, edx
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            sub eax, ebp
            push edi
            mov esi, ecx
            je L004ab802
            dec eax
            jne L004ab8a1
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [ecx + 0x80]
            and al, 0
            cmp eax, 0x300
            jne L004ab1fe
            fld dword ptr [esi + 0x14]
            fcomp dword ptr [gOppo_pursuit_precinct_distance]
            fnstsw ax
            test ah, 0x41
            jne L004ab1fe
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065ad8c
            call DoNotDprintf_opponent
            add esp, 8
            push 9
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab1fe:
            fld dword ptr [esi + 0x18]
            fld dword ptr [gOppo_pursuit_near_distance]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004ab218
            fld dword ptr [gOppo_pursuit_near_distance]
            jmp L004ab21b
    L004ab218:
            fld dword ptr [esi + 0x18]
    L004ab21b:
            fstp dword ptr [esi + 0x178]
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gOppo_pursuit_near_distance]
            fnstsw ax
            test ah, 0x41
            jne L004ab23d
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0x128], ecx
    L004ab23d:
            mov eax, dword ptr [esi + 0xb4]
            mov ebx, 3
            cmp eax, ebx
            je L004ab2f1
            mov eax, dword ptr [esi]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [gOpponents]
            shl edx, 6
            cmp byte ptr [edx + eax + 0x1b8], 0xf
            jae L004ab2f1
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065ad54
            call DoNotDprintf_opponent
            mov edx, dword ptr [esi + 8]
            add esp, 8
            add edx, 0xec
            push edx
            push 0x65a97c
            call DoNotDprintf_opponent
            mov ecx, dword ptr [esi + 0xb0]
            add esp, 8
            or ecx, 1
            mov dword ptr [esi + 0xb0], ecx
            mov esi, dword ptr [esi + 4]
            dec esi
            je L004ab2e0
            dec esi
            je L004ab2cf
            sub esi, 2
            jne L004ab8a1
            dec dword ptr [gNum_of_opponents_getting_near]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab2cf:
            dec dword ptr [gNum_of_opponents_pursuing]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab2e0:
            dec dword ptr [gNum_of_opponents_completing_race]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab2f1:
            cmp byte ptr [esi + 0x180], bl
            je L004ab39b
            mov ecx, dword ptr [esi + 0x120]
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            lea eax, [ecx + 0x3e8]
            cmp edx, eax
            jbe L004ab8ac
            lea eax, [ecx + 0xbb8]
            cmp edx, eax
            jae L004ab8ac
            mov eax, dword ptr [esi + 0x114]
            mov eax, dword ptr [eax + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gOppo_pursuit_stationary_speed]
            fnstsw ax
            test ah, 1
            je L004ab8ac
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065ad0c
            call DoNotDprintf_opponent
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            add esp, 8
            mov dword ptr [esi + 0x11c], edx
            mov byte ptr [esi + 0x180], bl
    L004ab39b:
            xor eax, eax
            mov al, byte ptr [esi + 0x180]
            cmp eax, ebx
            ja L004ab8a1
            jmp dword ptr [eax*4 + 0x4abbe8]
            mov edx, dword ptr [esi + 0x11c]
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add edx, 0x898
            cmp eax, edx
            jbe L004ab430
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x12b8], ebp
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            fld dword ptr [ecx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_brake]
            fstp dword ptr [eax + 0x12c0]
            mov edx, dword ptr [esi + 0x11c]
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add edx, 0xbb8
            cmp eax, edx
            jbe L004ab8a1
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x12c0], ebp
            mov byte ptr [esi + 0x180], 0
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065acf0
            call DoNotDprintf_opponent
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab430:
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x1254], ebp
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x12c0], ebp
            mov esi, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 4]
            fmul dword ptr [gOppo_pursuit_reverse_acceleration]
            fstp dword ptr [esi + 0x12b8]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x114]
            mov eax, dword ptr [edx + 0x10]
            mov edx, dword ptr [eax + 0x50]
            mov dword ptr [esi + 0x12c], edx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [edx + 0x54]
            mov dword ptr [esi + 0x130], eax
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 0x10]
            mov edx, dword ptr [eax + 0x58]
            mov dword ptr [esi + 0x134], edx
            mov eax, dword ptr [ecx + 0x10]
            mov ebp, dword ptr [esi + 8]
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x54]
            mov edi, dword ptr [ebp + 0x10]
            mov ebp, dword ptr [ebp + 8]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [edi + 0x50]
            fxch st(1)
            fsub dword ptr [edi + 0x54]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edi + 0x58]
            fld dword ptr [edx + 0x68]
            fsub dword ptr [ebp + 0x68]
            fxch st(2)
            fsub dword ptr [ebp + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(5)
            fst dword ptr [esp + 0x18]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            faddp st(3), st(0)
            fxch st(4)
            fsub dword ptr [ebp + 0x70]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(3)
            fmul st(0), st(4)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(4)
            faddp st(2), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fsqrt
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 0x14]
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gOppo_pursuit_one]
            fxch st(1)
            fstp st(1)
            fnstsw ax
            test ah, 1
            je L004ab543
            fld dword ptr [gOppo_render_zero]
            jmp L004ab54f
    L004ab543:
            fld st(0)
            fdiv dword ptr [esp + 0x14]
            fmul dword ptr [gOppo_pursuit_velocity_scale]
    L004ab54f:
            fld dword ptr [edx + 0x68]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x14c]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x6c]
            fmul st(0), st(1)
            fxch st(2)
            fcomp dword ptr [gOppo_pursuit_minimum_velocity_ratio]
            fxch st(1)
            fstp dword ptr [esi + 0x150]
            mov edx, dword ptr [ecx + 8]
            fnstsw ax
            fld dword ptr [edx + 0x70]
            fmul st(0), st(1)
            test ah, 1
            fstp dword ptr [esi + 0x154]
            mov eax, dword ptr [ecx + 0x10]
            fstp st(0)
            fld dword ptr [eax + 0x50]
            fadd dword ptr [esi + 0x14c]
            fstp dword ptr [esi + 0x14c]
            mov edx, dword ptr [ecx + 0x10]
            fld dword ptr [edx + 0x54]
            fadd dword ptr [esi + 0x150]
            fstp dword ptr [esi + 0x150]
            mov eax, dword ptr [ecx + 0x10]
            fld dword ptr [eax + 0x58]
            fadd dword ptr [esi + 0x154]
            fstp dword ptr [esi + 0x154]
            je L004ab5c3
            push 1
            jmp L004ab5c5
    L004ab5c3:
            push 0
    L004ab5c5:
            push 1
            push 1
            mov edx, 1
            mov ecx, esi
            call ProcessFollowPath
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
            mov ecx, dword ptr [esi + 0x114]
            mov al, byte ptr [ecx + 0x153a]
            test al, al
            je L004ab76f
            mov ax, word ptr [esi + 0xe8]
            cmp ax, 0x3a98
            jle L004ab60e
            dec eax
            mov word ptr [esi + 0xe8], ax
            jmp L004ab708
    L004ab60e:
            lea edx, [esp + 0x10]
            lea eax, [esp + 0x34]
            push edx
            mov byte ptr [esi + 0x180], 1
            push eax
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x54]
            push edx
            mov edx, dword ptr [eax + 0x10]
            add edx, 0x50
            call FindNearestGeneralSection
            mov edx, dword ptr [esi + 8]
            mov edi, eax
            movsx ecx, di
            add edx, 0xec
            push ecx
            push edx
            push offset gMatchFloat_0065acc0
            call DoNotDprintf_opponent
            add esp, 0xc
            cmp di, -1
            je L004ab739
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOppo_pursuit_trail_distance]
            fnstsw ax
            test ah, 0x41
            je L004ab739
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0x30]
            fld dword ptr [esp + 0x38]
            mov eax, dword ptr [eax + 0x10]
            lea edx, [esp + 0x14]
            add eax, 0x50
            push ecx
            lea ecx, [esp + 0x44]
            push edx
            fld dword ptr [eax + 4]
            fsub dword ptr [esp + 0x40]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fsub dword ptr [esp + 0x44]
            fxch st(3)
            fsub dword ptr [gOppo_pursuit_height_offset]
            fxch st(2)
            fsub dword ptr [gOppo_pursuit_height_offset]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            push ecx
            lea edx, [esp + 0x24]
            fstp dword ptr [esp + 0x38]
            lea ecx, [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x28]
            call FindFace
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004ab739
            push ebp
            push ebp
            push 1
            xor edx, edx
            mov ecx, esi
            mov word ptr [esi + 0xe8], di
            call ProcessFollowPath
    L004ab708:
            mov edx, dword ptr [esi + 0x114]
            xor eax, eax
            movsx ecx, word ptr [esi + 0xe8]
            mov al, byte ptr [edx + 0x1538]
            mov edx, dword ptr [esi + 8]
            dec eax
            add edx, 0xec
            push eax
            push ecx
            push edx
            push offset gMatchFloat_0065ac98
            call DoNotDprintf_opponent
            add esp, 0x10
            jmp L004ab76f
    L004ab739:
            fld dword ptr [esp + 0x10]
            mov eax, dword ptr [esi + 8]
            sub esp, 8
            add eax, 0xec
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push eax
            push offset gMatchFloat_0065ac44
    L004ab751:
            call DoNotDprintf_opponent
            add esp, 0x10
            push 4
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab76f:
            mov ecx, dword ptr [esi + 0x114]
            xor edx, edx
            movsx eax, word ptr [esi + 0xe8]
            mov dl, byte ptr [ecx + 0x1538]
            mov ecx, dword ptr [esi + 8]
            dec edx
            add ecx, 0xec
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x64]
            push offset gMatchFloat_0065ac2c
            push edx
            call sprintf
            add esp, 0x14
            mov edx, 1
            mov ecx, esi
            push ebp
            push ebp
            push 1
            call ProcessFollowPath
            cmp eax, 2
            jne L004ab7ce
            push 4
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab7ce:
            cmp eax, 1
            jne L004ab8a1
            push 4
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
            mov ecx, offset gMatchFloat_0065abf4
            call PDEnterDebugger
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab802:
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065abc0
            call DoNotDprintf_opponent
            mov eax, 0x2710
            mov byte ptr [esi + 0x148], 1
            mov word ptr [esi + 0x138], ax
            mov word ptr [esi + 0x158], ax
            mov word ptr [esi + 0x16c], ax
            mov al, 0xff
            mov byte ptr [esi + 0x168], 1
            mov word ptr [esi + 0x16e], 0x2711
            mov byte ptr [esi + 0x170], 0
            mov byte ptr [esi + 0x171], 0
            mov byte ptr [esi + 0x172], al
            mov byte ptr [esi + 0x173], al
            mov dword ptr [esi + 0x174], 0x3f000000
            mov byte ptr [esi + 0x17c], 0
            mov dword ptr [esi + 0x11c], ebp
            mov dword ptr [esi + 0x118], ebp
            mov dword ptr [esi + 0x124], ebp
            mov dword ptr [esi + 0x120], ebp
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            add esp, 8
            mov dword ptr [esi + 0x128], ecx
            mov byte ptr [esi + 0x180], 0
    L004ab8a1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004ab8ac:
            mov eax, dword ptr [esi + 0x128]
            add eax, 0x1b58
            cmp edx, eax
            jbe L004ab902
            add ecx, 0x1b58
            cmp edx, ecx
            jbe L004ab902
            mov ecx, dword ptr [esi + 0x11c]
            add ecx, 0x2710
            cmp edx, ecx
            jbe L004ab902
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065ab70
            call DoNotDprintf_opponent
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add esp, 8
            mov dword ptr [esi + 0x11c], eax
            mov byte ptr [esi + 0x180], bl
            jmp L004ab39b
    L004ab902:
            mov eax, dword ptr [esi + 0xb0]
            test al, 0x20
            je L004ab9d0
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gOppo_pursuit_cheat_distance]
            fnstsw ax
            test ah, 1
            je L004ab9c5
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x114]
            lea edi, [esp + 0x30]
            lea edx, [esp + 0x14]
            mov ecx, dword ptr [ecx + 0x10]
            mov eax, dword ptr [eax + 0x10]
            add ecx, 0x50
            add eax, 0x50
            push edi
            push edx
            fld dword ptr [ecx + 4]
            fsub dword ptr [eax + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fsub dword ptr [gOppo_pursuit_height_offset]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fsub dword ptr [gOppo_pursuit_height_offset]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            lea eax, [esp + 0x48]
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            push eax
            lea ecx, [esp + 0x24]
            fstp dword ptr [esp + 0x34]
            call FindFace
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004ab9c5
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0x124], ecx
            jmp L004abaa5
    L004ab9c5:
            mov dword ptr [esi + 0x124], ebp
            jmp L004abaa5
    L004ab9d0:
            test ah, 2
            jne L004aba89
            cmp edx, dword ptr [esi + 0x118]
            jbe L004abaa5
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gOppo_pursuit_sight_distance]
            fnstsw ax
            test ah, 1
            je L004abaa5
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x114]
            lea edi, [esp + 0x30]
            lea edx, [esp + 0x14]
            mov ecx, dword ptr [ecx + 0x10]
            mov eax, dword ptr [eax + 0x10]
            add ecx, 0x50
            add eax, 0x50
            push edi
            push edx
            fld dword ptr [ecx + 4]
            fsub dword ptr [eax + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fsub dword ptr [gOppo_pursuit_height_offset]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fsub dword ptr [gOppo_pursuit_height_offset]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            lea ecx, [esp + 0x48]
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            push ecx
            lea ecx, [esp + 0x24]
            fstp dword ptr [esp + 0x34]
            call FindFace
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004abaa5
    L004aba89:
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0x124], edx
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add eax, 0x384
            mov dword ptr [esi + 0x118], eax
    L004abaa5:
            mov ecx, dword ptr [esi + 0x124]
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add ecx, 0xbb8
            cmp eax, ecx
            jae L004abb13
            cmp byte ptr [esi + 0x180], 2
            je L004ab39b
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065ab3c
            call DoNotDprintf_opponent
            mov byte ptr [esi + 0x180], 2
            mov eax, dword ptr [esi + 8]
            add esp, 8
            add eax, 0xec
            lea ecx, [esp + 0x58]
            push eax
            push offset gMatchFloat_0065ab24
            push ecx
            call sprintf
            add esp, 0xc
            xor edx, edx
            mov ecx, esi
            push ebp
            push 1
            push 1
            call ProcessFollowPath
            jmp L004ab39b
    L004abb13:
            mov ecx, dword ptr [esi + 0x114]
            cmp byte ptr [ecx + 0x1538], 2
            jae L004abb4f
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065aaf0
            call DoNotDprintf_opponent
            add esp, 8
            push 4
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x148
            ret
    L004abb4f:
            cmp byte ptr [esi + 0x180], 1
            je L004ab39b
            lea eax, [esp + 0x10]
            lea edx, [esp + 0x34]
            push eax
            push edx
            mov edx, dword ptr [esi + 8]
            lea eax, [esp + 0x54]
            push eax
            mov edx, dword ptr [edx + 0x10]
            add edx, 0x50
            call FindNearestGeneralSection
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOppo_pursuit_trail_distance]
            mov edi, eax
            mov byte ptr [esi + 0x180], 1
            fnstsw ax
            test ah, 0x41
            je L004abbc8
            cmp di, -1
            je L004abbc8
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065aac4
            call DoNotDprintf_opponent
            add esp, 8
            xor edx, edx
            mov ecx, esi
            mov word ptr [esi + 0xe8], di
            push ebp
            push ebp
            push 1
            call ProcessFollowPath
            jmp L004ab39b
    L004abbc8:
            fld dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 8]
            sub esp, 8
            add ecx, 0xec
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            push offset gMatchFloat_0065aa80
            jmp L004ab751
            mov edi, edi
            _emit 0xed
            _emit 0xb7
            _emit 0x4a
            _emit 0x00
            _emit 0xe0
            _emit 0xb5
            _emit 0x4a
            _emit 0x00
            _emit 0x62
            _emit 0xb4
            _emit 0x4a
            _emit 0x00
            _emit 0xb2
            _emit 0xb3
            _emit 0x4a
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
