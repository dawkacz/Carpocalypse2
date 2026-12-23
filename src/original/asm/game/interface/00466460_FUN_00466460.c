/* Original assembly of FUN_00466460. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00466460
void C2_NAKED C2_HOOK_FASTCALL FUN_00466460(br_actor* pActor, int pX, int pY) {
    __asm {
            sub esp, 0x30
            push esi
            mov esi, ecx
            test esi, esi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], esi
            je L004666de
            push edi
            push ebp
            push ebx
            lea eax, [esp + 0x28]
            push esi
            push eax
            call BrActorToBounds
            fld dword ptr [esp + 0x3c]
            fsub dword ptr [esp + 0x30]
            add esp, 8
            add esi, 0x2c
            push 0x71c
            push esi
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x40]
            fsub dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x44]
            fsub dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x18]
            call BrMatrix34PostRotateY
            add esp, 8
            push 0
            push 0
            call BrActorAllocate
            add esp, 8
            mov ebx, eax
            push 0
            push 3
            call BrActorAllocate
            add esp, 8
            mov esi, eax
            push 0
            push 2
            call BrActorAllocate
            mov ecx, dword ptr [esi + 0x5c]
            mov edi, eax
            add esp, 8
            mov byte ptr [ecx + 4], 4
            mov edx, dword ptr [esi + 0x5c]
            lea ebp, [edi + 0x2c]
            push 0xfc72
            mov word ptr [edx + 6], 0x1554
            mov eax, dword ptr [esi + 0x5c]
            push ebp
            mov dword ptr [eax + 8], 0x3dcccccd
            mov ecx, dword ptr [esi + 0x5c]
            mov edx, dword ptr [gCamera_yon]
            mov dword ptr [ecx + 0xc], edx
            mov eax, dword ptr [edi + 0x5c]
            mov byte ptr [eax + 4], 1
            call BrMatrix34PostRotateX
            add esp, 8
            push 0xc004
            push ebp
            call BrMatrix34PostRotateY
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [esp + 0x20]
            mov ecx, dword ptr [edi + 0x5c]
            add esp, 8
            mov dword ptr [ecx + 8], 0xffffff
            mov edx, dword ptr [edi + 0x5c]
            fnstsw ax
            mov dword ptr [edx + 0xc], 0x3f000000
            test ah, 0x41
            jne L00466574
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0046656a
            mov eax, dword ptr [esp + 0x14]
            jmp L00466591
    L0046656a:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], ecx
            jmp L00466595
    L00466574:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0046658d
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], edx
            jmp L00466595
    L0046658d:
            mov eax, dword ptr [esp + 0x18]
    L00466591:
            mov dword ptr [esp + 0x10], eax
    L00466595:
            fld qword ptr [gDouble_0058a050]
            fld qword ptr [gDouble_0058a050]
            fsin
            fxch st(1)
            fcos
            fst dword ptr [esp + 0x18]
            fdivp st(1), st(0)
            fdivr dword ptr [esp + 0x10]
            fmul qword ptr [gDouble_0058a058]
            fst dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_0058a060]
            fnstsw ax
            test ah, 0x41
            jne L004665ce
            fld dword ptr [esp + 0x10]
            jmp L004665d4
    L004665ce:
            fld qword ptr [gDouble_0058a060]
    L004665d4:
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_0058a060]
            fnstsw ax
            test ah, 0x41
            jne L004665ef
            fld dword ptr [esp + 0x10]
            fstp qword ptr [esp + 0x18]
            jmp L004665ff
    L004665ef:
            mov dword ptr [esp + 0x18], 0x9999999a
            mov dword ptr [esp + 0x1c], 0x3fb99999
    L004665ff:
            push ecx
            lea ebp, [esi + 0x2c]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld qword ptr [esp + 0x1c]
            fmul qword ptr [gDouble_0058a068]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0
            push ebp
            call BrMatrix34Translate
            add esp, 0x10
            push 0xeaac
            push ebp
            call BrMatrix34PreRotateX
            add esp, 8
            push esi
            push ebx
            call BrActorAdd
            add esp, 8
            push edi
            push ebx
            call BrActorAdd
            add esp, 8
            push edi
            call BrLightEnable
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [gBack_screen]
            add esp, 4
            add ecx, 0x5a
            add edx, 0x14
            push 0x3c
            push 0x64
            push ecx
            push edx
            push eax
            call BrPixelmapAllocateSub
            mov ecx, dword ptr [gDepth_buffer]
            add esp, 0x14
            mov ebp, eax
            push -1
            push ecx
            call BrPixelmapFill
            add esp, 8
            push 0
            push ebp
            call BrPixelmapFill
            mov edx, dword ptr [gDepth_buffer]
            add esp, 8
            push edx
            push ebp
            push esi
            push ebx
            call BrZbsSceneRenderBegin
            mov eax, dword ptr [esp + 0x34]
            add esp, 0x10
            push eax
            call BrZbsSceneRenderAdd
            add esp, 4
            call BrZbsSceneRenderEnd
            push esi
            call BrActorRemove
            add esp, 4
            push esi
            call BrActorFree
            add esp, 4
            push edi
            call BrActorRemove
            add esp, 4
            push edi
            call BrActorFree
            add esp, 4
            push ebx
            call BrActorFree
            add esp, 4
            pop ebx
            pop ebp
            pop edi
    L004666de:
            pop esi
            add esp, 0x30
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
    }
}
