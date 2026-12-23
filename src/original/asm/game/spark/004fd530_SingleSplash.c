/* Original assembly of SingleSplash. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fd530
void C2_NAKED C2_HOOK_FASTCALL SingleSplash(tPhysics_object* pObject, const br_matrix34* pMatrix, const br_vector3* pVelocity, const br_vector3* pNormal_velocity, const br_vector3* pOmega, const br_vector3* pPoint, const br_vector3* pNormal, tU32 pTime) {
    __asm {
            sub esp, 0x20
            mov eax, dword ptr [gSplash_next]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov edx, eax
            mov esi, dword ptr [esp + 0x40]
            shl edx, 3
            sub edx, eax
            push edi
            push esi
            mov ebp, ecx
            mov eax, dword ptr [edx*4 + gSplash]
            add eax, 0x50
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x48]
            add esp, 0xc
            fld dword ptr [esi + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [eax + 8]
            fxch st(3)
            fmul dword ptr [esi + 4]
            lea ecx, [esp + 0x24]
            push edi
            fsubp st(4), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            lea edx, [esp + 0x1c]
            push ecx
            _emit 0xd8
        _emit 0x08
            fld dword ptr [esi + 4]
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fsubp st(1), st(0)
            push edx
            fstp dword ptr [esp + 0x38]
            call BrMatrix34ApplyV
            mov eax, dword ptr [esp + 0x40]
            add esp, 0xc
            fld dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x00
            fmul qword ptr [gDOUBLE_0058b0c8]
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058b0c8]
            fld dword ptr [eax + 8]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058b0c8]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            faddp st(3), st(0)
            _emit 0xd9
        _emit 0x00
            fxch st(3)
            fsqrt
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(2), st(0)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            faddp st(1), st(0)
            fabs
            fmul dword ptr [gFLOAT_0058b120]
            fsubr dword ptr [esp + 0x3c]
            fmul dword ptr [gFLOAT_0058b124]
            fsub dword ptr [gFLOAT_0058b128]
            fst dword ptr [esp + 0x40]
            fcomp dword ptr [gFLOAT_0058afec]
            fnstsw ax
            test ah, 0x41
            jne L004fd698
            mov dword ptr [esp + 0x40], 0x3f000000
    L004fd698:
            mov eax, dword ptr [esp + 0x38]
            fld dword ptr [eax + 8]
            fld dword ptr [esi + 8]
            fld dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [esi + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004fd6d3
            fld dword ptr [esp + 0x40]
            fmul dword ptr [gFLOAT_0058afec]
            fstp dword ptr [esp + 0x40]
    L004fd6d3:
            mov eax, dword ptr [gSplash_next]
            fld dword ptr [esp + 0x40]
            fmul dword ptr [gFLOAT_0058afec]
            mov edi, eax
            shl edi, 3
            sub edi, eax
            mov eax, dword ptr [esp + 0x40]
            push eax
            push ecx
            shl edi, 2
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call SRandomBetween
            mov ecx, dword ptr [gSplash_next]
            mov eax, dword ptr [gSplash_flags]
            mov ebx, 1
            fstp dword ptr [edi + gSplash+0x14]
            mov edx, ebx
            shl edx, cl
            test eax, edx
            jne L004fd734
            mov eax, dword ptr [edi + gSplash]
            mov ecx, dword ptr [gNon_track_actor]
            push eax
            push ecx
            call BrActorAdd
            mov ecx, dword ptr [gSplash_next]
            add esp, 8
    L004fd734:
            mov eax, dword ptr [gSplash_flags]
            mov edx, ebx
            shl edx, cl
            or eax, edx
            mov dword ptr [gSplash_flags], eax
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            test ebp, ebp
            mov dword ptr [eax*4 + gSplash+0x10], ebx
            je L004fda12
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004fda12
            mov edi, dword ptr [ebp + 0x23c]
            test edi, edi
            je L004fd779
            cmp byte ptr [ebp + 0x238], bl
            je L004fd77b
    L004fd779:
            xor edi, edi
    L004fd77b:
            test edi, edi
            je L004fda12
            push 0x3f800000
            push 0
            call SRandomBetween
            mov ecx, dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x10], ecx
            fild qword ptr [esp + 0x10]
            fmul dword ptr [gFLOAT_0058b0d8]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004fda0c
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [gFLOAT_0058b12c]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fsqrt
            fld st(0)
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058b130]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(4)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fmul dword ptr [gFLOAT_0058b060]
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gFLOAT_0058b130]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_0058b0e8]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_0058b0e8]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [gMatchFloat_0058b0e8]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fnstsw ax
            fstp dword ptr [esp + 0x2c]
            test ah, 0x41
            fstp st(0)
            jne L004fd845
            mov dword ptr [esp + 0x40], 0x41700000
    L004fd845:
            mov edx, dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x28]
            push edx
            push 0x40a00000
            fstp qword ptr [esp + 0x18]
            call SRandomBetween
            fmul qword ptr [gDOUBLE_0058b0b0]
            mov eax, dword ptr [ebp]
            lea ecx, [esp + 0x24]
            add eax, 0x2c
            lea edx, [esp + 0x18]
            fsubr qword ptr [esp + 0x10]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x34]
            call BrMatrix34TApplyV
            fld dword ptr [ebp + 0x24c]
            fld dword ptr [ebp + 0x248]
            fld dword ptr [ebp + 0x244]
            fld dword ptr [ebp + 0x244]
            fld dword ptr [ebp + 0x248]
            fld dword ptr [ebp + 0x24c]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            add esp, 0xc
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058afec]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058afec]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fsubp st(1), st(0)
            fld dword ptr [esi + 8]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058afec]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058b008]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L004fd948
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            jmp L004fd958
    L004fd948:
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x2c]
    L004fd958:
            mov eax, dword ptr [gSpark_next]
            mov ecx, dword ptr [esi]
            shl eax, 6
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            mov dword ptr [eax + gSparks+0x4], ecx
            mov edx, dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            mov dword ptr [eax + gSparks+0x8], edx
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [esp + 0x20]
            push 0
            push 0
            lea edx, [eax + gSparks+0x28]
            push 0
            push edx
            mov dword ptr [eax + gSparks+0xc], ecx
            call BrVector3SetFloat
            mov ecx, dword ptr [gSpark_next]
            mov edx, dword ptr [esp + 0x28]
            mov eax, ecx
            mov esi, dword ptr [gSpark_flags]
            shl eax, 6
            add esp, 0x10
            mov dword ptr [eax + gSparks+0x10], edx
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [eax + gSparks+0x14], edx
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [eax + gSparks+0x18], edx
            mov edx, ebx
            shl edx, cl
            mov dword ptr [eax + gSparks], 0x1f4
            mov dword ptr [eax + gSparks+0x38], edi
            mov dword ptr [eax + gSparks+0x34], ebx
            mov byte ptr [eax + gSparks+0x3c], bl
            or esi, edx
            inc ecx
            cmp ecx, 0x20
            mov dword ptr [gSpark_flags], esi
            mov dword ptr [gSpark_next], ecx
            jl L004fda0c
            mov dword ptr [gSpark_next], 0
    L004fda0c:
            mov ecx, dword ptr [gSplash_next]
    L004fda12:
            inc ecx
            cmp ecx, 0x20
            mov dword ptr [gSplash_next], ecx
            jb L004fda28
            mov dword ptr [gSplash_next], 0
    L004fda28:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x18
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
