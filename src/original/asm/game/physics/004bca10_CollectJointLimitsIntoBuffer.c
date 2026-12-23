/* Original assembly of CollectJointLimitsIntoBuffer. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bca10
extern int C2_NAKED C2_HOOK_FASTCALL CollectJointLimitsIntoBuffer(tPhysics_object* pObject, tQuickHinge_record* pRecords, int pCount, int pMaxRecords) {
    __asm {
            sub esp, 0x70
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            xor ebx, ebx
            mov eax, dword ptr [ebp + 0x188]
            mov edi, edx
            cmp eax, ebx
            mov dword ptr [esp + 0x28], edi
            je L004bcfc7
            mov eax, dword ptr [ebp + 0x230]
            cmp eax, ebx
            mov dword ptr [esp + 0x10], eax
            jne L004bca4c
            mov edx, 0x676920
            mov ecx, 0xb
            call PhysicsError
    L004bca4c:
            mov eax, dword ptr [ebp + 0x188]
            mov dword ptr [esp + 0x14], ebx
            cmp dword ptr [eax + 0x50], ebx
            jle L004bcfc7
            mov ecx, dword ptr [esp + 0x84]
            lea ecx, [ecx + ecx*2]
            shl ecx, 5
            lea esi, [ecx + edi]
            lea edx, [esi + 0x2c]
            lea edi, [esi + 0x38]
            mov dword ptr [esp + 0x18], edx
    L004bca79:
            mov ecx, dword ptr [esp + 0x84]
            mov edx, dword ptr [esp + 0x88]
            cmp ecx, edx
            jge L004bcfc3
            mov ecx, dword ptr [ebx + eax + 0x54]
            sub ecx, 0
            je L004bccaa
            dec ecx
            je L004bcab3
            mov edx, 0x676920
            mov ecx, 8
            call PhysicsError
            jmp L004bcfa6
    L004bcab3:
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x50]
            push edx
            push ecx
            lea edx, [ebx + eax + 0x88]
            lea ecx, [ebx + eax + 0x7c]
            push edx
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            lea edx, [ebx + eax + 0x68]
            push edx
            lea eax, [ebx + eax + 0x5c]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [ebp]
            push eax
            add edx, 0x2c
            add ecx, 0x2c
            call BuildUniversalJointAxes
            mov edx, dword ptr [ebp + 0x188]
            lea ecx, [ebx + edx]
            fld dword ptr [ecx + 0x88]
            lea edx, [ecx + 0x88]
            fmul dword ptr [esp + 0x50]
            fld dword ptr [ecx + 0x90]
            fmul dword ptr [esp + 0x58]
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x8c]
            fmul dword ptr [esp + 0x54]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x58]
            fsub qword ptr [gDOUBLE_0058a808]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004bcc99
            mov eax, dword ptr [esp + 0x10]
            push edi
            add eax, 0x8c
            mov dword ptr [esp + 0x28], eax
            lea eax, [esp + 0x48]
            push eax
            push edx
            lea edx, [ecx + 0x7c]
            lea eax, [ecx + 0x68]
            push edx
            mov edx, dword ptr [esp + 0x34]
            add ecx, 0x5c
            push eax
            push ecx
            lea ecx, [ebp + 0x8c]
            call BuildUniversalJointAxes
            mov ecx, dword ptr [ebp + 0x188]
            fld dword ptr [ebx + ecx + 0x90]
            lea eax, [ebx + ecx]
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x8c]
            fmul dword ptr [esp + 0x48]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x88]
            fmul dword ptr [esp + 0x44]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [eax + 0x58]
            fnstsw ax
            test ah, 0x41
            jne L004bcc99
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x4c]
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x48]
            fxch st(4)
            fmul dword ptr [esp + 0x54]
            fxch st(4)
            fmul dword ptr [esp + 0x58]
            fsubp st(4), st(0)
            fsubp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fxch st(2)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            _emit 0xd9
        _emit 0x07
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 1
            je L004bcc31
            _emit 0xd9
        _emit 0x07
            fchs
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esi + 0x3c]
            fchs
            fstp dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fchs
            fstp dword ptr [esi + 0x40]
    L004bcc31:
            mov edx, dword ptr [esp + 0x24]
            lea eax, [esp + 0x2c]
            push edx
            push edi
            push eax
            call BrMatrix34ApplyV
            mov edx, dword ptr [esp + 0x24]
            add esp, 0xc
            lea eax, [ebp + 0x8c]
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            add esi, 0x60
            add edi, 0x60
            fstp dword ptr [esi - 0x60]
            mov dword ptr [esi - 4], 0xb
            mov dword ptr [esi - 0x5c], ebp
            mov dword ptr [esi - 0x58], eax
            mov eax, dword ptr [esp + 0x84]
            inc eax
            mov dword ptr [esp + 0x84], eax
            mov eax, dword ptr [esp + 0x18]
            add eax, 0x60
            mov dword ptr [esp + 0x18], eax
    L004bcc99:
            mov ecx, dword ptr [esp + 0x14]
            inc ecx
            add ebx, 0x20
            mov dword ptr [esp + 0x14], ecx
            jmp L004bcfa6
    L004bccaa:
            mov ecx, dword ptr [ebp]
            lea edx, [ebx + eax + 0x5c]
            add ecx, 0x2c
            lea eax, [esp + 0x38]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea eax, [esp + 0x38]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x74]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov edx, dword ptr [ebp + 0x188]
            add esp, 0xc
            fld dword ptr [ebx + edx + 0x68]
            lea ecx, [ebx + edx]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [ecx + 0x6c]
            fmul dword ptr [esp + 0x78]
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x70]
            fmul dword ptr [esp + 0x7c]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x1c]
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            je L004bcfa6
            lea eax, [ebp + 0x8c]
            add ecx, 0x5c
            push eax
            lea eax, [esp + 0x3c]
            push ecx
            push eax
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea edx, [esp + 0x38]
            lea eax, [ecx + 0x8c]
            mov dword ptr [esp + 0x24], eax
            push eax
            lea eax, [esp + 0x60]
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [ebp + 0x188]
            add esp, 0xc
            fld dword ptr [ebx + ecx + 0x68]
            lea eax, [ebx + ecx]
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x60]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x70]
            fmul dword ptr [esp + 0x64]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 1
            jne L004bcfa6
            fld dword ptr [esp + 0x20]
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            je L004bcda7
            mov eax, dword ptr [ebp + 0xf0]
            test eax, eax
            je L004bcfa6
    L004bcda7:
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x1e
            mov dword ptr [esi + 0x5c], 0xb
            mov dword ptr [esi + 4], ebp
            mov dword ptr [esi + 8], edx
            mov eax, dword ptr [ebp + 0x188]
            add eax, ebx
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x68]
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fsubp st(2), st(0)
            faddp st(2), st(0)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fsqrt
            fcom qword ptr [gDOUBLE_0058a810]
            fnstsw ax
            test ah, 0x41
            jne L004bce5a
            fld dword ptr [esp + 0x2c]
            fdiv st(0), st(1)
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esp + 0x30]
            fdiv st(0), st(1)
            fstp dword ptr [esi + 0x3c]
            fld dword ptr [esp + 0x34]
            fdiv st(0), st(1)
            fstp dword ptr [esi + 0x40]
            fstp st(0)
            jmp L004bcf12
    L004bce5a:
            lea eax, [ebp + 0x8c]
            lea ecx, [ebp + 0x74]
            push eax
            lea edx, [esp + 0x30]
            push ecx
            push edx
            fstp st(0)
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x30]
            add esp, 0xc
            lea eax, [esp + 0x2c]
            push ecx
            push eax
            push edi
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [eax + 0x74]
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esi + 0x3c]
            fsub dword ptr [eax + 0x78]
            fstp dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fsub dword ptr [eax + 0x7c]
            fst dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x3c]
            _emit 0xd9
        _emit 0x07
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_0058a7fc]
            fnstsw ax
            test ah, 0x41
            jne L004bcf02
            fdivr qword ptr [gDOUBLE_0058a780]
            _emit 0xd9
        _emit 0x07
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esi + 0x3c]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x40]
            fstp st(0)
            jmp L004bcf12
    L004bcf02:
            xor eax, eax
            mov dword ptr [edi], 0x3f800000
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x40], eax
            fstp st(0)
    L004bcf12:
            mov edx, dword ptr [esp + 0x24]
            lea eax, [esp + 0x2c]
            push edx
            push edi
            push eax
            call BrMatrix34ApplyV
            mov edx, dword ptr [esp + 0x24]
            add esp, 0xc
            lea eax, [ebp + 0x8c]
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [ebp + 0x188]
            add esp, 0xc
            add esi, 0x60
            add edi, 0x60
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [esi - 0x4c], ecx
            mov edx, dword ptr [ebp + 0x188]
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [esi - 0x48], eax
            mov ecx, dword ptr [ebp + 0x188]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [esi - 0x44], edx
            mov eax, dword ptr [ebp + 0x188]
            mov ecx, dword ptr [eax + 0x14]
            mov dword ptr [esi - 0x40], ecx
            mov edx, dword ptr [ebp + 0x188]
            mov eax, dword ptr [edx + 0x18]
            mov dword ptr [esi - 0x3c], eax
            mov ecx, dword ptr [ebp + 0x188]
            mov eax, dword ptr [esp + 0x84]
            mov edx, dword ptr [ecx + 0x1c]
            inc eax
            mov dword ptr [esp + 0x84], eax
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [esi - 0x38], edx
            add eax, 0x60
            mov dword ptr [esp + 0x18], eax
    L004bcfa6:
            mov eax, dword ptr [ebp + 0x188]
            mov ecx, dword ptr [esp + 0x14]
            inc ecx
            add ebx, 0x20
            mov edx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x14], ecx
            cmp ecx, edx
            jl L004bca79
    L004bcfc3:
            mov edi, dword ptr [esp + 0x28]
    L004bcfc7:
            mov eax, dword ptr [ebp + 0x18c]
            xor ebx, ebx
            cmp eax, ebx
            je L004bd4d1
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x14], ebx
            cmp ecx, ebx
            jle L004bd4d1
            mov dword ptr [esp + 0x20], ebx
    L004bcfea:
            mov ecx, dword ptr [ebx + eax + 0x54]
            sub ecx, 0
            je L004bd367
            sub ecx, 0xa
            je L004bd244
            dec ecx
            je L004bd017
            mov edx, 0x676920
            mov ecx, 8
            call PhysicsError
            jmp L004bd487
    L004bd017:
            lea ecx, [ebp + 0x8c]
            add eax, 0x38
            push ecx
            lea edx, [esp + 0x6c]
            push eax
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [ebp + 0x180]
            fld dword ptr [ebp + 0x184]
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [ebp + 0x18c]
            fld dword ptr [ebp + 0x17c]
            fld dword ptr [eax + 0x58]
            fld dword ptr [eax + 0x54]
            fxch st(4)
            fmul dword ptr [esp + 0x78]
            fxch st(3)
            fmul dword ptr [esp + 0x7c]
            fld dword ptr [eax + 0x50]
            fxch st(1)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            fxch st(4)
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fld dword ptr [ebx + ecx + 0x58]
            fxch st(2)
            faddp st(4), st(0)
            fld dword ptr [ebp + 0xb0]
            fld dword ptr [ebp + 0xb4]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(3)
            fmul dword ptr [esp + 0x78]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ebp + 0xb8]
            fmul dword ptr [esp + 0x7c]
            fxch st(2)
            faddp st(3), st(0)
            add esp, 0xc
            faddp st(3), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            fstp dword ptr [esp + 0x18]
            test ah, 0x41
            jne L004bd185
            fld dword ptr [esp + 0x1c]
            fsub qword ptr [gDOUBLE_0058a808]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004bd185
            mov esi, dword ptr [esp + 0x84]
            mov eax, dword ptr [esp + 0x88]
            cmp esi, eax
            je L004bd4b9
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x18]
            lea edx, [esi + esi*2]
            xor ecx, ecx
            fdivp st(1), st(0)
            shl edx, 5
            push ecx
            push ecx
            lea eax, [edx + edi]
            push ecx
            add eax, 0x14
            push eax
            fstp dword ptr [eax - 0x14]
            mov dword ptr [eax - 8], ecx
            mov dword ptr [eax + 0x48], 2
            mov dword ptr [eax - 0x10], ebp
            mov dword ptr [eax - 0xc], ecx
            mov edx, dword ptr [ebp + 0x18c]
            fld dword ptr [edx + 0x38]
            fchs
            fstp dword ptr [eax + 0x18]
            mov edx, dword ptr [ebp + 0x18c]
            fld dword ptr [edx + 0x3c]
            fchs
            fstp dword ptr [eax + 0x1c]
            mov edx, dword ptr [ebp + 0x18c]
            fld dword ptr [edx + 0x40]
            fchs
            fstp dword ptr [eax + 0x20]
            call BrVector3SetFloat
            add esp, 0x10
            inc esi
            mov dword ptr [esp + 0x84], esi
            jmp L004bd487
    L004bd185:
            fld dword ptr [esp + 0x24]
            fsub qword ptr [gDOUBLE_0058a7a0]
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004bd487
            fld dword ptr [esp + 0x24]
            fsub qword ptr [gDOUBLE_0058a818]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004bd487
            mov esi, dword ptr [esp + 0x84]
            mov eax, dword ptr [esp + 0x88]
            cmp esi, eax
            je L004bd4b9
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x18]
            lea eax, [esi + esi*2]
            xor ecx, ecx
            fdivp st(1), st(0)
            shl eax, 5
            add eax, edi
            push ecx
            push ecx
            add eax, 0x14
            push ecx
            push eax
            fstp dword ptr [eax - 0x14]
            mov dword ptr [eax - 8], ecx
            mov dword ptr [eax + 0x48], 2
            mov dword ptr [eax - 0x10], ebp
            mov dword ptr [eax - 0xc], ecx
            mov edx, dword ptr [ebp + 0x18c]
            mov edx, dword ptr [edx + 0x38]
            mov dword ptr [eax + 0x18], edx
            mov edx, dword ptr [ebp + 0x18c]
            mov edx, dword ptr [edx + 0x3c]
            mov dword ptr [eax + 0x1c], edx
            mov edx, dword ptr [ebp + 0x18c]
            mov edx, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x20], edx
            call BrVector3SetFloat
            add esp, 0x10
            inc esi
            mov dword ptr [esp + 0x84], esi
            jmp L004bd487
    L004bd244:
            mov al, byte ptr [ebp + 0x1e0]
            test al, al
            je L004bd487
            mov edx, dword ptr [esp + 0x84]
            xor ecx, ecx
            test edx, edx
            mov dword ptr [gMatchData_00692dd8], 1
            mov dword ptr [esp + 0x24], ecx
            jle L004bd487
            mov eax, edi
    L004bd273:
            mov esi, dword ptr [eax + 4]
            cmp esi, ebp
            mov esi, dword ptr [eax + 8]
            jne L004bd347
            test esi, esi
            jne L004bd2c4
            cmp ecx, edx
            jge L004bd2ac
            mov ebx, edx
            mov edi, eax
            sub ebx, ecx
    L004bd28f:
            lea edx, [edi + 0x60]
            mov ecx, 0x18
            mov esi, edx
            dec ebx
            rep movsd
            mov edi, edx
            jne L004bd28f
            mov edi, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x24]
    L004bd2ac:
            mov edx, dword ptr [esp + 0x84]
            dec edx
            dec ecx
            mov dword ptr [esp + 0x84], edx
            sub eax, 0x60
            jmp L004bd352
    L004bd2c4:
            fld dword ptr [eax + 0x2c]
            fchs
            fld dword ptr [eax + 0x30]
            fchs
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x34]
            fchs
            fstp dword ptr [esp + 0x34]
            fld dword ptr [eax + 0x38]
            fchs
            fstp dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x3c]
            fchs
            fstp dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x40]
            mov esi, dword ptr [esp + 0x30]
            fchs
            fstp dword ptr [eax + 0x34]
            fstp dword ptr [eax + 0x38]
            mov dword ptr [eax + 0x3c], esi
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [eax + 0x40], esi
            mov esi, dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            mov dword ptr [esp + 0x30], esi
            mov esi, dword ptr [eax + 0x1c]
            mov dword ptr [esp + 0x34], esi
            mov esi, dword ptr [eax + 0x20]
            fst dword ptr [esp + 0x2c]
            mov dword ptr [eax + 0x14], esi
            mov esi, dword ptr [eax + 0x24]
            mov dword ptr [eax + 0x18], esi
            mov esi, dword ptr [eax + 0x28]
            mov dword ptr [eax + 0x1c], esi
            mov esi, dword ptr [esp + 0x30]
            fstp dword ptr [eax + 0x20]
            mov dword ptr [eax + 0x24], esi
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [eax + 0x28], esi
            mov esi, dword ptr [eax + 8]
            mov dword ptr [eax + 4], esi
            mov dword ptr [eax + 8], ebp
            jmp L004bd34b
    L004bd347:
            cmp esi, ebp
            jne L004bd352
    L004bd34b:
            mov dword ptr [eax + 0x5c], 0xe
    L004bd352:
            inc ecx
            add eax, 0x60
            cmp ecx, edx
            mov dword ptr [esp + 0x24], ecx
            jl L004bd273
            jmp L004bd487
    L004bd367:
            mov ecx, dword ptr [ebp]
            lea edx, [ebx + eax + 0x5c]
            add ecx, 0x2c
            lea eax, [esp + 0x38]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            mov ecx, dword ptr [ebp + 0x18c]
            add esp, 0xc
            fld dword ptr [ebx + ecx + 0x6c]
            fld dword ptr [ebx + ecx + 0x68]
            fld dword ptr [ebx + ecx + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            lea eax, [ebx + ecx]
            fcom qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            je L004bd485
            mov eax, dword ptr [esp + 0x84]
            mov ecx, dword ptr [esp + 0x88]
            cmp eax, ecx
            je L004bd4c5
            lea edx, [eax + eax*2]
            shl edx, 5
            fstp dword ptr [edx + edi]
            lea ecx, [edx + edi]
            mov dword ptr [ecx + 0x5c], 0xb
            mov dword ptr [ecx + 4], ebp
            mov dword ptr [ecx + 8], 0
            mov eax, dword ptr [ebp + 0x18c]
            add eax, ebx
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x68]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fsubp st(2), st(0)
            faddp st(2), st(0)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            faddp st(1), st(0)
            fsqrt
            fcom qword ptr [gDOUBLE_0058a810]
            fnstsw ax
            test ah, 0x41
            jne L004bd485
            fld dword ptr [esp + 0x2c]
            fdiv st(0), st(1)
            fstp dword ptr [ecx + 0x38]
            fld dword ptr [esp + 0x30]
            fdiv st(0), st(1)
            fstp dword ptr [ecx + 0x3c]
            fld dword ptr [esp + 0x34]
            fdiv st(0), st(1)
            fstp dword ptr [ecx + 0x40]
    L004bd485:
            fstp st(0)
    L004bd487:
            mov eax, dword ptr [ebp + 0x18c]
            mov ecx, dword ptr [esp + 0x14]
            inc ecx
            add ebx, 0x20
            mov edx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x14], ecx
            cmp ecx, edx
            mov dword ptr [esp + 0x20], ebx
            jl L004bcfea
            mov eax, dword ptr [esp + 0x84]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x70
            ret 8
    L004bd4b9:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x70
            ret 8
    L004bd4c5:
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x70
            ret 8
    L004bd4d1:
            mov eax, dword ptr [esp + 0x84]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x70
            ret 8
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
