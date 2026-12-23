/* Original assembly of SemiDetachBit. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00436d60
C2_NAKED tPhysics_object* C2_HOOK_FASTCALL SemiDetachBit(tCar_spec* pCar, br_actor* pActor, float pArg3, int* pArg4, br_vector3* pArg5, br_bounds3* pArg6, br_vector3* pArg7, br_vector3* pArg8) {
    __asm {
            sub esp, 0x30
            mov eax, dword ptr [esp + 0x38]
            push ebx
            push ebp
            push esi
            mov dword ptr [eax], 0
            mov eax, dword ptr [ecx + 0x1b4]
            push edi
            mov edi, edx
            test eax, eax
            mov dword ptr [esp + 0x10], ecx
            jne L0043746d
            mov edx, dword ptr [ecx + 0x18d4]
            test edx, edx
            je L0043746d
            mov al, byte ptr [edx + 0x4b8]
            test al, al
            jne L0043746d
            mov eax, dword ptr [edi + 0x60]
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            je L0043746d
            mov eax, dword ptr [eax + 8]
            test eax, eax
            mov dword ptr [esp + 0x20], eax
            je L0043746d
            mov ebp, dword ptr [eax + 0x34]
            test ebp, ebp
            mov dword ptr [esp + 0x2c], ebp
            je L0043746d
            mov eax, dword ptr [ebp + 0x28]
            test eax, eax
            jne L0043746d
            cmp dword ptr [edx + 0x270], 3
            je L0043746d
            xor ebx, ebx
            mov eax, offset gTrack_crush_joints
            mov dword ptr [esp + 0x18], ebx
    L00436df1:
            mov ecx, dword ptr [eax]
            cmp dword ptr [ecx], 0
            je L00436e03
            add eax, 4
            inc ebx
            cmp eax, offset gMin_bend_force
            jl L00436df1
    L00436e03:
            cmp ebx, 0x20
            mov dword ptr [esp + 0x18], ebx
            je L0043746d
            mov esi, dword ptr [gDetached_bit_crush_info_buffer+0x4]
            mov ecx, dword ptr [gDetached_bit_crush_info_buffer]
            xor eax, eax
            test esi, esi
            jle L00436e35
            lea edx, [ecx + 0xc]
    L00436e25:
            cmp dword ptr [edx], 0
            je L00436e35
            inc eax
            add edx, 0x104
            cmp eax, esi
            jl L00436e25
    L00436e35:
            cmp eax, esi
            jne L00436fc2
            mov eax, dword ptr [gCrush_deferred]
            test eax, eax
            je L00436e4d
            xor esi, esi
            jmp L0043706a
    L00436e4d:
            mov edx, dword ptr [gDetached_bit_crush_info_buffer+0x8]
            xor ebx, ebx
            test esi, esi
            jle L00436e72
    L00436e59:
            mov eax, edx
            shl eax, 6
            add eax, edx
            cmp dword ptr [ecx + eax*4 + 0xc], 1
            jne L00436e72
            lea eax, [edx + 1]
            cdq
            idiv esi
            inc ebx
            cmp ebx, esi
            jl L00436e59
    L00436e72:
            cmp ebx, esi
            jne L00436e7d
            xor esi, esi
            jmp L00437066
    L00436e7d:
            mov eax, edx
            shl eax, 6
            add eax, edx
            lea ebx, [ecx + eax*4]
            mov ecx, dword ptr [gDetached_bit_crush_info_buffer+0x8]
            mov dword ptr [esp + 0x1c], ebx
            lea eax, [ecx + 1]
            xor ecx, ecx
            cdq
            idiv esi
            mov dword ptr [gDetached_bit_crush_info_buffer+0x8], edx
            mov edx, dword ptr [ebx + 0x10]
            mov dword ptr [edx + 0x5c], 0
            mov edx, dword ptr [ebx + 0x10]
            mov cx, word ptr [ebx + 0x80]
            call PHILSendDetachBit
            mov edx, dword ptr [ebx + 0x10]
            xor ecx, ecx
            call FUN_004c86b0
            mov eax, dword ptr [ebx + 0x10]
            push eax
            call BrActorRemove
            mov ecx, dword ptr [ebx + 8]
            add esp, 4
            mov esi, dword ptr [ecx + 0x224]
            test esi, esi
            je L00436f6d
    L00436edf:
            mov eax, dword ptr [esi]
            mov edx, dword ptr [esi + 0x220]
            mov dword ptr [esp + 0x28], edx
            mov ecx, dword ptr [eax + 0x5c]
            mov dword ptr [eax + 0x5c], 0
            mov ebp, dword ptr [esi]
            mov dword ptr [esp + 0x24], ecx
            mov edx, dword ptr [ebp + 0x60]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x34]
            mov ebx, dword ptr [ecx + 0x2c]
            mov edx, dword ptr [ebx + 0x18d4]
            cmp dword ptr [edx + 0x494], 8
            je L00436f47
            mov edx, ebp
            xor ecx, ecx
            call FUN_004c86b0
            push ebp
            call BrActorRemove
            mov eax, dword ptr [ebx + 0x18d4]
            add esp, 4
            mov ecx, dword ptr [eax + 0x494]
            mov dword ptr [eax + ecx*4 + 0x498], ebp
            mov ebx, dword ptr [ebx + 0x18d4]
            inc dword ptr [ebx + 0x494]
    L00436f47:
            mov edx, dword ptr [esp + 0x24]
            mov ecx, esi
            mov dword ptr [edx + 0xc], 0
            call PHILRemoveFromParentChain
            mov esi, dword ptr [esp + 0x28]
            test esi, esi
            jne L00436edf
            mov ebp, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x1c]
    L00436f6d:
            mov edx, dword ptr [gNum_active_non_cars]
            xor eax, eax
            test edx, edx
            jle L00436f8a
            mov ecx, offset gActive_non_car_list
    L00436f7e:
            cmp dword ptr [ecx], ebx
            je L00436f8a
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00436f7e
    L00436f8a:
            cmp eax, edx
            je L00436fad
            dec edx
            cmp eax, edx
            mov dword ptr [gNum_active_non_cars], edx
            jge L00436fad
            lea ecx, [eax*4 + gActive_non_car_list]
            sub edx, eax
    L00436fa2:
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ecx], eax
            add ecx, 4
            dec edx
            jne L00436fa2
    L00436fad:
            mov ecx, dword ptr [ebx + 0x10]
            xor eax, eax
            mov dword ptr [ebx + 0xc], eax
            mov dword ptr [ecx + 0x5c], eax
            mov ecx, dword ptr [ebx + 8]
            call PHILRemoveObject
            jmp L00436fd2
    L00436fc2:
            mov edx, eax
            shl edx, 6
            add edx, eax
            lea eax, [ecx + edx*4]
            mov dword ptr [esp + 0x1c], eax
            mov ebx, eax
    L00436fd2:
            mov dword ptr [edi + 0x5c], ebx
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [ebx + 0xc], 1
            mov dword ptr [ecx], edi
            xor ecx, ecx
            mov dword ptr [ebx + 0x10], edi
            mov dword ptr [ebx + 4], ecx
            mov dword ptr [ebx + 0xc4], 0xbf800000
            mov eax, dword ptr [gNet_mode]
            cmp eax, ecx
            je L00437009
            mov edx, dword ptr [esp + 0x10]
            mov ax, word ptr [edx + 0x80]
            jmp L00437029
    L00437009:
            cmp word ptr [gNext_crush_actor_id], 0x4e20
            jne L0043701d
            mov word ptr [gNext_crush_actor_id], 0x2710
    L0043701d:
            mov eax, dword ptr [gNext_crush_actor_id]
            inc word ptr [gNext_crush_actor_id]
    L00437029:
            mov edx, dword ptr [esp + 0x10]
            mov word ptr [ebx + 0x80], ax
            mov eax, dword ptr [ebx + 8]
            mov dword ptr [ebx + 0xc8], edx
            mov dword ptr [eax + 0x23c], ebx
            mov edx, dword ptr [ebx + 8]
            mov byte ptr [edx + 0x238], 1
            mov eax, dword ptr [ebx + 8]
            mov dword ptr [eax + 0x1a0], 0xffff
            mov edx, dword ptr [ebx + 8]
            mov dword ptr [edx + 0x1a4], ecx
            mov esi, dword ptr [ebx + 8]
    L00437066:
            mov ebx, dword ptr [esp + 0x18]
    L0043706a:
            test esi, esi
            je L0043746d
            mov eax, dword ptr [ebx*4 + gTrack_crush_joints]
            mov dword ptr [esi + 0x188], eax
            mov ecx, dword ptr [edi + 0xc]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x60]
            mov ax, word ptr [ebp + 8]
            mov ecx, dword ptr [edx]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax]
            mov dword ptr [ebp + 0xc], ecx
            mov edx, dword ptr [edi + 0xc]
            mov ecx, dword ptr [edx + 0x60]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [ebp + 0x10], edx
            mov ecx, dword ptr [edi + 0xc]
            mov edx, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx + eax + 8]
            mov dword ptr [ebp + 0x14], eax
            mov ecx, dword ptr [edi + 0xc]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x60]
            mov ax, word ptr [ebp + 0xa]
            mov ecx, dword ptr [edx]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax]
            mov dword ptr [ebp + 0x18], ecx
            mov edx, dword ptr [edi + 0xc]
            mov ecx, dword ptr [edx + 0x60]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [ebp + 0x1c], edx
            mov ecx, dword ptr [edi + 0xc]
            mov edx, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + eax + 8]
            mov edx, esi
            mov dword ptr [ebp + 0x20], eax
            mov ecx, dword ptr [ecx + 8]
            call PhysicsAddObject
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [ebp + 0x28], 1
            mov ebx, dword ptr [edx + 0x18d4]
            mov eax, dword ptr [ebx + 0x270]
            lea eax, [eax + eax*4]
            lea ebx, [ebx + eax*4 + 0x274]
            mov dword ptr [ebx], edi
            mov ecx, dword ptr [edi + 0xc]
            mov dword ptr [ebx + 4], ecx
            mov dword ptr [ebx + 8], esi
            mov dword ptr [ebx + 0xc], ebp
            call PDGetTotalTime
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [ebx + 0x10], eax
            mov eax, dword ptr [edx + 0x18d4]
            mov ecx, dword ptr [eax + 0x270]
            inc ecx
            mov dword ptr [eax + 0x270], ecx
            mov ecx, edi
            call PipeSingleIdentity
            mov ecx, dword ptr [gNon_track_actor]
            mov edx, edi
            call FUN_004c86b0
            mov eax, dword ptr [gNon_track_actor]
            push edi
            push eax
            call BrActorRelink_library
            add esp, 8
            lea ecx, [edi + 0x2c]
            lea edx, [esi + 0x8c]
            push ecx
            push edx
            call BrMatrix34Copy
            mov eax, dword ptr [edi + 0x5c]
            mov edx, dword ptr [esi]
            xor ecx, ecx
            add esp, 8
            mov cx, word ptr [eax + 0x80]
            call PHILSendDetachBit
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x50]
            mov ecx, dword ptr [eax + 8]
            mov eax, dword ptr [eax + 0x18d4]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            push eax
            mov edx, dword ptr [ecx]
            push ebp
            push edx
            mov edx, edi
            mov ecx, esi
            call InitDetachedBitPhysicsObject
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [eax + 0x30]
            test edx, edx
            je L00437204
            mov ecx, dword ptr [esp + 0x58]
            mov eax, dword ptr [esp + 0x54]
            push ecx
            mov ecx, dword ptr [esp + 0x50]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push ecx
            push esi
            mov ecx, dword ptr [eax]
            push ecx
            mov ecx, dword ptr [esi + 0x188]
            call SetUpFlapJoint
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [edx + 0x30]
            mov dword ptr [eax + 0x24], esi
            jmp L00437220
    L00437204:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x4c]
            push ecx
            mov ecx, dword ptr [esi + 0x188]
            mov eax, dword ptr [edx]
            push esi
            push eax
            push 0
            mov edx, ebp
            call FUN_00437480
    L00437220:
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L00437282
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x38]
            fmul dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x34]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [esp + 0x34]
            fld dword ptr [edx + 0x3c]
            fmul dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x38]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x74]
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
    L00437282:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [ecx + 0xc]
            test eax, eax
            jne L00437323
            mov edx, dword ptr [ecx]
            test edx, edx
            mov dword ptr [esp + 0x58], edx
            je L00437317
            mov eax, dword ptr [edx + 0x4c]
            mov dword ptr [esp + 0x4c], 0
            cmp word ptr [eax + 8], 0
            jbe L00437317
            mov dword ptr [esp + 0x44], 0
    L004372b5:
            mov ecx, dword ptr [eax + 0x18]
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [ecx + eax + 0xc]
            xor eax, eax
            mov ax, word ptr [ecx]
            mov ecx, dword ptr [edx + 0xc]
            lea eax, [eax + eax*4]
            mov eax, dword ptr [ecx + eax*8 + 8]
            test eax, eax
            je L004372f0
            mov ecx, dword ptr [eax + 0x20]
            test ch, 0x10
            jne L004372f0
            or ch, 0x10
            push 2
            push eax
            mov dword ptr [eax + 0x20], ecx
            call BrMaterialUpdate
            mov edx, dword ptr [esp + 0x60]
            add esp, 8
    L004372f0:
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x4c]
            add eax, 0x24
            inc ecx
            mov dword ptr [esp + 0x44], eax
            mov eax, dword ptr [edx + 0x4c]
            mov dword ptr [esp + 0x4c], ecx
            xor ecx, ecx
            mov cx, word ptr [eax + 8]
            cmp dword ptr [esp + 0x4c], ecx
            jl L004372b5
            mov ecx, dword ptr [esp + 0x14]
    L00437317:
            mov edx, dword ptr [ecx]
            mov ecx, 1
            call PipeSingleDSModel
    L00437323:
            lea edx, [esp + 0x30]
            mov dword ptr [esp + 0x30], 0
            push edx
            push edi
            call SwitchCarModel
            mov edx, dword ptr [gList_collision_infos]
            add esp, 8
            lea eax, [esp + 0x34]
            mov ecx, esi
            push offset gWorld_callbacks
            push eax
            call TestForObjectInSensiblePlace
            test eax, eax
            jne L0043738d
            mov edx, dword ptr [ebx + 4]
            push esi
            mov esi, dword ptr [esp + 0x14]
            push edi
            mov ecx, esi
            call ReAttachBit
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [eax + 0x270]
            dec ecx
            mov dword ptr [eax + 0x270], ecx
            mov ecx, dword ptr [esp + 0x48]
            xor eax, eax
            mov dword ptr [ecx], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 0x18
    L0043738d:
            mov eax, dword ptr [esp + 0x50]
            test eax, eax
            je L004373ed
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x00
            fxch st(1)
            fadd dword ptr [eax + 0x10]
            fxch st(2)
            fadd dword ptr [eax + 0x14]
            fld st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x14]
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax]
            fstp st(0)
            call FUN_00433b90
    L004373ed:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [ecx + 0xe24], 0
            mov eax, dword ptr [edx + 0x30]
            test eax, eax
            je L00437409
            mov byte ptr [eax], 1
    L00437409:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0043743f
            push 0x41200000
            push 0xc1200000
            lea edx, [esi + 0x24]
            lea ecx, [ebp + 0x7c]
            call CompressVector3
            lea edx, [esi + 0x30]
            lea ecx, [ebp + 0x82]
            push 0x41200000
            push 0xc1200000
            call CompressVector3
    L0043743f:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L00437461
            mov edx, 3
            mov ecx, edi
            call DisableGroovidelic
            mov edx, edi
            xor ecx, ecx
            push 3
            call PipeSingleGrooveOnOff
    L00437461:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 0x18
    L0043746d:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x30
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
