/* Original assembly of MungeRepulseRays. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004db8e0
void C2_NAKED C2_HOOK_FASTCALL MungeRepulseRays(tU32 pTime) {
    __asm {
            sub esp, 0x22c
            push ebx
            push ebp
            mov dword ptr [esp + 0x40], ecx
            push esi
            push edi
            mov ecx, 0x25
            call ARStartPipingSession
            mov dword ptr [esp + 0x20], 0
            mov esi, offset gRepulse_links+0x14
    L004db905:
            mov ecx, dword ptr [esi - 0x14]
            test ecx, ecx
            je L004dbd81
            mov eax, dword ptr [esp + 0x48]
            sub eax, ecx
            cmp eax, 0x2bc
            mov dword ptr [esp + 0x50], eax
            jb L004db94a
            mov edx, dword ptr [gNon_track_actor]
            mov dword ptr [esi - 0x14], 0
            mov eax, dword ptr [esi - 8]
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, edx
            jne L004dbd81
            push eax
            call BrActorRemove
            add esp, 4
            jmp L004dbd81
    L004db94a:
            mov eax, dword ptr [esi - 0xc]
            mov ecx, dword ptr [esi - 0x10]
            mov edx, dword ptr [esi - 8]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x21
            fld dword ptr [eax + 4]
            fsub dword ptr [ecx + 4]
            mov ebp, dword ptr [edx + 0x18]
            mov dword ptr [esp + 0x4c], ebp
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 8]
            fsub dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x1c]
            fcom dword ptr [gFLOAT_0058ac0c]
            fnstsw ax
            test ah, 0x40
            je L004db994
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gFLOAT_0058ac0c]
            fnstsw ax
            test ah, 0x40
            jne L004dbd7f
    L004db994:
            fld st(0)
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            xor eax, eax
            mov ax, word ptr [ebp + 0x10]
            faddp st(1), st(0)
            shr eax, 1
            dec eax
            fsqrt
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fld st(2)
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            fdiv st(0), st(3)
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(4)
            fst dword ptr [esp + 0x10]
            fstp st(3)
            fld st(2)
            fcomp dword ptr [gFLOAT_0058ac10]
            fstp dword ptr [esp + 0x3c]
            fnstsw ax
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            test ah, 0x41
            jne L004dba30
            fdivr qword ptr [gDOUBLE_0058ac18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            jmp L004dba4a
    L004dba30:
            fstp st(0)
            mov dword ptr [esp + 0x30], 0x3f800000
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0
    L004dba4a:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fld st(3)
            fxch st(3)
            fmul dword ptr [y_unit_vector+0x8]
            fxch st(2)
            fmul dword ptr [y_unit_vector+0x4]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fmul dword ptr [y_unit_vector]
            fxch st(2)
            fxch st(4)
            fxch st(2)
            fld st(4)
            fmul st(0), st(5)
            fxch st(4)
            fmul dword ptr [y_unit_vector+0x8]
            fxch st(3)
            fmul dword ptr [y_unit_vector+0x4]
            fxch st(2)
            fmul dword ptr [y_unit_vector]
            fxch st(3)
            fsubp st(1), st(0)
            mov eax, dword ptr [ecx + 4]
            mov edx, dword ptr [ecx]
            fld st(0)
            fxch st(3)
            fsubp st(2), st(0)
            fxch st(2)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(4), st(0)
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x2c], ecx
            faddp st(3), st(0)
            fxch st(2)
            fsqrt
            fcom dword ptr [gFLOAT_0058ac10]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fnstsw ax
            test ah, 0x41
            jne L004dbb0b
            fdivr qword ptr [gDOUBLE_0058ac18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x64]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004dbb2b
    L004dbb0b:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x5c], 0x3f800000
            mov dword ptr [esp + 0x60], 0
            mov dword ptr [esp + 0x64], 0
    L004dbb2b:
            mov edi, 0x10000
            lea ebx, [esp + 0x68]
    L004dbb34:
            lea edx, [esp + 0x30]
            mov eax, 0x66666667
            push edx
            imul edi
            sar edx, 1
            mov eax, edx
            lea ecx, [esp + 0x180]
            shr eax, 0x1f
            add edx, eax
            push edx
            push ecx
            call BrMatrix34Rotate
            add esp, 0xc
            lea edx, [esp + 0x17c]
            lea eax, [esp + 0x5c]
            push edx
            push eax
            push ebx
            call BrMatrix34ApplyV
            add edi, 0x10000
            add esp, 0xc
            add ebx, 0xc
            cmp edi, 0x50000
            jl L004dbb34
            xor eax, eax
    L004dbb83:
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 8]
            fld dword ptr [esp + eax + 0x5c]
            fld dword ptr [esp + eax + 0x60]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + eax + 0x5c]
            fstp dword ptr [esp + eax + 0xec]
            fld dword ptr [esp + eax + 0x64]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + eax + 0x60]
            add eax, 0xc
            fstp dword ptr [esp + eax + 0xe4]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + eax + 0x58]
            cmp eax, 0x3c
            fstp dword ptr [esp + eax + 0xe8]
            fxch st(2)
            fmulp st(5), st(0)
            fxch st(4)
            fstp dword ptr [esp + eax + 0x1a0]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fstp dword ptr [esp + eax + 0x1a4]
            fstp dword ptr [esp + eax + 0x1a8]
            jl L004dbb83
            mov ecx, dword ptr [ebp + 8]
            xor eax, eax
            mov ax, word ptr [ebp + 0x10]
            xor ebx, ebx
            shr eax, 1
            test eax, eax
            lea edx, [eax + eax*4]
            lea edi, [ecx + edx*8]
            jle L004dbcc5
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
    L004dbc10:
            mov eax, ebx
            mov ebp, 5
            cdq
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(2)
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            fadd dword ptr [esp + 0x44]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            idiv ebp
            xor ebp, ebp
            add ecx, 0x28
            mov dword ptr [esp + 0x10], ebp
            mov ebp, dword ptr [esp + 0x4c]
            add edi, 0x28
            lea eax, [edx + edx*2]
            shl eax, 2
            inc ebx
            fld dword ptr [esp + eax + 0xec]
            fld dword ptr [esp + eax + 0xf0]
            fld dword ptr [esp + eax + 0xf4]
            fld dword ptr [esp + eax + 0x1ac]
            fld dword ptr [esp + eax + 0x1b0]
            fld dword ptr [esp + eax + 0x1b4]
            fxch st(5)
            fadd st(0), st(6)
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [ecx - 0x28]
            fxch st(3)
            fadd st(0), st(6)
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fadd st(0), st(5)
            fxch st(3)
            fadd st(0), st(6)
            fxch st(4)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [ecx - 0x24]
            fstp dword ptr [ecx - 0x20]
            fxch st(1)
            fstp dword ptr [edi - 0x28]
            fxch st(1)
            fstp dword ptr [edi - 0x24]
            fstp dword ptr [edi - 0x20]
            mov ax, word ptr [ebp + 0x10]
            shr eax, 1
            cmp ebx, eax
            jl L004dbc10
            fstp st(0)
            fstp st(0)
    L004dbcc5:
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x58], 0
            mov dword ptr [esp + 0x54], ecx
            fild qword ptr [esp + 0x54]
            fmul dword ptr [gMatchFloat_0058ac24]
            fcom qword ptr [gMatchDouble_0058ac28]
            fnstsw ax
            test ah, 0x41
            jne L004dbcf5
            fstp st(0)
            mov edi, 0x19
            jmp L004dbd22
    L004dbcf5:
            fcom qword ptr [gMatchDouble_0058ac30]
            fnstsw ax
            test ah, 0x41
            jne L004dbd0b
            fstp st(0)
            mov edi, 0x32
            jmp L004dbd22
    L004dbd0b:
            fcomp qword ptr [gMatchDouble_0058ac38]
            mov edi, 0x4b
            fnstsw ax
            test ah, 0x41
            je L004dbd22
            mov edi, 0x64
    L004dbd22:
            cmp edi, dword ptr [esi - 4]
            je L004dbd43
            mov ecx, dword ptr [esi]
            mov edx, edi
            call BlendifyMaterial
            mov edx, dword ptr [esi]
            push 0x7fff
            push edx
            call BrMaterialUpdate
            add esp, 8
            mov dword ptr [esi - 4], edi
    L004dbd43:
            push 0x7fff
            push ebp
            call BrModelUpdate
            mov eax, dword ptr [esi - 8]
            mov ecx, dword ptr [gNon_track_actor]
            add esp, 8
            cmp dword ptr [eax + 0xc], ecx
            je L004dbd69
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
    L004dbd69:
            mov eax, dword ptr [esi - 0x14]
            mov ecx, dword ptr [esi - 0xc]
            mov edx, dword ptr [esi - 0x10]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            call AddRepulseRayToPipingSession
            jmp L004dbd81
    L004dbd7f:
            fstp st(0)
    L004dbd81:
            mov edx, dword ptr [esp + 0x20]
            add esi, 0x28
            inc edx
            cmp esi, offset gPowerup_respawn_specs
            mov dword ptr [esp + 0x20], edx
            jl L004db905
            call AREndPipingSession
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x22c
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
