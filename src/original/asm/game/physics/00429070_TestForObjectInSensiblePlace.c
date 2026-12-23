/* Original assembly of TestForObjectInSensiblePlace. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00429070
int C2_NAKED C2_HOOK_FASTCALL TestForObjectInSensiblePlace(tPhysics_object* pCollision_info_1, tPhysics_object* pCollision_info_2, br_vector3* pVec3, tWorld_callbacks* pCar_callbacks) {
    __asm {
            sub esp, 0x318
            mov dword ptr [gSensible_place_blocker], 0
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ebp, edx
            lea esi, [edi + 0x8c]
            lea ecx, [edi + 0xf4]
            push esi
            lea edx, [edi + 0x24]
            call GetNewBoundingBox
            mov ecx, edi
            mov edx, dword ptr [esp + 0x330]
            call GetFacesInBox
            lea edx, [esp + 0x28]
            mov ecx, edi
            push 0
            mov dword ptr [gSensible_place_collect_active], 1
            call CollectPlacementFaces
            test eax, eax
            mov dword ptr [gSensible_place_collect_active], 0
            je L0042918b
            fld dword ptr [esp + 0x54]
            cmp eax, 1
            fst dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x58]
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x5c]
            fst dword ptr [esp + 0x18]
            jle L00429160
            lea ecx, [esp + 0xb8]
            dec eax
    L004290f9:
            fld dword ptr [ecx - 4]
            faddp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x01
            fxch st(1)
            fadd dword ptr [ecx + 4]
            add ecx, 0x60
            dec eax
            jne L004290f9
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00429393
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
    L00429160:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00429166:
            mov ecx, dword ptr [esp + 0x32c]
            lea eax, [esp + 0x10]
            push esi
            push eax
            push ecx
            call BrMatrix34ApplyV
            add esp, 0xc
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x318
            ret 8
    L0042918b:
            test ebp, ebp
            je L00429383
    L00429193:
            cmp ebp, edi
            je L0042920c
            cmp dword ptr [edi + 0x228], ebp
            je L0042920c
            cmp dword ptr [ebp + 0x228], edi
            je L0042920c
            mov ebx, dword ptr [edi + 0x20]
            mov esi, dword ptr [ebp + 0x20]
            mov edx, ebp
            mov ecx, edi
            call FlagsAreGo
            test eax, eax
            je L0042920c
            lea edx, [ebp + 0xf4]
            lea ecx, [edi + 0xf4]
            call BoundsOverlapTest__finteray
            test eax, eax
            je L0042920c
            test ebx, ebx
            je L0042920c
    L004291d3:
            test esi, esi
            je L004291fc
    L004291d7:
            push esi
            push ebx
            mov edx, ebp
            mov ecx, edi
            call TestShapeEdgeIntersection
            test eax, eax
            jne L00429205
            push ebx
            push esi
            mov edx, edi
            mov ecx, ebp
            call TestShapeEdgeIntersection
            test eax, eax
            jne L00429205
            mov esi, dword ptr [esi + 0x34]
            test esi, esi
            jne L004291d7
    L004291fc:
            mov ebx, dword ptr [ebx + 0x34]
            test ebx, ebx
            jne L004291d3
            jmp L0042920c
    L00429205:
            mov eax, 1
            jmp L0042920e
    L0042920c:
            xor eax, eax
    L0042920e:
            test eax, eax
            jne L00429246
            mov esi, dword ptr [ebp + 0x224]
            test esi, esi
            je L00429233
    L0042921c:
            mov edx, esi
            mov ecx, edi
            call TestPairOverlap
            test eax, eax
            jne L00429246
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L0042921c
    L00429233:
            mov ebp, dword ptr [ebp + 0x220]
            test ebp, ebp
            je L00429383
            jmp L00429193
    L00429246:
            fld dword ptr [edi + 0x10c]
            fadd dword ptr [edi + 0x118]
            mov ecx, dword ptr [esp + 0x32c]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edi + 0x11c]
            fadd dword ptr [edi + 0x110]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edi + 0x120]
            fadd dword ptr [edi + 0x114]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            fsub dword ptr [ebp + 0x10c]
            fld dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fsub dword ptr [ebp + 0x110]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ebp + 0x114]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            fsub dword ptr [ebp + 0x118]
            fld dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fsub dword ptr [ebp + 0x11c]
            mov edx, dword ptr [ecx]
            mov dword ptr [esp + 0x1c], edx
            fstp dword ptr [ecx + 4]
            fsub dword ptr [ebp + 0x120]
            fld dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x24]
            fst dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00429358
            fdivr qword ptr [gDouble_005899b0]
            xor eax, eax
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            mov dword ptr [gSensible_place_blocker], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x318
            ret 8
    L00429358:
            mov dword ptr [ecx], 0x3f800000
            mov dword ptr [ecx + 4], 0
            mov dword ptr [ecx + 8], 0
            mov dword ptr [gSensible_place_blocker], ebp
            fstp st(0)
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x318
            ret 8
    L00429383:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            add esp, 0x318
            ret 8
    L00429393:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x3f800000
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x18], 0
            jmp L00429166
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
