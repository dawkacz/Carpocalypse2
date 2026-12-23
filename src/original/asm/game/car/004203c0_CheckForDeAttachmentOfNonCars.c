/* Original assembly of CheckForDeAttachmentOfNonCars. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004203c0
void C2_NAKED C2_HOOK_FASTCALL CheckForDeAttachmentOfNonCars(tU32 pTime) {
    __asm {
            sub esp, 0x74
            mov eax, dword ptr [gNum_active_non_cars]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov ebp, ecx
            mov dword ptr [esp + 0x14], ebx
            je L00420791
            mov ecx, 0xe
            call ARStartPipingSession
            mov eax, dword ptr [gNum_active_non_cars]
            xor esi, esi
            cmp eax, ebx
            jle L0042041e
            mov edi, offset gActive_non_car_list
    L004203f6:
            mov eax, dword ptr [edi]
            cmp word ptr [eax + 0x80], 0xffff
            je L00420411
            mov ecx, dword ptr [eax + 8]
            push ebx
            mov edx, offset PipeNonCarObject
            call PhysicsObjectRecurse
    L00420411:
            mov eax, dword ptr [gNum_active_non_cars]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L004203f6
    L0042041e:
            call AREndPipingSession
            _emit 0xa1
        _emit 0x18
        _emit 0x94
        _emit 0x67
        _emit 0x00
            add eax, ebp
            cmp eax, 0x3e8
            _emit 0xa3
        _emit 0x18
        _emit 0x94
        _emit 0x67
        _emit 0x00
            jb L00420791
            mov eax, dword ptr [gNum_active_non_cars]
            _emit 0x89
        _emit 0x1d
        _emit 0x18
        _emit 0x94
        _emit 0x67
        _emit 0x00
            cmp eax, ebx
            mov dword ptr [esp + 0x24], ebx
            jle L00420787
            mov edi, offset gActive_non_car_list
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x10], edi
    L0042045e:
            mov esi, dword ptr [edi]
            fld dword ptr [gMin_world_y]
            fsub dword ptr [gFlyCarAccelerationRate2]
            mov eax, dword ptr [esi + 0x10]
            fcomp dword ptr [eax + 0x54]
            fnstsw ax
            test ah, 0x41
            jne L00420483
            mov ecx, dword ptr [esi + 8]
            mov byte ptr [ecx + 0xec], 1
    L00420483:
            mov ecx, dword ptr [esi + 0x10]
            add ecx, 0x54
            call TestForNan
            test eax, eax
            je L004204d3
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x74], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x78], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x7c], ebx
            mov edx, dword ptr [esi + 0x10]
            add edx, 0x2c
            push edx
            call BrMatrix34Identity
            mov eax, dword ptr [esi + 0x10]
            add esp, 4
            mov dword ptr [eax + 0x50], 0x44fa0000
            mov ecx, dword ptr [esi + 0x10]
            mov dword ptr [ecx + 0x54], ebx
            mov edx, dword ptr [esi + 0x10]
            mov dword ptr [edx + 0x58], ebx
            mov eax, dword ptr [esi + 8]
            mov byte ptr [eax + 0xec], 1
    L004204d3:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi]
            mov ebp, dword ptr [esi + 0x10]
            mov dword ptr [edx], ecx
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            je L00420755
            cmp dword ptr [esi + 0xc], 4
            jne L00420755
            mov eax, dword ptr [gNum_cars_and_non_cars]
            mov dword ptr [esp + 0x18], 1
            test eax, eax
            jle L004205f0
            mov dword ptr [esp + 0x1c], 0x74c7c0
    L00420516:
            mov ecx, dword ptr [esp + 0x1c]
            mov edi, dword ptr [ecx]
            cmp esi, edi
            je L004205c9
            mov eax, dword ptr [edi + 8]
            mov cl, byte ptr [eax + 0xec]
            test cl, cl
            jne L004205c9
            add eax, 0x144
            lea edx, [ebp + 0x2c]
            push eax
            lea eax, [esp + 0x58]
            push edx
            push eax
            call BrMatrix34Mul
            mov edx, dword ptr [ebp + 0x18]
            add esp, 0xc
            lea ecx, [esp + 0x54]
            add edx, 0x34
            push ecx
            lea ecx, [esp + 0x40]
            call GetNewBoundingBox
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [ecx + 0x130]
            fnstsw ax
            test ah, 0x41
            je L004205c9
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [ecx + 0x134]
            fnstsw ax
            test ah, 0x41
            je L004205c9
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [ecx + 0x138]
            fnstsw ax
            test ah, 0x41
            je L004205c9
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [ecx + 0x124]
            fnstsw ax
            test ah, 1
            jne L004205c9
            fld dword ptr [esp + 0x4c]
            fcomp dword ptr [ecx + 0x128]
            fnstsw ax
            test ah, 1
            jne L004205c9
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [ecx + 0x12c]
            fnstsw ax
            test ah, 1
            je L004205e4
    L004205c9:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [gNum_cars_and_non_cars]
            inc ebx
            add ecx, 4
            cmp ebx, eax
            mov dword ptr [esp + 0x1c], ecx
            jl L00420516
            jmp L004205ec
    L004205e4:
            mov dword ptr [esp + 0x18], 0
    L004205ec:
            mov edi, dword ptr [esp + 0x20]
    L004205f0:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00420753
            mov edx, dword ptr [edi]
            test dword ptr [edx + 0x100], 0x10000
            je L0042069c
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x180]
            fld dword ptr [ecx + 0x17c]
            fsub dword ptr [ecx + 0xb0]
            fxch st(1)
            fsub dword ptr [ecx + 0xb4]
            fld dword ptr [ecx + 0x184]
            fsub dword ptr [ecx + 0xb8]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589938]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00420672
            mov dword ptr [esp + 0x18], 0
            jmp L0042069c
    L00420672:
            mov eax, dword ptr [ecx + 0x17c]
            mov dword ptr [ecx + 0xb0], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x180]
            mov dword ptr [eax + 0xb4], ecx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x184]
            mov dword ptr [eax + 0xb8], edx
    L0042069c:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00420753
            cmp esi, dword ptr [gCar_to_view]
            je L00420753
            push ebp
            call BrActorRemove
            mov ecx, dword ptr [esi + 8]
            add esp, 4
            call ClearSplashes
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x10]
            xor ebx, ebx
            dec edx
            sub ecx, 4
            cmp word ptr [esi + 0x80], 0xffff
            mov dword ptr [esi + 0xc], ebx
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], ecx
            jne L004206f6
            mov eax, dword ptr [gAdditional_actors]
            cmp eax, ebx
            je L00420748
            push ebp
            push eax
            jmp L00420740
    L004206f6:
            mov eax, dword ptr [ebp + 0x58]
            mov ecx, dword ptr [ebp + 0x50]
            push offset gProgram_state+0x1ba0
            push eax
            push ecx
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x38]
            call XZToColumnXZ
            mov ecx, dword ptr [gProgram_state+0x1bb8]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x2c]
            and edx, 0xff
            and eax, 0xff
            push ebp
            mov edx, dword ptr [ecx + edx*4]
            lea eax, [eax + eax*2]
            mov eax, dword ptr [edx + eax*4]
            cmp eax, ebx
            je L0042073a
            push eax
            jmp L00420740
    L0042073a:
            mov eax, dword ptr [gTrack_actor]
            push eax
    L00420740:
            call BrActorAdd
            add esp, 8
    L00420748:
            mov dword ptr [ebp + 0x5c], ebx
            mov ecx, dword ptr [esi + 8]
            call PHILRemoveObject
    L00420753:
            xor ebx, ebx
    L00420755:
            mov eax, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNum_active_non_cars]
            inc eax
            add edi, 4
            inc esi
            add edx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x10], edx
            jl L0042045e
    L00420787:
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [gNum_active_non_cars], ecx
    L00420791:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
