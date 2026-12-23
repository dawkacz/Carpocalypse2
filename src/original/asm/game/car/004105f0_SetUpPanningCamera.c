/* Original assembly of SetUpPanningCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004105f0
void C2_NAKED C2_HOOK_FASTCALL SetUpPanningCamera(tCar_spec* c) {
    __asm {
            sub esp, 0x7c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            lea eax, [esp + 0xc]
            push edi
            mov ebp, dword ptr [esi + 0x10]
            lea ecx, [esp + 0x74]
            push eax
            push ecx
            lea ebx, [esi + 0x4c]
            push 0x1388
            push -1
            push 0x43cdd6d0
            mov edx, ebx
            mov ecx, esi
            add ebp, 0x2c
            mov dword ptr [gCamera_incident_flag], 0
            call ScanCarsPositions
            fld dword ptr [esp + 0x74]
            _emit 0xd8
        _emit 0x23
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x78]
            fsub dword ptr [esi + 0x50]
            fstp dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x7c]
            fsub dword ptr [esi + 0x54]
            fstp dword ptr [esp + 0x4c]
            call GetTotalTime
            cmp eax, dword ptr [esp + 0x10]
            jae L00410661
            call GetTotalTime
            mov edi, dword ptr [esp + 0x10]
            jmp L0041066c
    L00410661:
            call GetTotalTime
            mov edi, eax
            mov eax, dword ptr [esp + 0x10]
    L0041066c:
            push 0x3fc00000
            push 0x3f4ccccd
            sub edi, eax
            call SRandomBetween
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x24], 0
            fimul dword ptr [esp + 0x20]
            call _ftol
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            mov edi, eax
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_005894b0]
            fnstsw ax
            test ah, 1
            jne L0041070a
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L0041070a
            lea edx, [esp + 0x14]
            mov ecx, edi
            lea eax, [esp + 0x38]
            push edx
            shr ecx, 1
            push eax
            push ecx
            push -1
            push 0x42cdd6d0
            mov edx, ebx
            mov ecx, esi
            call ScanCarsPositions
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L0041073b
            mov edx, dword ptr [ebx]
            mov eax, dword ptr [esi + 0x50]
            mov ecx, dword ptr [esi + 0x54]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
            jmp L0041073b
    L0041070a:
            fld dword ptr [ebp + 0x18]
            fchs
            fstp dword ptr [esp + 0x44]
            fld dword ptr [ebp + 0x1c]
            mov edx, dword ptr [ebx]
            mov eax, dword ptr [esi + 0x50]
            mov ecx, dword ptr [esi + 0x54]
            xor edi, edi
            fchs
            fstp dword ptr [esp + 0x48]
            fld dword ptr [ebp + 0x20]
            fchs
            fstp dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
    L0041073b:
            push 0
            push 0x3f800000
            lea edx, [esp + 0x34]
            push 0
            push edx
            call BrVector3SetFloat
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x40]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x5c]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(3)
            fsubp st(1), st(0)
            add esp, 0x10
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x18]
            fcomp dword ptr [gMatchFloat_00589470]
            fnstsw ax
            test ah, 1
            jne L00410bcc
            push 0x3f800000
            push 0x3eaaaaab
            call SRandomBetween
            fld dword ptr [gMatchFloat_00589484]
            fdiv dword ptr [esp + 0x18]
            push 0x3f800000
            push 0x3eaaaaab
            fmulp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            call SRandomBetween
            fadd st(0), st(0)
            fld dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x38]
            push 0
            fadd dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            mov dword ptr [esp + 0x30], eax
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fxch st(4)
            fst dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x60]
            push 1
            push 0
            fadd dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esp + 0x78]
            lea edx, [esp + 0x68]
            lea ecx, [esp + 0x44]
            fstp dword ptr [esp + 0x7c]
            call CollideCamera2
            lea edx, [esp + 0x68]
            lea ecx, [esp + 0x38]
            push 0
            push 1
            push 0
            call CollideCamera2
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x6c]
            fxch st(4)
            fsub dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fsub dword ptr [esp + 0x38]
            fxch st(4)
            fsub dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            push 0x3c23d70a
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x74]
            fsub dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x5c]
            call SRandomPosNeg
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x50]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x54]
            fxch st(3)
            fmul dword ptr [esp + 0x34]
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcompp
            fnstsw ax
            test ah, 1
            je L0041099d
            fld dword ptr [esp + 0x5c]
            mov ecx, dword ptr [gCamera]
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x60]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x64]
            jmp L004109bb
    L0041099d:
            fld dword ptr [esp + 0x68]
            mov ecx, dword ptr [gCamera]
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x6c]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x70]
    L004109bb:
            mov eax, dword ptr [gCamera]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00410bc2
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x18]
            push ecx
            fld dword ptr [eax + 0x50]
            _emit 0xd8
        _emit 0x23
            push edx
            lea edx, [esp + 0x4c]
            mov ecx, ebx
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ebx + 4]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [ebx + 8]
            lea eax, [esp + 0x88]
            push eax
            fstp dword ptr [esp + 0x58]
            call FindFace
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L00410a55
            lea ecx, [esp + 0x1c]
            lea edx, [esp + 0x2c]
            push ecx
            push edx
            push 0x3e8
            push -1
            push 0x461c4000
            mov edx, ebx
            mov ecx, esi
            call ScanCarsPositions
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0x2c]
            push 0
            push 1
            push 0
            lea edx, [eax + 0x50]
            call CollideCamera2
    L00410a55:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00410bc2
            mov eax, dword ptr [gCamera]
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x18]
            push ecx
            fld dword ptr [eax + 0x50]
            fsub dword ptr [esp + 0x78]
            push edx
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x7c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esp + 0x80]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esp + 0x84]
            lea eax, [esp + 0x88]
            push eax
            fstp dword ptr [esp + 0x58]
            call FindFace
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L00410bba
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x2c], ecx
            shr edi, 4
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], eax
    L00410adc:
            lea ecx, [esp + 0x1c]
            lea edx, [esp + 0x50]
            push ecx
            push edx
            push edi
            call GetTotalTime
            mov ecx, dword ptr [esp + 0x20]
            sub ecx, eax
            mov eax, ecx
            mov ecx, esi
            cdq
            xor eax, edx
            sub eax, edx
            lea edx, [esp + 0x38]
            push eax
            push 0x461c4000
            call ScanCarsPositions
            call ARGetReplayDirection
            neg eax
            sbb eax, eax
            mov ebp, dword ptr [esp + 0x14]
            and eax, 2
            mov edx, dword ptr [esp + 0x50]
            dec eax
            mov ecx, dword ptr [esp + 0x58]
            imul eax, edi
            add ebp, eax
            mov eax, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [gCamera]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x34], ecx
            lea edx, [esp + 0x20]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [esp + 0x50]
            push edx
            lea ecx, [esp + 0x84]
            lea edx, [esp + 0x48]
            fstp dword ptr [esp + 0x48]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esp + 0x5c]
            lea eax, [esp + 0x1c]
            push eax
            push ecx
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x58]
            call FindFace
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L00410ba8
            call GetTotalTime
            mov ecx, dword ptr [esp + 0x14]
            add eax, 0x1388
            cmp ecx, eax
            jb L00410adc
    L00410ba8:
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [gSwitch_time], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7c
            ret
    L00410bba:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L00410bc7
    L00410bc2:
            mov eax, 0x1388
    L00410bc7:
            mov dword ptr [gSwitch_time], eax
    L00410bcc:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7c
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
    }
}
