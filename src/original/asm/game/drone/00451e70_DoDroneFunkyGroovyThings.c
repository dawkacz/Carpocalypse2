/* Original assembly of DoDroneFunkyGroovyThings. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00451e70
void C2_NAKED C2_HOOK_FASTCALL DoDroneFunkyGroovyThings(tDrone_spec *pDrone) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            mov ecx, dword ptr [gPed_676914]
            push edi
            xor edi, edi
            cmp ecx, edi
            je L00451ea4
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x2c], edi
            mov dword ptr [esp + 0x28], eax
            fild qword ptr [esp + 0x28]
            fmul qword ptr [gMatchDouble_00589e68]
            jmp L00451eaa
    L00451ea4:
            fld dword ptr [gDrone_delta_time]
    L00451eaa:
            fstp dword ptr [esp + 0x28]
            cmp ecx, edi
            je L00451ebe
            mov edx, dword ptr [ebx + 0xe0]
            mov dword ptr [esp + 0x1c], edx
            jmp L00451ec5
    L00451ebe:
            mov eax, dword ptr [ebx + 0x74]
            mov dword ptr [esp + 0x1c], eax
    L00451ec5:
            cmp ecx, edi
            je L00451ed5
            mov edx, dword ptr [ebx + 0xe4]
            mov dword ptr [esp + 0x18], edx
            jmp L00451edc
    L00451ed5:
            mov eax, dword ptr [ebx + 0x48]
            mov dword ptr [esp + 0x18], eax
    L00451edc:
            cmp ecx, edi
            je L00451f0b
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 1
            je L00451f01
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x20], edi
            jmp L00451f17
    L00451f01:
            mov dword ptr [esp + 0x20], 1
            jmp L00451f17
    L00451f0b:
            xor edx, edx
            mov dl, byte ptr [ebx + 0xd8]
            mov dword ptr [esp + 0x20], edx
    L00451f17:
            mov esi, dword ptr [ebx + 0x5d0]
            cmp esi, edi
            je L0045221f
            cmp ecx, edi
            jne L00451f3e
            mov eax, dword ptr [ebx + 0x38]
            cmp eax, 3
            je L0045221f
            cmp eax, 4
            je L0045221f
    L00451f3e:
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x24], edi
            cmp eax, edi
            jle L0045221f
            jmp L00451f54
    L00451f4e:
            mov ecx, dword ptr [gPed_676914]
    L00451f54:
            xor eax, eax
            mov al, byte ptr [edi + esi + 4]
            sub eax, 0
            je L00452177
            dec eax
            jne L00452203
            test ecx, ecx
            je L00452000
            fld dword ptr [ebx + 0xe8]
            fld dword ptr [gDrone_render_zero]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00451f8f
            fld dword ptr [gDrone_render_zero]
            jmp L00451f95
    L00451f8f:
            fld dword ptr [ebx + 0xe8]
    L00451f95:
            fld dword ptr [gMatchFloat_00589e70]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00451fbd
            fld dword ptr [gMatchFloat_00589e70]
            fsubr dword ptr [gMatchFloat_00589e70]
            fmul dword ptr [gMatchFloat_00589e74]
            jmp L00452088
    L00451fbd:
            fld dword ptr [ebx + 0xe8]
            fld dword ptr [gDrone_render_zero]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00451fe9
            fld dword ptr [gDrone_render_zero]
            fsubr dword ptr [gMatchFloat_00589e70]
            fmul dword ptr [gMatchFloat_00589e74]
            jmp L00452088
    L00451fe9:
            fld dword ptr [ebx + 0xe8]
            fsubr dword ptr [gMatchFloat_00589e70]
            fmul dword ptr [gMatchFloat_00589e74]
            jmp L00452088
    L00452000:
            cmp dword ptr [ebx + 0xdc], 2
            jne L00452082
            fld dword ptr [ebx + 0x70]
            fld dword ptr [gDrone_render_zero]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00452023
            fld dword ptr [gDrone_render_zero]
            jmp L00452026
    L00452023:
            fld dword ptr [ebx + 0x70]
    L00452026:
            fld dword ptr [gMatchFloat_00589e70]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0045204b
            fld dword ptr [gMatchFloat_00589e70]
            fsubr dword ptr [gMatchFloat_00589e70]
            fmul dword ptr [gMatchFloat_00589e74]
            jmp L00452088
    L0045204b:
            fld dword ptr [ebx + 0x70]
            fld dword ptr [gDrone_render_zero]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00452071
            fld dword ptr [gDrone_render_zero]
            fsubr dword ptr [gMatchFloat_00589e70]
            fmul dword ptr [gMatchFloat_00589e74]
            jmp L00452088
    L00452071:
            fld dword ptr [ebx + 0x70]
            fsubr dword ptr [gMatchFloat_00589e70]
            fmul dword ptr [gMatchFloat_00589e74]
            jmp L00452088
    L00452082:
            fld dword ptr [gDrone_render_zero]
    L00452088:
            fld dword ptr [esp + 0x1c]
            fcomp qword ptr [gMatchDouble_00589e78]
            fnstsw ax
            test ah, 1
            je L0045209f
            fld dword ptr [esp + 0x1c]
            jmp L004520a9
    L0045209f:
            fld dword ptr [gMatchFloat_00589dc8]
            fsub dword ptr [esp + 0x1c]
    L004520a9:
            fmul st(0), st(1)
            mov al, byte ptr [edi + esi + 0xc]
            lea ebp, [edi + esi + 0xc]
            test al, 1
            fadd st(0), st(0)
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            je L004520c9
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
    L004520c9:
            mov ecx, dword ptr [esp + 0x20]
            xor eax, eax
            cmp ecx, eax
            je L004520dd
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
    L004520dd:
            mov edx, dword ptr [edi + esi + 8]
            lea esi, [edi + esi + 8]
            mov ecx, 0x3f800000
            mov dword ptr [edx + 0x2c], ecx
            mov edx, dword ptr [esi]
            fld dword ptr [esp + 0x14]
            mov dword ptr [edx + 0x30], eax
            mov edx, dword ptr [esi]
            fmul dword ptr [gMatchFloat_00589e80]
            mov dword ptr [edx + 0x34], eax
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x38], eax
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x3c], ecx
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x40], eax
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x44], eax
            mov edx, dword ptr [esi]
            mov dword ptr [edx + 0x48], eax
            mov eax, dword ptr [esi]
            mov dword ptr [eax + 0x4c], ecx
            call _ftol
            mov ecx, dword ptr [esi]
            push eax
            add ecx, 0x2c
            push ecx
            call BrMatrix34PreRotateY
            mov eax, dword ptr [ebx + 0xdc]
            add esp, 8
            cmp eax, 2
            jne L00452203
            mov eax, dword ptr [ebp]
            xor edx, edx
            mov dl, byte ptr [ebx + 0xd8]
            and eax, 1
            fld dword ptr [ebx + 0x70]
            push edx
            push eax
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0x24]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_005951c4
            call DoNotDprintf
            add esp, 0x1c
            jmp L00452203
    L00452177:
            mov eax, dword ptr [edi + esi + 0x10]
            test al, 4
            je L0045218d
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x18]
            fdiv dword ptr [edi + esi + 0xc]
            jmp L00452193
    L0045218d:
            fld dword ptr [gDrone_render_zero]
    L00452193:
            test al, 8
            jne L00452199
            fchs
    L00452199:
            and eax, 3
            sub eax, 0
            je L004521e3
            dec eax
            je L004521c5
            dec eax
            jne L00452201
            fmul dword ptr [gMatchFloat_00589e80]
            call _ftol
            mov ecx, dword ptr [edi + esi + 8]
            push eax
            add ecx, 0x2c
            push ecx
            call BrMatrix34PreRotateZ
            add esp, 8
            jmp L00452203
    L004521c5:
            fmul dword ptr [gMatchFloat_00589e80]
            call _ftol
            mov edx, dword ptr [edi + esi + 8]
            push eax
            add edx, 0x2c
            push edx
            call BrMatrix34PreRotateY
            add esp, 8
            jmp L00452203
    L004521e3:
            fmul dword ptr [gMatchFloat_00589e80]
            call _ftol
            push eax
            mov eax, dword ptr [edi + esi + 8]
            add eax, 0x2c
            push eax
            call BrMatrix34PreRotateX
            add esp, 8
            jmp L00452203
    L00452201:
            fstp st(0)
    L00452203:
            mov esi, dword ptr [ebx + 0x5d0]
            mov eax, dword ptr [esp + 0x24]
            inc eax
            add edi, 0x10
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x24], eax
            cmp eax, ecx
            jl L00451f4e
    L0045221f:
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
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
    }
}
