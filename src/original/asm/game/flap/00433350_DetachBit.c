/* Original assembly of DetachBit. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00433350
C2_NAKED tPhysics_object* C2_HOOK_FASTCALL DetachBit(tCar_spec* pCar, br_actor* pActor, br_bounds3* pBounds) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov esi, edx
            mov eax, dword ptr [ebp + 0x1b4]
            mov dword ptr [esp + 0x1c], ebp
            test eax, eax
            jne L004336d6
            mov ecx, dword ptr [ebp + 0x18d4]
            test ecx, ecx
            je L004336d6
            mov al, byte ptr [ecx + 0x4b8]
            test al, al
            jne L004336d6
            mov eax, dword ptr [esi + 0x60]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L004336d6
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L004336d6
            mov edi, dword ptr [eax + 0x34]
            test edi, edi
            je L004336d6
            mov eax, dword ptr [edi + 0x28]
            test eax, eax
            jne L004336d6
            cmp dword ptr [ecx + 0x2b0], 0x18
            je L004336d6
            push ebp
            mov ecx, offset gDetached_bit_crush_info_buffer
            call FUN_0042f170
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            je L004336d6
            mov ecx, dword ptr [esi + 0xc]
            mov ebx, dword ptr [eax + 8]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x60]
            mov ax, word ptr [edi + 8]
            mov ecx, dword ptr [edx]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax]
            mov dword ptr [edi + 0xc], ecx
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [edx + 0x60]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [edi + 0x10], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx + eax + 8]
            mov dword ptr [edi + 0x14], eax
            mov ecx, dword ptr [esi + 0xc]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x60]
            mov ax, word ptr [edi + 0xa]
            mov ecx, dword ptr [edx]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax]
            mov dword ptr [edi + 0x18], ecx
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [edx + 0x60]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [edx + 8]
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [edi + 0x1c], edx
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx + eax + 8]
            mov dword ptr [edi + 0x28], 2
            mov dword ptr [edi + 0x20], eax
            mov ebp, dword ptr [ebp + 0x18d4]
            mov eax, dword ptr [ebp + 0x2b0]
            lea ecx, [eax + eax*4]
            lea ebp, [ebp + ecx*4 + 0x2b4]
            mov dword ptr [ebp], esi
            mov edx, dword ptr [esi + 0xc]
            mov dword ptr [ebp + 4], edx
            mov dword ptr [ebp + 8], ebx
            mov dword ptr [ebp + 0xc], edi
            call PDGetTotalTime
            mov dword ptr [ebp + 0x10], eax
            mov ebp, dword ptr [esp + 0x1c]
            mov eax, dword ptr [ebp + 0x18d4]
            mov ecx, dword ptr [eax + 0x2b0]
            inc ecx
            mov dword ptr [eax + 0x2b0], ecx
            mov ecx, esi
            call PipeSingleIdentity
            mov ecx, dword ptr [gNon_track_actor]
            mov edx, esi
            call FUN_004c86b0
            mov eax, dword ptr [gNon_track_actor]
            push esi
            push eax
            call BrActorRelink_library
            add esp, 8
            lea ecx, [esi + 0x2c]
            lea edx, [ebx + 0x8c]
            push ecx
            push edx
            call BrMatrix34Copy
            mov eax, dword ptr [esp + 0x1c]
            add esp, 8
            mov edx, esi
            xor ecx, ecx
            mov cx, word ptr [eax + 0x80]
            call PHILSendDetachBit
            mov ecx, dword ptr [esi + 0x14]
            mov eax, dword ptr [esp + 0x34]
            mov byte ptr [ecx + 3], 0x21
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp + 0x18d4]
            push edx
            mov edx, dword ptr [esp + 0x14]
            push eax
            push ecx
            push edi
            mov eax, dword ptr [edx]
            mov edx, esi
            push eax
            mov ecx, ebx
            call InitDetachedBitPhysicsObject
            mov ecx, dword ptr [ebx + 0x19c]
            or ch, 1
            mov dword ptr [ebx + 0x19c], ecx
            mov eax, dword ptr [gNum_active_non_cars]
            cmp eax, 0x63
            je L00433567
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gDetached_bit_driver]
            push 0
            push 0
            mov dword ptr [eax + 0xc], ecx
            mov ecx, dword ptr [gNum_active_non_cars]
            xor edx, edx
            mov dword ptr [ecx*4 + gActive_non_car_list], eax
            inc ecx
            mov dword ptr [gNum_active_non_cars], ecx
            mov ecx, dword ptr [eax + 8]
            call PHILQueueDetachBit
    L00433567:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            jne L004335fb
            mov ebp, dword ptr [eax]
            xor ecx, ecx
            cmp ebp, ecx
            je L004335e7
            mov eax, dword ptr [ebp + 0x4c]
            mov dword ptr [esp + 0x18], ecx
            cmp word ptr [eax + 8], cx
            jbe L004335e7
            mov dword ptr [esp + 0x14], ecx
    L0043358f:
            mov edx, dword ptr [eax + 0x18]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edx + eax + 0xc]
            xor eax, eax
            mov ax, word ptr [ecx]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebp + 0xc]
            mov eax, dword ptr [eax + edx*8 + 8]
            test eax, eax
            je L004335c6
            mov ecx, dword ptr [eax + 0x20]
            test ch, 0x10
            jne L004335c6
            or ch, 0x10
            push 2
            push eax
            mov dword ptr [eax + 0x20], ecx
            call BrMaterialUpdate
            add esp, 8
    L004335c6:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            add eax, 0x24
            xor edx, edx
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ebp + 0x4c]
            inc ecx
            mov dx, word ptr [eax + 8]
            mov dword ptr [esp + 0x18], ecx
            cmp ecx, edx
            jl L0043358f
    L004335e7:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, 1
            mov edx, dword ptr [eax]
            call PipeSingleDSModel
            mov ebp, dword ptr [esp + 0x1c]
    L004335fb:
            lea ecx, [esp + 0x20]
            mov dword ptr [esp + 0x20], 0
            push ecx
            push esi
            call SwitchCarModel
            mov eax, dword ptr [esp + 0x3c]
            add esp, 8
            test eax, eax
            je L00433671
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fxch st(2)
            fadd dword ptr [eax]
            fxch st(1)
            fadd dword ptr [eax + 4]
            fxch st(2)
            fadd dword ptr [eax + 8]
            fld st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x10]
            lea edx, [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov ecx, dword ptr [eax]
            fstp st(0)
            call FUN_00433b90
    L00433671:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [ebp + 0xe24], 0
            mov eax, dword ptr [ecx + 0xc]
            test eax, eax
            je L0043369d
            mov edx, 3
            mov ecx, esi
            call DisableGroovidelic
            mov edx, esi
            xor ecx, ecx
            push 3
            call PipeSingleGrooveOnOff
    L0043369d:
            push 0x41200000
            push 0xc1200000
            lea edx, [ebx + 0x24]
            lea ecx, [edi + 0x7c]
            call CompressVector3
            lea edx, [ebx + 0x30]
            lea ecx, [edi + 0x82]
            push 0x41200000
            push 0xc1200000
            call CompressVector3
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 4
    L004336d6:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x20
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
