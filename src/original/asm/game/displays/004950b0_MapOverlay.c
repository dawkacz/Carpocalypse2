/* Original assembly of MapOverlay. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004950b0
void C2_NAKED C2_HOOK_FASTCALL MapOverlay(void) {
    __asm {
            sub esp, 0x38
            mov eax, dword ptr [gPlayer_car_master_actor]
            push ebx
            push ebp
            push esi
            push edi
            add eax, 0x50
            push offset gCurrent_race+0xed4
            push eax
            push offset gOrigin_map
            call BrMatrix34ApplyP
            mov edi, dword ptr [gINT_0074ab94]
            mov ebx, dword ptr [gINT_0074abec]
            mov eax, edi
            add esp, 0xc
            cdq
            sub eax, edx
            sar eax, 1
            mov dword ptr [esp + 0x10], eax
            mov eax, ebx
            fild dword ptr [esp + 0x10]
            cdq
            fsubr dword ptr [gOrigin_map]
            sub eax, edx
            sar eax, 1
            fstp dword ptr [gOrigin_headup_map]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fsubr dword ptr [gOrigin_map+0x4]
            fstp dword ptr [gOrigin_headup_map+0x4]
            fld dword ptr [gOrigin_headup_map]
            fsub qword ptr [gMatchDouble_0058a348]
            call _ftol
            fld dword ptr [gOrigin_headup_map+0x4]
            fsub qword ptr [gMatchDouble_0058a348]
            mov esi, eax
            mov dword ptr [gINT_0068c878], esi
            call _ftol
            mov ecx, eax
            test esi, esi
            mov dword ptr [gINT_0068c874], ecx
            jl L00495168
            test ecx, ecx
            jl L00495168
            mov ebp, dword ptr [gCurrent_race+0xf04]
            xor edx, edx
            mov dx, word ptr [ebp + 0x34]
            cmp esi, edx
            jg L00495168
            xor eax, eax
            mov ax, word ptr [ebp + 0x36]
            cmp ecx, eax
            jle L00495197
    L00495168:
            mov ecx, dword ptr [gMap_overlay]
            push 0
            push ecx
            call BrPixelmapFill
            mov ebp, dword ptr [gCurrent_race+0xf04]
            mov edi, dword ptr [gINT_0074ab94]
            mov ebx, dword ptr [gINT_0074abec]
            mov esi, dword ptr [gINT_0068c878]
            mov ecx, dword ptr [gINT_0068c874]
            add esp, 8
    L00495197:
            cmp edi, ebx
            jle L004951c7
            mov eax, edi
            push edi
            sub eax, ebx
            push edi
            cdq
            sub eax, edx
            mov edx, dword ptr [gMap_overlay]
            sar eax, 1
            sub ecx, eax
            mov dword ptr [gINT_0068d890], 0
            push ecx
            push esi
            push ebp
            push 0
            push 0
            mov dword ptr [gINT_0068c858], eax
            push edx
            jmp L004951f0
    L004951c7:
            mov eax, ebx
            push ebx
            sub eax, edi
            push ebx
            cdq
            sub eax, edx
            push ecx
            sar eax, 1
            sub esi, eax
            mov dword ptr [gINT_0068d890], eax
            mov eax, dword ptr [gMap_overlay]
            push esi
            push ebp
            push 0
            push 0
            mov dword ptr [gINT_0068c858], 0
            push eax
    L004951f0:
            call BrPixelmapRectangleCopy
            fild dword ptr [gINT_0068c858]
            fild dword ptr [gINT_0068d890]
            mov ecx, dword ptr [gProgram_state+0xbc]
            add esp, 0x20
            add ecx, 0x2c
            fsubr dword ptr [gOrigin_headup_map]
            fxch st(1)
            fsubr dword ptr [gOrigin_headup_map+0x4]
            fxch st(1)
            fsubr dword ptr [gCurrent_race+0xef8]
            fxch st(1)
            fsubr dword ptr [gCurrent_race+0xefc]
            fxch st(1)
            fstp dword ptr [gCurrent_race+0xef8]
            push offset gCurrent_race+0xed4
            push ecx
            fstp dword ptr [gCurrent_race+0xefc]
            push offset gCar_in_map_space
            call BrMatrix34Mul
            fld dword ptr [gCar_in_map_space]
            fld dword ptr [gCar_in_map_space+0x4]
            fld dword ptr [gCar_in_map_space+0x18]
            fld dword ptr [gCar_in_map_space+0x1c]
            _emit 0xd9
        _emit 0x05
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            _emit 0xd9
        _emit 0x05
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fxch st(5)
            fstp dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            add esp, 0xc
            lea edx, [esp + 0x30]
            fstp dword ptr [esp + 0x3c]
            push edx
            push offset gMatrix23_0068c880
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x4c]
            call BrMatrix23LPNormalise
            mov ecx, dword ptr [gMap_overlay]
            add esp, 8
            call DoMapOverlays
            fild dword ptr [gINT_0068c858]
            fild dword ptr [gINT_0068d890]
            fsubr dword ptr [gOrigin_headup_map]
            fxch st(1)
            fsubr dword ptr [gOrigin_headup_map+0x4]
            fxch st(1)
            fadd dword ptr [gCurrent_race+0xef8]
            fxch st(1)
            fadd dword ptr [gCurrent_race+0xefc]
            fxch st(1)
            fstp dword ptr [gCurrent_race+0xef8]
            fstp dword ptr [gCurrent_race+0xefc]
            call PDGetTotalTime
            mov ecx, 1
            mov edi, eax
            call PossibleLock
            mov eax, dword ptr [gMini_map_visible]
            test eax, eax
            je L0049535d
            mov eax, dword ptr [gMap_overlay]
            test eax, eax
            je L0049535d
            mov ecx, dword ptr [gMap_trans]
            mov dx, word ptr [gHeadup_map_h]
            push ecx
            mov cx, word ptr [gHeadup_map_w]
            push edx
            mov edx, dword ptr [gINT_0068c858]
            push ecx
            mov ecx, dword ptr [gINT_0074ab88]
            add edx, ecx
            mov ecx, dword ptr [gINT_0074ab8c]
            push edx
            mov edx, dword ptr [gINT_0068d890]
            add edx, ecx
            mov ecx, offset gMatrix23_0068c880
            push edx
            mov dx, word ptr [gHeadup_map_y]
            push eax
            mov eax, dword ptr [gHeadup_map_x]
            add eax, 8
            push edx
            mov edx, dword ptr [gBack_screen]
            push eax
            call DRPixelmapRotatedAndFeatheredCopy
    L0049535d:
            call InitMap
            mov eax, dword ptr [gMini_map]
            mov bx, word ptr [eax + 0x30]
            mov cx, bx
            mov dword ptr [esp + 0x20], ebx
            shr cx, 1
            mov word ptr [eax + 0x30], cx
            mov esi, dword ptr [gMini_map]
            call PDGetTotalTime
            mov ecx, dword ptr [gMini_map_visible]
            test ecx, ecx
            jne L00495397
            cmp dword ptr [gMap_view], 2
            jne L004953c6
    L00495397:
            mov ecx, dword ptr [gCheckpoint_finder_enabled]
            test ecx, ecx
            je L004953c6
            mov edx, dword ptr [gCurrent_race+0x98]
            mov ecx, dword ptr [edx + 0x210]
            test ecx, ecx
            je L004953b6
            cmp ecx, 3
            jne L004953c6
    L004953b6:
            push 0
            push offset CheckpointLine
            mov edx, eax
            mov ecx, esi
            call DoSomeThingsToCheckpoints
    L004953c6:
            mov eax, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [eax + 0x210]
            cmp eax, 4
            jl L004953f0
            mov eax, dword ptr [gINT_0068d6f4]
            test eax, eax
            jl L00495549
            fld dword ptr [gFLOAT_0074abc4]
            mov ecx, offset gVector2_0068d8b0
            jmp L0049541f
    L004953f0:
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            jne L00495407
            test eax, eax
            je L00495407
            cmp eax, 1
            jne L00495549
    L00495407:
            mov eax, dword ptr [gTarget_lock_car_2]
            test eax, eax
            je L00495549
            fld dword ptr [gFLOAT_0074ab90]
            mov ecx, offset gVector2_0068d6d8
    L0049541f:
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0074abb8]
            fnstsw ax
            test ah, 0x41
            jne L00495549
            push offset gMatrix23_0068c880
            lea edx, [esp + 0x1c]
            push ecx
            push edx
            call BrMatrix23TApplyV
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fsqrt
            mov eax, dword ptr [gCurrent_graf_data]
            add esp, 0xc
            fxch st(2)
            faddp st(1), st(0)
            fild dword ptr [eax + 0x51c]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fsqrt
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_0058a354]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fsubp st(1), st(0)
            fnstsw ax
            test ah, 0x41
            jne L004954b3
            fld dword ptr [esp + 0x10]
            fdivr qword ptr [gMatchDouble_0058a358]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            jmp L004954bf
    L004954b3:
            fld dword ptr [gMatchFloat_0058a360]
            _emit 0xd9
        _emit 0x05
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
    L004954bf:
            fld st(2)
            fmul st(0), st(2)
            fild dword ptr [gINT_0074abd4]
            fxch st(1)
            fabs
            fxch st(1)
            fld st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004954e0
            fdivrp st(1), st(0)
            fmulp st(3), st(0)
            jmp L004954e4
    L004954e0:
            fstp st(0)
            fstp st(0)
    L004954e4:
            mov eax, dword ptr [gMini_map_visible]
            test eax, eax
            jne L004954f6
            cmp dword ptr [gMap_view], 2
            jne L00495543
    L004954f6:
            fild dword ptr [gINT_0074abd0]
            fld st(3)
            fmul st(0), st(2)
            push 0x4b
            push 0x34
            fsubp st(1), st(0)
            call _ftol
            fstp st(0)
            fild dword ptr [gINT_0074abd4]
            fxch st(2)
            fmul st(0), st(1)
            push eax
            fsubp st(2), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            call _ftol
            mov ecx, dword ptr [gINT_0074abd0]
            mov edx, dword ptr [gINT_0074abd4]
            push eax
            push ecx
            add edx, 8
            mov ecx, esi
            fstp st(0)
            call FancyDrawLine
            jmp L00495549
    L00495543:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00495549:
            mov eax, dword ptr [gMini_map]
            mov word ptr [eax + 0x30], bx
            mov eax, dword ptr [gMini_map_visible]
            test eax, eax
            je L00495645
            mov ecx, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [ecx + 0x210]
            test eax, eax
            je L00495574
            cmp eax, 3
            jne L00495588
    L00495574:
            mov ecx, dword ptr [gMini_map]
            push 1
            push offset DrawOffsetCheckpoint
            mov edx, edi
            call DoSomeThingsToCheckpoints
    L00495588:
            mov eax, dword ptr [gMini_map]
            cmp byte ptr [eax + 0x2c], 3
            jne L0049559b
            mov word ptr [eax + 0x30], 0
            jmp L0049559f
    L0049559b:
            shr word ptr [eax + 0x30], 1
    L0049559f:
            mov eax, dword ptr [gHeadup_map_w]
            mov ecx, dword ptr [gHeadup_map_y]
            cdq
            sub eax, edx
            mov edx, dword ptr [gHeadup_map_x]
            sar eax, 1
            lea eax, [eax + edx + 8]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gHeadup_map_h]
            fild dword ptr [esp + 0x14]
            cdq
            fstp dword ptr [esp + 0x24]
            sub eax, edx
            sar eax, 1
            add eax, ecx
            mov ecx, dword ptr [gMini_map_arrow_z]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gNet_mode]
            fild dword ptr [esp + 0x14]
            test eax, eax
            mov dword ptr [esp + 0x2c], ecx
            fstp dword ptr [esp + 0x28]
            je L0049561f
            mov eax, dword ptr [gProgram_state+0x130]
            test eax, eax
            je L0049561f
            mov ecx, offset gProgram_state+0xac
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            je L00495612
            or eax, 0xffffffff
            jmp L00495632
    L00495612:
            mov edx, dword ptr [gProgram_state+0x130]
            xor eax, eax
            mov al, byte ptr [edx + 0x3c]
            jmp L00495632
    L0049561f:
            mov eax, dword ptr [gProgram_state+0x280]
            mov ecx, dword ptr [gCar_map_colours]
            neg eax
            sbb eax, eax
            not eax
            and eax, ecx
    L00495632:
            mov ecx, dword ptr [gBack_screen]
            push eax
            lea eax, [esp + 0x28]
            xor edx, edx
            push eax
            call DrawArrow
    L00495645:
            mov eax, dword ptr [gMini_map_visible]
            mov esi, dword ptr [gMini_map]
            test eax, eax
            jne L00495661
            cmp dword ptr [gMap_view], 2
            jne L004959c5
    L00495661:
            mov eax, dword ptr [gTarget_lock_car_2]
            test eax, eax
            je L004959c5
            mov ecx, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [ecx + 0x518]
            mov ecx, dword ptr [gPlayer_car_master_actor]
            mov dword ptr [esp + 0x14], edx
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [eax + 0x50]
            fimul dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_0058a368]
            fmul qword ptr [gMatchDouble_0058a370]
            call _ftol
            mov dword ptr [esp + 0x18], eax
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            shr eax, 1
            mov ebp, eax
            fmul qword ptr [gMatchDouble_0058a378]
            mov dword ptr [esp + 0x10], ebp
            call _ftol
            mov edx, dword ptr [gBack_screen]
            mov edi, eax
            mov al, byte ptr [edx + 0x2c]
            sub al, 5
            neg al
            sbb eax, eax
            and eax, 0xffffe120
            add eax, 0x3dc7
            push eax
            push edi
            push 3
            push edi
            push 1
            push esi
            call BrPixelmapLine
            mov ecx, dword ptr [gBack_screen]
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            add esp, 0x18
            mov dl, byte ptr [ecx + 0x2c]
            sub eax, edi
            sub dl, 5
            neg dl
            sbb edx, edx
            and edx, 0xffffe120
            add edx, 0x3dc7
            push edx
            push eax
            push 3
            push eax
            push 1
            push esi
            call BrPixelmapLine
            mov eax, dword ptr [gBack_screen]
            add esp, 0x18
            lea ebx, [edi + 1]
            mov cl, byte ptr [eax + 0x2c]
            mov dword ptr [esp + 0x18], ebx
            sub cl, 5
            neg cl
            sbb ecx, ecx
            xor edx, edx
            mov dx, word ptr [esi + 0x36]
            and ecx, 0xffffe120
            sub edx, edi
            add ecx, 0x3dc7
            dec edx
            push ecx
            push edx
            push 0
            push ebx
            push 0
            push esi
            call BrPixelmapLine
            mov eax, dword ptr [gBack_screen]
            add esp, 0x18
            mov cl, byte ptr [eax + 0x2c]
            sub cl, 5
            neg cl
            sbb ecx, ecx
            xor edx, edx
            and ecx, 0xffffe120
            mov dx, word ptr [esi + 0x36]
            add ecx, 0x3dc7
            sub edx, edi
            push ecx
            dec edx
            push edx
            push 4
            push ebx
            push 4
            push esi
            call BrPixelmapLine
            mov eax, dword ptr [gBack_screen]
            add esp, 0x18
            mov cl, byte ptr [eax + 0x2c]
            sub cl, 5
            neg cl
            sbb ecx, ecx
            and ecx, 0xffff8020
            add ecx, 0xffdf
            push ecx
            push ebp
            push 4
            push ebp
            push 0
            push esi
            call BrPixelmapLine
            mov edx, dword ptr [gBack_screen]
            add esp, 0x18
            mov al, byte ptr [edx + 0x2c]
            sub al, 5
            neg al
            sbb eax, eax
            and eax, 0xffffe560
            add eax, 0x3546
            push eax
            push edi
            push 0
            push esi
            call BrPixelmapPixelSet
            mov ecx, dword ptr [gBack_screen]
            add esp, 0x10
            mov dl, byte ptr [ecx + 0x2c]
            sub dl, 5
            neg dl
            sbb edx, edx
            and edx, 0xffffe560
            add edx, 0x3546
            push edx
            push edi
            push 4
            push esi
            call BrPixelmapPixelSet
            mov eax, dword ptr [gBack_screen]
            add esp, 0x10
            mov cl, byte ptr [eax + 0x2c]
            sub cl, 5
            neg cl
            sbb ecx, ecx
            xor edx, edx
            mov dx, word ptr [esi + 0x36]
            and ecx, 0xffffe560
            add ecx, 0x3546
            sub edx, edi
            push ecx
            push edx
            push 0
            push esi
            call BrPixelmapPixelSet
            mov eax, dword ptr [gBack_screen]
            add esp, 0x10
            mov cl, byte ptr [eax + 0x2c]
            sub cl, 5
            neg cl
            sbb ecx, ecx
            and ecx, 0xffffe560
            add ecx, 0x3546
            xor edx, edx
            mov dx, word ptr [esi + 0x36]
            push ecx
            sub edx, edi
            push edx
            push 4
            push esi
            call BrPixelmapPixelSet
            mov eax, dword ptr [gPlayer_car_master_actor]
            mov ecx, dword ptr [gTarget_lock_car_2]
            add esp, 0x10
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ecx + 0x50]
            fld st(0)
            fabs
            fcomp qword ptr [gMatchDouble_0058a380]
            fnstsw ax
            test ah, 0x41
            jne L004958a8
            call _ftol
            mov ecx, eax
            call sign
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a380]
    L004958a8:
            fmul qword ptr [gMatchDouble_0058a370]
            fld st(0)
            fabs
            fcomp qword ptr [gMatchDouble_0058a378]
            fnstsw ax
            test ah, 1
            je L004958c5
            fstp st(0)
            mov ebx, ebp
            jmp L004958e0
    L004958c5:
            mov edx, ebp
            sub edx, edi
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            fmul st(0), st(1)
            fiadd dword ptr [esp + 0x10]
            call _ftol
            fstp st(0)
            mov ebx, eax
    L004958e0:
            cmp ebx, edi
            jg L004958ea
            mov ebx, dword ptr [esp + 0x18]
            jmp L004958f9
    L004958ea:
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            sub eax, edi
            cmp ebx, eax
            jl L004958f9
            lea ebx, [eax - 1]
    L004958f9:
            cmp ebx, ebp
            jge L0049595a
            mov eax, dword ptr [gBack_screen]
            dec ebp
            mov cl, byte ptr [eax + 0x2c]
            sub cl, 5
            neg cl
            sbb ecx, ecx
            and ecx, 0xfffffda0
            add ecx, 0x4df
            push ecx
            push ebp
            push 1
            push ebx
            push 1
            push esi
            call BrPixelmapLine
            mov edx, dword ptr [gBack_screen]
            add esp, 0x18
            mov al, byte ptr [edx + 0x2c]
            sub al, 5
            neg al
            sbb eax, eax
            and eax, 0xffffe800
            add eax, 0x301f
            push eax
            push ebp
            push 2
            push ebx
            push 2
            push esi
            call BrPixelmapLine
            add esp, 0x18
            push 0x15
            push ebp
            push 3
            push ebx
            jmp L004959ba
    L0049595a:
            jle L004959c5
            mov ecx, dword ptr [gBack_screen]
            inc ebp
            mov dl, byte ptr [ecx + 0x2c]
            sub dl, 5
            neg dl
            sbb edx, edx
            and edx, 0xfffffda0
            add edx, 0x4df
            push edx
            push ebx
            push 1
            push ebp
            push 1
            push esi
            call BrPixelmapLine
            mov eax, dword ptr [gBack_screen]
            add esp, 0x18
            mov cl, byte ptr [eax + 0x2c]
            sub cl, 5
            neg cl
            sbb ecx, ecx
            and ecx, 0xffffe800
            add ecx, 0x301f
            push ecx
            push ebx
            push 2
            push ebp
            push 2
            push esi
            call BrPixelmapLine
            add esp, 0x18
            push 0x15
            push ebx
            push 3
            push ebp
    L004959ba:
            push 3
            push esi
            call BrPixelmapLine
            add esp, 0x18
    L004959c5:
            mov eax, dword ptr [gMini_map]
            mov dx, word ptr [esp + 0x20]
            mov ecx, 1
            mov word ptr [eax + 0x30], dx
            call PossibleUnlock
            cmp dword ptr [gHeadup_detail_level], 2
            jle L004959eb
            call DoOpponentStatusHeadup
    L004959eb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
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
