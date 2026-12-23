/* Original assembly of InitDetachedBitPhysicsObject. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004336f0
void C2_NAKED C2_HOOK_FASTCALL InitDetachedBitPhysicsObject(tPhysics_object* pObject, br_actor* pActor, br_model* pModel, tCar_crush_detach_data* pDetach_data, tCar_crush_spec* pCar_crush, const br_bounds3* pBounds, tPhysics_object* pParent_collision_info) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            mov ebx, edx
            push esi
            mov edx, dword ptr [esp + 0x40]
            mov esi, ecx
            test edx, edx
            push edi
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esi], ebx
            je L00433717
            mov eax, dword ptr [esi + 0x20]
            mov dword ptr [eax], 0
            jmp L004337ef
    L00433717:
            mov ecx, dword ptr [esp + 0x3c]
            cmp dword ptr [ecx + 0x24], 4
            jne L0043376e
            mov edx, dword ptr [ecx + 0x78]
            mov eax, dword ptr [esp + 0x40]
            mov ebp, edx
            mov edi, dword ptr [esi + 0x20]
            shl ebp, 3
            sub ebp, edx
            mov edx, dword ptr [eax + 4]
            mov edx, dword ptr [edx + ebp*4]
            mov dword ptr [esi + 0x20], edx
            mov edx, dword ptr [ecx + 0x78]
            mov ebp, edx
            shl ebp, 3
            sub ebp, edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [edx + ebp*4], edi
            mov ecx, dword ptr [ecx + 0x78]
            mov edi, dword ptr [eax + 4]
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, 1
            mov dword ptr [edi + edx*4 + 8], ecx
            mov edx, dword ptr [eax + 8]
            or edx, ecx
            mov dword ptr [eax + 8], edx
            jmp L004337fa
    L0043376e:
            mov eax, dword ptr [ecx + 0x34]
            test eax, eax
            jle L004337df
            mov edi, dword ptr [esp + 0x38]
            add ecx, 0x38
            push ecx
            mov ecx, dword ptr [esi + 0x20]
            push eax
            push 8
            mov edx, edi
            add ecx, 0x38
            call FUN_00422500
            sub eax, 0
            je L004337c2
            sub eax, 2
            je L004337a5
            mov eax, dword ptr [esi + 0x20]
            lea edx, [edi + 0x34]
            mov dword ptr [eax], 0
            jmp L004337ef
    L004337a5:
            mov ecx, dword ptr [esi + 0x20]
            mov dword ptr [ecx], 3
            mov eax, dword ptr [esi + 0x20]
            mov ecx, dword ptr [eax + 0x44]
            lea edx, [eax + 4]
            push edx
            mov edx, dword ptr [eax + 0x38]
            call GetBoundsFromPointList
            jmp L004337fa
    L004337c2:
            mov eax, dword ptr [esi + 0x20]
            mov dword ptr [eax], 1
            mov eax, dword ptr [esi + 0x20]
            mov edx, dword ptr [eax + 0x38]
            lea ecx, [eax + 4]
            push ecx
            mov ecx, dword ptr [eax + 0x44]
            call GetBoundsFromPointList
            jmp L004337fa
    L004337df:
            mov edx, dword ptr [esi + 0x20]
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [edx], 0
            lea edx, [eax + 0x34]
    L004337ef:
            mov ecx, dword ptr [esi + 0x20]
            add ecx, 4
            call DRBoundsCopy
    L004337fa:
            mov edx, dword ptr [esi + 0x20]
            lea ebp, [esi + 0x24]
            add edx, 4
            mov ecx, ebp
            call DRBoundsCopy
            mov edx, dword ptr [esi + 0x20]
            lea ecx, [esi + 0x3c]
            add edx, 4
            call DRBoundsCopy
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            mov ecx, dword ptr [ebx + 0x60]
            lea ebx, [esi + 0x14]
            fmul dword ptr [gFLOAT_00589a2c]
            mov edx, dword ptr [ecx + 8]
            mov edi, dword ptr [esp + 0x48]
            mov eax, dword ptr [edx + 0x24]
            lea ecx, [edi + 0x24]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x28]
            fmul dword ptr [gFLOAT_00589a2c]
            mov dword ptr [esi + 4], eax
            mov eax, dword ptr [esi]
            add eax, 0x2c
            mov dword ptr [esp + 0x14], ecx
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x2c]
            fmul dword ptr [gFLOAT_00589a2c]
            push eax
            lea ecx, [esp + 0x20]
            lea edx, [edi + 0x30]
            push ebx
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esi + 0x30]
            fmul dword ptr [gFLOAT_00589a2c]
            push ecx
            mov dword ptr [esp + 0x24], edx
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x34]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x38]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x34]
            fadd dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esp + 0x2c]
            fstp dword ptr [esi + 0x18]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x30]
            fstp dword ptr [esi + 0x1c]
            call BrMatrix34ApplyP
            mov edx, dword ptr [edi]
            add esp, 0xc
            add edx, 0x2c
            lea ecx, [esp + 0x28]
            push edx
            lea edx, [esp + 0x20]
            call DrMatrix34ApplyLPInverse
            xor ecx, ecx
            mov dword ptr [esp + 0x44], ecx
            mov dword ptr [esp + 0x38], 0x7f7fffff
    L004338dc:
            cmp ecx, 2
            je L00433911
            mov eax, ecx
            mov edx, ecx
            sar eax, 1
            and edx, 1
            shl eax, 2
            mov edx, dword ptr [esp + edx*4 + 0x14]
            fld dword ptr [esp + eax + 0x28]
            fsub dword ptr [edx + eax]
            fabs
            fcom dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 1
            je L0043390f
            fstp dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x44], ecx
            jmp L00433911
    L0043390f:
            fstp st(0)
    L00433911:
            inc ecx
            cmp ecx, 6
            jl L004338dc
            mov eax, dword ptr [esp + 0x44]
            test al, 1
            je L00433927
            sar eax, 1
            fld dword ptr [esi + eax*4 + 0x30]
            jmp L0043392d
    L00433927:
            sar eax, 1
            fld dword ptr [esi + eax*4 + 0x24]
    L0043392d:
            fadd dword ptr [esi + eax*4 + 0x14]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esi + eax*4 + 0x14]
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x30]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fxch st(3)
            fsubp st(4), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fld st(2)
            fld dword ptr [esp + 0x38]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fsubp st(2), st(0)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x44]
            fadd dword ptr [esp + 0x44]
            fld dword ptr [esi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fxch st(1)
            fadd dword ptr [esp + 0x44]
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_00589ae0]
            fxch st(1)
            fmul dword ptr [esi + 4]
            fld dword ptr [esi + 4]
            fxch st(1)
            fmul dword ptr [gFloat_00589ae0]
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589ae0]
            fxch st(1)
            fstp dword ptr [esi + 0x10]
            fxch st(1)
            fstp dword ptr [esi + 0xc]
            fstp dword ptr [esi + 8]
            mov eax, dword ptr [edi]
            lea ecx, [edi + 0x74]
            add eax, 0x2c
            lea edx, [esp + 0x1c]
            push eax
            push ecx
            push edx
            fstp st(0)
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x1c]
            lea ebp, [esi + 0x74]
            push eax
            push ecx
            push ebp
            call BrMatrix34TApplyV
            mov edx, dword ptr [edi]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [edi + 0x14]
            push edx
            lea ecx, [esp + 0x20]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi]
            add esp, 0xc
            add eax, 0x2c
            lea edx, [esp + 0x1c]
            push eax
            lea ecx, [esp + 0x2c]
            call DrMatrix34ApplyLPInverse
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [esi + 0x78]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x7c]
            fxch st(5)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x7c]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 0x78]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            lea ebp, [esi + 0x68]
            mov ecx, dword ptr [esi]
            fsubp st(5), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fmul dword ptr [esp + 0x24]
            add ecx, 0x2c
            lea edx, [esp + 0x1c]
            fsubp st(3), st(0)
            fxch st(2)
            push ecx
            fstp dword ptr [esi + 0x6c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            push ebp
            push edx
            fsubp st(1), st(0)
            fstp dword ptr [esi + 0x70]
            call BrMatrix34ApplyV
            fld dword ptr [edi + 0x68]
            fadd dword ptr [esp + 0x28]
            add esp, 0xc
            lea eax, [esi + 0x54]
            push 0
            push 0xbd6d7304
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fld dword ptr [edi + 0x6c]
            fadd dword ptr [esp + 0x28]
            push 0
            push eax
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [edi + 0x70]
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esi + 0x70]
            call BrVector3SetFloat
            mov ecx, dword ptr [gFace_num__car]
            add esp, 0x10
            add ecx, -2
            mov word ptr [esi + 0x178], cx
            mov eax, dword ptr [esi + 0x228]
            test eax, eax
            mov ecx, esi
            je L00433b10
    L00433b04:
            mov ecx, eax
            mov eax, dword ptr [ecx + 0x228]
            test eax, eax
            jne L00433b04
    L00433b10:
            xor edx, edx
            call SetCollisionInfoChildsDoNothing
            mov eax, dword ptr [esi + 0x19c]
            mov edx, dword ptr [esp + 0x10]
            or ah, 1
            mov byte ptr [esi + 0x261], 0
            mov dword ptr [esi + 0x19c], eax
            mov dword ptr [esi + 0x268], 0
            mov dword ptr [esi + 0x49c], 1
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [eax + 8]
            mov dl, byte ptr [ecx + 0x20]
            mov byte ptr [esi + 0x190], dl
            mov eax, dword ptr [edi + 0x25c]
            mov dword ptr [esi + 0x25c], eax
            mov ecx, dword ptr [edi + 0x258]
            mov dword ptr [esi + 0x258], ecx
            mov edx, dword ptr [edi + 0x250]
            mov dword ptr [esi + 0x250], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 0x14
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
