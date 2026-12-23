/* Original assembly of SmashEnvironment. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f1140
float C2_NAKED C2_HOOK_FASTCALL SmashEnvironment(tPhysics_object* pObject, undefined4* pArg2, float pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, int pArg7, int pArg8) {
    __asm {
            sub esp, 0x870
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x34], ebx
            mov dword ptr [esp + 0x14], 0xbf800000
            mov dword ptr [esp + 0x28], esi
            call GetTotalTime
            mov ebp, dword ptr [esp + 0x890]
            xor ecx, ecx
            mov dword ptr [gINT_006a3334], ecx
            mov dword ptr [esp + 0x38], eax
            fld dword ptr [ebp + 8]
            mov dword ptr [esp + 0x10], ecx
            call _ftol
            fld dword ptr [ebp + 4]
            mov edi, eax
            call _ftol
            fld dword ptr [ebp]
            xor edi, eax
            call _ftol
            fld dword ptr [esi + 0x1b4]
            fld dword ptr [esi + 0x1b8]
            fld dword ptr [esi + 0x1bc]
            fxch st(2)
            fmul qword ptr [gDOUBLE_0058af40]
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058af40]
            fxch st(2)
            fmul qword ptr [gDOUBLE_0058af40]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            mov edx, dword ptr [ebx + 0x48]
            xor edi, eax
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            test edx, edx
            fstp dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x30], edi
            je L004f133a
            mov eax, dword ptr [edx + 0x14]
            test eax, eax
            je L004f133a
            cmp byte ptr [eax + 1], 0xa3
            jne L004f133a
            cmp byte ptr [edx + 0x20], 1
            je L004f1306
            movsx ecx, byte ptr [eax + 2]
            movsx eax, byte ptr [eax + 3]
            lea ecx, [ecx + ecx*4]
            push edx
            lea edi, [eax + ecx*2 - 0x210]
            mov ecx, esi
            mov edx, edi
            call FUN_004f1030
            cmp edi, 0xe
            jne L004f1298
            mov edx, dword ptr [ebx + 0x48]
            push 0
            mov ecx, dword ptr [edx + 0x18]
            add ecx, 0x34
            push ecx
            mov ecx, offset gExplosion_pix_animation_groups
            call Explode
            lea eax, [esp + 0x10]
            mov edx, dword ptr [esp + 0x898]
            mov ecx, dword ptr [esp + 0x88c]
            mov edi, dword ptr [esp + 0x888]
            push edx
            mov edx, dword ptr [esp + 0x888]
            push eax
            mov eax, dword ptr [ebx + 0x48]
            push ebp
            push ecx
            push edi
            push edx
            push eax
            mov edx, esi
            mov ecx, offset gUnknown_smashable_006a3660
            call ApplySmashTriggerEffect
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x1518
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            push offset gZero_v__car
            push edi
            fstp st(0)
            call DRS3StartSound3D
            jmp L004f12d0
    L004f1298:
            mov ecx, dword ptr [esp + 0x898]
            mov eax, dword ptr [esp + 0x88c]
            mov edi, dword ptr [esp + 0x888]
            lea edx, [esp + 0x10]
            push ecx
            mov ecx, dword ptr [esp + 0x888]
            push edx
            mov edx, dword ptr [ebx + 0x48]
            push ebp
            push eax
            push edi
            push ecx
            push edx
            mov edx, esi
            mov ecx, offset gPowerup_pickup_smashable
            call ApplySmashTriggerEffect
            fstp st(0)
    L004f12d0:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004f1306
            mov eax, dword ptr [esp + 0x898]
            test eax, eax
            jne L004f1306
            mov eax, dword ptr [esp + 0x894]
            mov ecx, dword ptr [esp + 0x88c]
            mov edx, dword ptr [esp + 0x884]
            push eax
            push ebp
            push ecx
            push edi
            push edx
            mov edx, ebx
            mov ecx, esi
            call ApplySmashTriggerNumber
    L004f1306:
            mov eax, dword ptr [gFace_num__car]
            add eax, -2
            mov word ptr [esi + 0x178], ax
            xor eax, eax
            mov dword ptr [esp + 0x14], eax
            mov word ptr [esi + 0x176], ax
            fld dword ptr [esp + 0x14]
            mov word ptr [esi + 0x174], ax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x870
            ret 0x18
    L004f133a:
            test edx, edx
            je L004f1411
            mov ecx, dword ptr [edx + 0x14]
            test ecx, ecx
            je L004f1411
            cmp byte ptr [ecx], 0x26
            jne L004f1411
            mov al, byte ptr [ecx + 1]
            cmp al, 0x30
            jl L004f1411
            cmp al, 0x39
            jg L004f1411
            movsx edi, byte ptr [ecx + 2]
            movsx eax, al
            lea eax, [eax + eax*4]
            lea eax, [edi + eax*2]
            mov edi, dword ptr [eax*4 + gSmashable_triggers_by_identifier]
            test edi, edi
            je L004f1411
            mov al, byte ptr [edi + 5]
            test al, 1
            je L004f1392
            cmp byte ptr [ecx + 3], 0x21
            jne L004f139c
    L004f1392:
            test al, 4
            je L004f1411
            cmp byte ptr [ecx + 3], 0x21
            jne L004f1411
    L004f139c:
            mov ecx, dword ptr [esp + 0x898]
            lea eax, [esp + 0x10]
            push ecx
            mov ecx, dword ptr [esp + 0x890]
            push eax
            mov eax, dword ptr [esp + 0x890]
            push ebp
            push ecx
            mov ecx, dword ptr [esp + 0x894]
            push eax
            push ecx
            push edx
            mov edx, esi
            mov ecx, edi
            call ApplySmashTriggerEffect
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            test eax, eax
            je L004f18b8
            mov eax, dword ptr [esp + 0x898]
            test eax, eax
            jne L004f18b8
            mov edx, dword ptr [esp + 0x894]
            mov eax, dword ptr [esp + 0x88c]
            mov ecx, dword ptr [esp + 0x888]
            push edx
            mov edx, dword ptr [esp + 0x888]
            push ebp
            push eax
            push ecx
            push edx
            jmp L004f18af
    L004f1411:
            mov eax, dword ptr [ebx]
            test eax, eax
            je L004f17bf
            mov eax, dword ptr [eax + 4]
            test eax, eax
            mov dword ptr [esp + 0x1c], eax
            je L004f17bf
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L004f17bf
            mov eax, dword ptr [esp + 0x1c]
            cmp byte ptr [eax + 5], 0x7c
            jne L004f17bf
            mov dword ptr [gINT_006a8290], 0
            mov edx, dword ptr [ebx]
            xor eax, eax
            mov dword ptr [esp + 0x1c], edx
            mov ecx, dword ptr [edx + 4]
            mov al, byte ptr [ecx + 6]
            lea ecx, [eax + eax*2]
            shl ecx, 3
            sub ecx, eax
            mov eax, dword ptr [gTrack_smashable_environment_specs]
            shl ecx, 5
            lea ebp, [ecx + eax - 0x2e0]
            mov eax, dword ptr [esp + 0x894]
            test eax, eax
            mov dword ptr [esp + 0x2c], ebp
            je L004f1499
            test byte ptr [ebp], 2
            jne L004f183d
            test eax, eax
            jne L004f14b2
    L004f1499:
            test byte ptr [ebp], 1
            je L004f14b2
            fld dword ptr [gFLOAT_0058af20]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x870
            ret 0x18
    L004f14b2:
            mov eax, dword ptr [ebp + 0xc]
            cmp eax, 1
            je L004f172f
            cmp eax, 2
            je L004f172f
            fld dword ptr [esp + 0x884]
            fcomp dword ptr [ebp + 0x14]
            fnstsw ax
            test ah, 1
            je L004f14eb
            fld dword ptr [gFLOAT_0058af20]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x870
            ret 0x18
    L004f14eb:
            mov ecx, dword ptr [ebx + 0x48]
            xor edx, edx
            mov dword ptr [esp + 0x10], edx
            mov eax, dword ptr [ebp + 0xc]
            cmp eax, 3
            mov dword ptr [esp + 0x3c], ecx
            jne L004f1662
            mov edi, dword ptr [ecx + 0x18]
            test edi, edi
            je L004f1662
            test byte ptr [edi + 0x20], 0x80
            je L004f1662
            cmp word ptr [edi + 0x12], dx
            mov esi, dword ptr [edi + 0xc]
            lea eax, [esp + 0x7c]
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x20], eax
            jbe L004f15ee
            lea eax, [esp + 0x80]
            lea ebx, [esi + 0x28]
            mov dword ptr [esp + 0x24], eax
            mov ebp, 0x28
    L004f1545:
            mov ecx, dword ptr [esp + 0x1c]
            cmp dword ptr [esi + 8], ecx
            jne L004f15c0
            lea edx, [esp + 0x880]
            cmp eax, edx
            jae L004f1588
            mov ecx, dword ptr [esp + 0x20]
            mov dx, word ptr [esi]
            mov word ptr [ecx], dx
            mov dx, word ptr [esi + 2]
            mov word ptr [eax - 2], dx
            mov dx, word ptr [esi + 4]
            mov word ptr [eax], dx
            mov dx, word ptr [esi + 6]
            mov word ptr [eax + 2], dx
            add ecx, 8
            add eax, 8
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x24], eax
    L004f1588:
            xor eax, eax
            mov ax, word ptr [edi + 0x12]
            lea eax, [eax + eax*4]
            shl eax, 3
            sub eax, ebp
            push eax
            push ebx
            push esi
            call memmove
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            dec word ptr [edi + 0x12]
            dec eax
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x24]
            sub ebp, 0x28
            sub esi, 0x28
            sub ebx, 0x28
            mov edx, 1
    L004f15c0:
            mov ecx, dword ptr [esp + 0x18]
            add ebp, 0x28
            inc ecx
            add esi, 0x28
            mov dword ptr [esp + 0x18], ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x12]
            add ebx, 0x28
            cmp dword ptr [esp + 0x18], ecx
            jl L004f1545
            mov ebp, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x3c]
    L004f15ee:
            test edx, edx
            je L004f163a
            mov dword ptr [esp + 0x10], 1
            cmp word ptr [edi + 0x12], 0
            je L004f162d
            push 0x7fff
            mov edx, edi
            call DRModelUpdateDeluxTurbo
            lea ecx, [esp + 0x7c]
            lea eax, [esp + 0x7c]
            mov edx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x24]
            sub edx, ecx
            push eax
            sar edx, 3
            mov ecx, edi
            call PipeSingleSmashRemoveFaces
            jmp L004f163a
    L004f162d:
            push 0
            mov edx, edi
            mov byte ptr [ecx + 0x20], 1
            call PipeSingleSmashModelChange
    L004f163a:
            mov edx, dword ptr [gFace_num__car]
            mov eax, dword ptr [esp + 0x28]
            add edx, -2
            xor ecx, ecx
            mov word ptr [eax + 0x178], dx
            mov word ptr [eax + 0x176], cx
            mov word ptr [eax + 0x174], cx
            mov esi, eax
            jmp L004f167a
    L004f1662:
            test eax, eax
            jne L004f167a
            mov ecx, dword ptr [ebp + 0x10]
            test ecx, ecx
            sete al
            mov dword ptr [esp + 0x10], eax
            call GetTotalTime
            mov dword ptr [ebp + 0x10], eax
    L004f167a:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004f18b8
            mov ecx, dword ptr [ebp + 0x14]
            mov edx, dword ptr [gUniverse_actor]
            mov eax, dword ptr [ebx + 0x48]
            mov dword ptr [esp + 0x14], ecx
            push edx
            lea ecx, [esp + 0x50]
            push eax
            push ecx
            call BrActorToActorMatrix34
            mov edx, dword ptr [esp + 0x8a4]
            mov eax, dword ptr [esp + 0x89c]
            mov ecx, dword ptr [esp + 0x890]
            add esp, 0xc
            mov edi, dword ptr [esp + 0x888]
            push edx
            push eax
            lea edx, [ebx + 0x34]
            push ecx
            mov ecx, dword ptr [gCount_shrapnel_shower_calls]
            push edx
            mov edx, dword ptr [esp + 0x48]
            lea eax, [esp + 0x5c]
            push 0
            push eax
            mov eax, dword ptr [ebx + 0x48]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x50]
            push eax
            push edi
            lea ecx, [esp + 0x68]
            push edi
            push ecx
            lea eax, [ebp + 0x18]
            push edx
            push eax
            push 0
            mov edx, ebp
            mov ecx, esi
            call SmashItIntoVerySmallPiecesIndeed
            mov eax, dword ptr [esp + 0x898]
            test eax, eax
            jne L004f18b8
            mov ecx, dword ptr [esp + 0x894]
            mov edx, dword ptr [esp + 0x890]
            mov eax, dword ptr [esp + 0x88c]
            push ecx
            mov ecx, dword ptr [esp + 0x888]
            push edx
            push eax
            push edi
            push ecx
            jmp L004f18af
    L004f172f:
            mov eax, dword ptr [esp + 0x898]
            lea ecx, [esp + 0x10]
            push eax
            push ecx
            mov cl, byte ptr [ebp + 0x2dc]
            mov edi, dword ptr [esp + 0x894]
            xor eax, eax
            test cl, cl
            mov ecx, dword ptr [esp + 0x898]
            sete al
            push eax
            mov eax, dword ptr [esp + 0x894]
            push -1
            push ecx
            mov ecx, dword ptr [esp + 0x898]
            push edi
            push eax
            mov eax, dword ptr [ebx + 0x48]
            push ecx
            push ebx
            push ebp
            push ebp
            push eax
            mov ecx, esi
            call FUN_004f18d0
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            test eax, eax
            je L004f18b8
            mov eax, dword ptr [esp + 0x898]
            test eax, eax
            jne L004f18b8
            mov ecx, dword ptr [esp + 0x894]
            mov edx, dword ptr [esp + 0x890]
            mov eax, dword ptr [esp + 0x888]
            push ecx
            mov ecx, dword ptr [esp + 0x888]
            push edx
            push edi
            push eax
            push ecx
            jmp L004f18af
    L004f17bf:
            test edx, edx
            je L004f18b8
            mov edi, dword ptr [edx + 0x14]
            test edi, edi
            je L004f18b8
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L004f17ea
            mov edi, dword ptr [edx + 0x14]
            cmp byte ptr [edi + 5], 0x7c
            je L004f17f7
    L004f17ea:
            mov edi, dword ptr [edx + 0x14]
            cmp byte ptr [edi + 1], 0xa3
            jne L004f18b8
    L004f17f7:
            xor eax, eax
            mov al, byte ptr [edi + 6]
            lea ecx, [eax + eax*2]
            shl ecx, 3
            sub ecx, eax
            mov eax, dword ptr [gTrack_smashable_environment_specs]
            shl ecx, 5
            lea ecx, [ecx + eax - 0x2e0]
            mov eax, dword ptr [esp + 0x894]
            test eax, eax
            je L004f1827
            test byte ptr [ecx], 2
            jne L004f183d
            test eax, eax
            jne L004f182c
    L004f1827:
            test byte ptr [ecx], 1
            jne L004f183d
    L004f182c:
            fld dword ptr [esp + 0x884]
            fcomp dword ptr [ecx + 0x14]
            fnstsw ax
            test ah, 1
            je L004f1850
    L004f183d:
            fld dword ptr [gFLOAT_0058af20]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x870
            ret 0x18
    L004f1850:
            mov eax, dword ptr [esp + 0x898]
            mov edi, dword ptr [esp + 0x88c]
            push eax
            lea eax, [esp + 0x14]
            push eax
            mov eax, dword ptr [esp + 0x890]
            push ebp
            push edi
            push eax
            mov eax, dword ptr [esp + 0x898]
            push eax
            push edx
            mov edx, esi
            call ApplySmashTriggerEffect
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            test eax, eax
            je L004f18b8
            mov eax, dword ptr [esp + 0x898]
            test eax, eax
            jne L004f18b8
            mov ecx, dword ptr [esp + 0x894]
            mov edx, dword ptr [esp + 0x888]
            mov eax, dword ptr [esp + 0x884]
            push ecx
            push ebp
            push edi
            push edx
            push eax
    L004f18af:
            mov edx, ebx
            mov ecx, esi
            call ApplySmashTriggerNumber
    L004f18b8:
            fld dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x870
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
