/* Original assembly of FUN_00427fd0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00427fd0
int C2_NAKED C2_HOOK_FASTCALL FUN_00427fd0(tPhysics_object* pObj1, tPhysics_object* pObj2, tPhysics_shape* pEdgeShape, tPhysics_shape* pRayShape, const br_vector3* pVertices, tCollision_contact* pRecords, int pRecordCount, undefined4 pUnused, const tU8* pEdge_visibility, int* pCollided, float* pNormal) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x58
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov esi, edx
            mov ecx, dword ptr [eax]
            cmp ecx, 3
            ja L00428014
            jmp dword ptr [ecx*4 + 0x428468]
            mov ebp, offset gBox_edges_0058f7f0
            mov dword ptr [esp + 0x14], 0xc
            jmp L00428027
            mov ebp, dword ptr [eax + 0x44]
            mov eax, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x14], eax
            jmp L00428027
            mov ecx, dword ptr [eax + 0x3c]
            mov ebp, dword ptr [eax + 0x48]
            mov dword ptr [esp + 0x14], ecx
            jmp L00428027
    L00428014:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
            mov ebp, dword ptr [esp + 0x70]
    L00428027:
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x18], 0
            test eax, eax
            jle L00428458
            mov ebx, dword ptr [esp + 0x74]
    L0042803f:
            mov edx, dword ptr [esp + 0x84]
            xor ecx, ecx
            mov cl, byte ptr [ebp]
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            mov dword ptr [esp + 0x74], ecx
            mov cl, byte ptr [edx + ecx]
            test byte ptr [edx + eax], cl
            jne L00428440
            lea ecx, [esp + 0x38]
            lea edx, [esp + 0x10]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x78]
            lea ecx, [esp + 0x58]
            lea eax, [eax + eax*2]
            push ecx
            push edx
            lea edx, [ebx + eax*8]
            mov eax, dword ptr [esp + 0x84]
            lea ecx, [eax + eax*2]
            lea ecx, [ebx + ecx*8]
            call ShapeRayCast
            test eax, eax
            mov dword ptr [esp + 0x74], eax
            je L00428440
            mov edx, dword ptr [esp + 0x88]
            test al, 0x40
            mov dword ptr [edx], 1
            je L004280e8
            lea eax, [esp + 0x38]
            lea ecx, [esp + 0x10]
            push eax
            mov eax, dword ptr [esp + 0x74]
            lea edx, [esp + 0x54]
            push ecx
            push edx
            push eax
            xor eax, eax
            mov al, byte ptr [ebp]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            lea edx, [ebx + ecx*8]
            lea eax, [eax + eax*2]
            lea ecx, [ebx + eax*8]
            call ShapeRayCast
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            jmp L00428123
    L004280e8:
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x1c]
            push ecx
            lea eax, [esp + 0x24]
            push edx
            push eax
            xor eax, eax
            mov ecx, dword ptr [esp + 0x7c]
            mov al, byte ptr [ebp]
            push ecx
            lea edx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            lea edx, [ebx + edx*8]
            lea eax, [eax + eax*2]
            lea ecx, [ebx + eax*8]
            call ShapeRayCast
            test al, 0x40
            je L00428440
            mov al, byte ptr [esp + 0x74]
    L00428123:
            test al, 0x40
            jne L00428440
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            mov eax, dword ptr [esp + 0x8c]
            fld dword ptr [esp + 0x38]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fxch st(4)
            fchs
            fxch st(3)
            fchs
            fxch st(3)
            fstp dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fchs
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589a20]
            fnstsw ax
            test ah, 1
            jne L00428440
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            fsub dword ptr [esi + 0x14]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fxch st(2)
            fsub dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x1c4]
            fld dword ptr [esi + 0x1c8]
            fld dword ptr [esi + 0x1c8]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x1c0]
            fxch st(5)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 0x1c0]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x1c4]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x6c]
            xor eax, eax
            fsubp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x1a8]
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [esi + 0x1ac]
            fadd st(0), st(2)
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            lea ecx, [esp + 0x20]
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esi + 0x1b0]
            fadd dword ptr [esp + 0x34]
            fxch st(1)
            faddp st(3), st(0)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x40]
            mov al, byte ptr [ebp]
            push eax
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x78]
            fstp st(0)
            call GetShapePoint
            xor ecx, ecx
            mov cl, byte ptr [ebp + 1]
            mov edx, dword ptr [esp + 0x6c]
            push ecx
            lea ecx, [esp + 0x30]
            call GetShapePoint
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(2)
            fsub dword ptr [esp + 0x28]
            lea edx, [esi + 0x8c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(5)
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x44]
            fxch st(3)
            fadd dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fxch st(3)
            fadd dword ptr [esp + 0x48]
            fxch st(3)
            fst dword ptr [esp + 0x44]
            fsub dword ptr [edi + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x48]
            fsub dword ptr [edi + 0x18]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fadd dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi + 0x1c4]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fsub dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x1c8]
            fld dword ptr [edi + 0x1c8]
            fld dword ptr [edi + 0x1c4]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fsubp st(1), st(0)
            fld dword ptr [edi + 0x1c0]
            fld dword ptr [edi + 0x1c0]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(3)
            fsubp st(3), st(0)
            lea eax, [esp + 0x38]
            push edx
            lea ecx, [esp + 0x60]
            push eax
            fstp dword ptr [esp + 0x34]
            push ecx
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fstp st(0)
            fstp st(0)
            fld dword ptr [edi + 0x1a8]
            fld dword ptr [edi + 0x1ac]
            fld dword ptr [edi + 0x1b0]
            fxch st(2)
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(2)
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea edx, [edi + 0x8c]
            lea eax, [esp + 0x5c]
            lea ecx, [esp + 0x20]
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 0xc
            faddp st(1), st(0)
            fsubr dword ptr [esp + 0x74]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 0x41
            jne L00428440
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x7c]
            push 0
            push edx
            push 6
            push esi
            push edi
            lea ecx, [esp + 0x70]
            push eax
            lea edx, [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x94]
            push edx
            lea edx, [esp + 0x64]
            push 0
            call AddObjectObjectForce
            mov dword ptr [esp + 0x7c], eax
    L00428440:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x14]
            inc eax
            add ebp, 2
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            jl L0042803f
    L00428458:
            mov eax, dword ptr [esp + 0x7c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 0x24
            mov edi, edi
            _emit 0xed
            _emit 0x7f
            _emit 0x42
            _emit 0x00
            _emit 0x08
            _emit 0x80
            _emit 0x42
            _emit 0x00
            _emit 0xfc
            _emit 0x7f
            _emit 0x42
            _emit 0x00
            _emit 0x08
            _emit 0x80
            _emit 0x42
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
