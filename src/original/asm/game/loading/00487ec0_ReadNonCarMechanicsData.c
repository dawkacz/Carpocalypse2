/* Original assembly of ReadNonCarMechanicsData. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00487ec0
void C2_NAKED C2_HOOK_FASTCALL ReadNonCarMechanicsData(FILE* pF, tNon_car_spec* pNon_car_spec) {
    __asm {
            sub esp, 0x264
            push ebx
            push ebp
            mov ebp, edx
            push esi
            push edi
            mov ebx, ecx
            mov dword ptr [ebp + 0xc], 0
            call GetAnInt
            cmp eax, 0x64
            mov dword ptr [esp + 0x34], eax
            jge L004881fd
            mov dword ptr [ebp], eax
            lea eax, [esp + 0x14]
            lea ecx, [esp + 0x10]
            push eax
            push ecx
            lea edx, [esp + 0x28]
            mov ecx, ebx
            call GetThreeFloats
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [edx + 0x14], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x14]
            lea edx, [esp + 0x28]
            mov dword ptr [eax + 0x1c], ecx
            lea eax, [esp + 0x2c]
            push edx
            push eax
            lea edx, [esp + 0x38]
            mov ecx, ebx
            call GetThreeFloats
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x10]
            push ecx
            push edx
            lea edx, [esp + 0x28]
            mov ecx, ebx
            call GetThreeFloats
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x50], eax
            mov dword ptr [esp + 0x54], ecx
            lea eax, [esp + 0x14]
            lea ecx, [esp + 0x10]
            push eax
            mov dword ptr [esp + 0x5c], edx
            push ecx
            lea edx, [esp + 0x28]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x64], ecx
            mov ecx, ebx
            mov dword ptr [esp + 0x5c], edx
            mov dword ptr [esp + 0x60], eax
            call GetAnInt
            mov esi, eax
            cmp esi, 6
            jle L00487fc5
            mov edx, dword ptr [ebp]
            lea eax, [esp + 0x174]
            push edx
            push 0x58f418
            push eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x174]
            push ecx
            push 0x5d
            call FatalError
            add esp, 8
    L00487fc5:
            test esi, esi
            jle L00487fe1
    L00487fc9:
            lea edx, [esp + 0x3c]
            lea eax, [esp + 0x44]
            push edx
            push eax
            lea edx, [esp + 0x48]
            mov ecx, ebx
            call GetThreeFloats
            dec esi
            jne L00487fc9
    L00487fe1:
            lea ecx, [esp + 0x10]
            lea edx, [esp + 0x20]
            push ecx
            mov ecx, ebx
            call GetPairOfFloats
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x20]
            lea edx, [esp + 0x18]
            lea eax, [esp + 0x10]
            fstp dword ptr [ebp + 0xcc]
            push edx
            push eax
            fstp dword ptr [ebp + 0xd0]
            lea edx, [esp + 0x24]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, ebx
            call GetAScalar
            fst dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a230]
            call _ftol
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a240]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a238]
            fcos
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            fxch st(1)
            fstp dword ptr [ebp + 0xd8]
            fstp dword ptr [ebp + 0x18]
            call GetAScalar
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [gMatchFloat_0058a248]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fadd dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fstp dword ptr [ebp + 0xd4]
            push 0xf7
            push 0x50
            fstp dword ptr [ebp + 0xec]
            fxch st(1)
            fstp dword ptr [ebp + 0xe8]
            fstp dword ptr [ebp + 0xe4]
            call BrMemAllocate
            mov ecx, dword ptr [ebp + 8]
            add esp, 8
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gMatchData_0058a250]
            mov dword ptr [ecx + 0x20], eax
            mov edx, dword ptr [ebp + 8]
            mov ecx, 6
            lea esi, [esp + 0x50]
            mov edi, dword ptr [edx + 0x20]
            fnstsw ax
            add edi, 4
            test ah, 0x40
            rep movsd
            jne L004881d2
            mov edx, 0xdb
            mov ecx, 1
            call AllocatePhysicsJoint
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [ecx + 0x18c], eax
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [eax + 0x18c]
            mov dword ptr [ebp + 0xf0], edx
            mov eax, dword ptr [eax + 0x18c]
            mov dword ptr [eax], 3
            mov ecx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [ecx + 0x18c]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [ecx + 0x18c]
            mov dword ptr [edx + 0xc], eax
            mov ecx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [ecx + 0x18c]
            mov dword ptr [edx + 0x10], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ecx + 0x18c]
            mov dword ptr [edx + 0x50], 1
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x18c]
            mov dword ptr [ecx + 0x54], 0xa
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0x18c]
            mov dword ptr [eax + 0x58], ecx
    L004881d2:
            mov ecx, dword ptr [ebp + 8]
            call UpdateCollisionObject
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x10]
            mov ecx, 6
            mov dword ptr [edx], eax
            mov ebp, dword ptr [ebp + 8]
            lea esi, [ebp + 0x24]
            lea edi, [ebp + 0x3c]
            rep movsd
    L004881f2:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x264
            ret
    L004881fd:
            mov ecx, ebx
            call GetAScalar
            call _ftol
            lea ecx, [esp + 0x30]
            lea edx, [esp + 0x2c]
            push ecx
            push edx
            lea edx, [esp + 0x30]
            mov ecx, ebx
            mov dword ptr [ebp], eax
            call GetThreeFloats
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x2c]
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x30]
            lea eax, [esp + 0x38]
            mov dword ptr [ecx + 0x1c], edx
            lea ecx, [esp + 0x20]
            push eax
            push ecx
            lea edx, [esp + 0x38]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, dword ptr [ebp + 8]
            mov edx, ebx
            add ecx, 0x20
            call ReadMechanicsShapes
            lea edx, [esp + 0x2c]
            mov ecx, ebx
            push edx
            lea edx, [esp + 0x2c]
            call GetPairOfFloats
            lea edx, [esp + 0x18]
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x2c]
            mov dword ptr [ebp + 0xcc], eax
            lea eax, [esp + 0x10]
            mov dword ptr [ebp + 0xd0], ecx
            push edx
            push eax
            lea edx, [esp + 0x24]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, ebx
            call GetAScalar
            fst dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a230]
            call _ftol
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [esp + 0x28], eax
            fild dword ptr [esp + 0x28]
            fmul qword ptr [gMatchDouble_0058a238]
            fcos
            fstp dword ptr [ebp + 0xd8]
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_0058a240]
            fld st(0)
            fmul st(0), st(1)
            fstp dword ptr [ebp + 0x18]
            fstp st(0)
            call GetAScalar
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a248]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            fxch st(3)
            fxch st(4)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fld st(4)
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x18]
            fxch st(4)
            fadd dword ptr [esp + 0x14]
            fxch st(1)
            fcomp dword ptr [gMatchData_0058a250]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x18]
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a24c]
            fxch st(2)
            fstp dword ptr [ebp + 0xec]
            fxch st(1)
            fstp dword ptr [ebp + 0xe8]
            fnstsw ax
            mov dword ptr [ebp + 0xd4], ecx
            fstp dword ptr [ebp + 0xe4]
            test ah, 0x40
            jne L00488425
            mov edx, 0xdb
            mov ecx, 1
            call AllocatePhysicsJoint
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [edx + 0x18c], eax
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x18c]
            mov dword ptr [ebp + 0xf0], ecx
            mov edx, dword ptr [eax + 0x18c]
            mov dword ptr [edx], 3
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x30]
            mov ecx, dword ptr [eax + 0x18c]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 0x18c]
            mov dword ptr [ecx + 0xc], edx
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x38]
            mov ecx, dword ptr [eax + 0x18c]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x18c]
            mov dword ptr [ecx + 0x50], 1
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + 0x18c]
            mov dword ptr [eax + 0x54], 0xa
            mov ecx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 0x18c]
            mov dword ptr [edx + 0x58], eax
    L00488425:
            mov ecx, dword ptr [ebp + 8]
            call UpdateCollisionObject
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x10]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, 6
            lea esi, [eax + 0x24]
            lea edi, [eax + 0x3c]
            rep movsd
            mov ecx, ebx
            call GetAnInt
            xor edi, edi
            mov dword ptr [ebp + 0x6c], eax
            test eax, eax
            jle L00488498
            lea esi, [ebp + 0x84]
    L0048845b:
            lea edx, [esp + 0x174]
            mov ecx, ebx
            call GetALineAndDontArgue
            test ebp, ebp
            je L0048847a
            mov eax, dword ptr [ebp + 0xc]
            mov edx, 2
            cmp eax, 5
            jg L0048847f
    L0048847a:
            mov edx, 1
    L0048847f:
            lea ecx, [esp + 0x174]
            call GetSimpleMaterial
            mov dword ptr [esi], eax
            mov eax, dword ptr [ebp + 0x6c]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L0048845b
    L00488498:
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [eax + 0x64], 0x3ecccccd
            mov eax, dword ptr [esp + 0x34]
            cmp eax, 0x64
            jle L004881f2
            mov edi, 0x10000
            mov esi, 0xb
    L004884b9:
            lea edx, [esp + 0x74]
            mov ecx, ebx
            call GetAString
            mov edx, 0x657b40
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            je L004881f2
            mov edx, offset gMatchString_00657b30
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488501
            mov ecx, ebx
            call GetAScalar
            mov ecx, dword ptr [ebp + 8]
            fsub dword ptr [gMatchFloat_0058a224]
            fstp dword ptr [ecx + 0x60]
            jmp L004884b9
    L00488501:
            mov edx, offset gMatchString_00657b20
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488528
            mov ecx, ebx
            call GetAScalar
            mov edx, dword ptr [ebp + 8]
            fsub dword ptr [gMatchFloat_0058a224]
            fstp dword ptr [edx + 0x64]
            jmp L004884b9
    L00488528:
            mov edx, offset gMatchString_00657b18
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L0048855f
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [ebp + 0xdc]
            mov ecx, ebx
            call GetAScalar
            fmul dword ptr [gMatchFloat_0058a248]
            fstp dword ptr [ebp + 0xe0]
            jmp L004884b9
    L0048855f:
            mov edx, offset gMatchFloat_00657b04
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L004885ff
            lea eax, [esp + 0x28]
            lea ecx, [esp + 0x38]
            push eax
            push ecx
            lea edx, [esp + 0x3c]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x10]
            mov ecx, ebx
            call GetAnInt
            mov edx, 0xdb
            mov ecx, eax
            call AllocatePhysicsJoint
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [edx + 0x18c], eax
            mov eax, dword ptr [ebp + 8]
            mov eax, dword ptr [eax + 0x18c]
            mov dword ptr [ebp + 0xf0], eax
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [ebp + 0xf0]
            mov eax, dword ptr [esp + 0x34]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp + 0xf0]
            mov edx, dword ptr [esp + 0x38]
            mov dword ptr [ecx + 0xc], edx
            mov eax, dword ptr [ebp + 0xf0]
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [ebp + 0xf0]
            mov dword ptr [edx], 3
            jmp L004884b9
    L004885ff:
            mov edx, offset gMatchFloat_00657af0
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L004886b4
            lea eax, [esp + 0x48]
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            lea edx, [esp + 0x34]
            mov ecx, ebx
            call GetThreeFloats
            lea edx, [esp + 0x70]
            lea eax, [esp + 0x6c]
            push edx
            push eax
            lea edx, [esp + 0x70]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x10]
            mov ecx, ebx
            call GetAnInt
            mov edx, 0xdb
            mov ecx, eax
            call AllocatePhysicsJoint
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [ecx + 0x18c], eax
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0x18c]
            mov dword ptr [ebp + 0xf0], eax
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [ebp + 0xf0]
            mov eax, dword ptr [esp + 0x2c]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp + 0xf0]
            mov edx, dword ptr [esp + 0x30]
            mov dword ptr [ecx + 0xc], edx
            mov eax, dword ptr [ebp + 0xf0]
            mov ecx, dword ptr [esp + 0x48]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [ebp + 0xf0]
            mov dword ptr [edx], 3
            jmp L004884b9
    L004886b4:
            mov edx, offset gMatchFloat_00657ad8
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L004889c4
            lea eax, [esp + 0x44]
            lea ecx, [esp + 0x40]
            push eax
            push ecx
            lea edx, [esp + 0x54]
            mov ecx, ebx
            call GetThreeFloats
            lea edx, [esp + 0x1c]
            lea eax, [esp + 0x14]
            push edx
            push eax
            lea edx, [esp + 0x20]
            mov ecx, ebx
            call GetThreeFloats
            mov ecx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x3c]
            mov edx, 0xdb
            mov ecx, 1
            call AllocatePhysicsJoint
            mov ecx, dword ptr [ebp + 8]
            fld dword ptr [esp + 0x18]
            mov dword ptr [ecx + 0x18c], eax
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x4c]
            mov eax, dword ptr [edx + 0x18c]
            mov dword ptr [ebp + 0xf0], eax
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [ebp + 0xf0]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [edx + 0xc], eax
            mov ecx, dword ptr [ebp + 0xf0]
            mov edx, dword ptr [esp + 0x44]
            fabs
            fld dword ptr [esp + 0x14]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [ebp + 0xf0]
            mov ecx, dword ptr [esp + 0x18]
            fabs
            fstp qword ptr [esp + 0x20]
            mov dword ptr [eax + 0x38], ecx
            mov edx, dword ptr [ebp + 0xf0]
            mov eax, dword ptr [esp + 0x14]
            fcom qword ptr [esp + 0x20]
            mov dword ptr [edx + 0x3c], eax
            mov ecx, dword ptr [ebp + 0xf0]
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [ecx + 0x40], edx
            mov ecx, dword ptr [ebp + 0xf0]
            fnstsw ax
            add ecx, 0x20
            test ah, 0x41
            je L004887bb
            fld dword ptr [esp + 0x1c]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004887bd
            fld dword ptr [esp + 0x1c]
            fstp dword ptr [ecx + 4]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [ecx + 8]
            mov dword ptr [ecx], 0
            jmp L00488802
    L004887bb:
            fstp st(0)
    L004887bd:
            fld qword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004887ec
            fld dword ptr [esp + 0x1c]
            fchs
            _emit 0xd9
        _emit 0x19
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [ecx + 8]
            mov dword ptr [ecx + 4], 0
            jmp L00488802
    L004887ec:
            fld dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [ecx + 4]
            mov dword ptr [ecx + 8], 0
    L00488802:
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058a254]
            fnstsw ax
            test ah, 0x41
            jne L00488865
            fdivr qword ptr [gMatchDouble_0058a258]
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
            jmp L00488875
    L00488865:
            xor eax, eax
            mov dword ptr [ecx], 0x3f800000
            fstp st(0)
            mov dword ptr [ecx + 4], eax
            mov dword ptr [ecx + 8], eax
    L00488875:
            mov eax, dword ptr [ebp + 0xf0]
            push 0xde
            push 0x14
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [eax + 0x2c]
            mov eax, dword ptr [ebp + 0xf0]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fsubp st(1), st(0)
            fstp dword ptr [eax + 0x30]
            mov eax, dword ptr [ebp + 0xf0]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fsubp st(1), st(0)
            fstp dword ptr [eax + 0x34]
            mov eax, dword ptr [ebp + 0xf0]
            mov dword ptr [eax], 5
            mov edx, dword ptr [ebp + 0x100]
            mov ecx, dword ptr [ebp + 0xf0]
            or edx, edi
            mov dword ptr [ebp + 0x100], edx
            mov dword ptr [ecx + 0x50], 1
            mov edx, dword ptr [ebp + 0xf0]
            mov dword ptr [edx + 0x54], esi
            mov eax, dword ptr [ebp + 0xf0]
            fstp dword ptr [eax + 0x58]
            call BrMemAllocate
            add esp, 8
            mov ecx, ebx
            mov dword ptr [ebp + 0xf4], eax
            call GetAScalar
            mov edx, dword ptr [ebp + 0xf4]
            mov ecx, ebx
            _emit 0xd9
        _emit 0x1a
            call GetAScalar
            mov eax, dword ptr [ebp + 0xf4]
            mov ecx, ebx
            fstp dword ptr [eax + 4]
            call GetAScalar
            mov edx, dword ptr [ebp + 0xf4]
            mov ecx, ebx
            fstp dword ptr [edx + 8]
            call GetAScalar
            mov eax, dword ptr [ebp + 0xf4]
            mov ecx, ebx
            fstp dword ptr [eax + 0xc]
            call GetAnInt
            mov ecx, dword ptr [ebp + 0xf4]
            mov dword ptr [ecx + 0x10], eax
            mov eax, dword ptr [ebp + 0xf4]
            fld dword ptr [eax + 8]
            fchs
            fmul qword ptr [gMatchDouble_0058a260]
            fldl2e
            fmulp st(1), st(0)
            fld st(0)
            frndint
            fxch st(1)
            fsub st(0), st(1)
            f2xm1
            fld1
            faddp st(1), st(0)
            fscale
            fstp st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ebp + 0xf4]
            fld dword ptr [eax + 0xc]
            fchs
            fmul qword ptr [gMatchDouble_0058a260]
            fldl2e
            fmulp st(1), st(0)
            fld st(0)
            frndint
            fxch st(1)
            fsub st(0), st(1)
            f2xm1
            fld1
            faddp st(1), st(0)
            fscale
            fstp st(1)
            fstp dword ptr [eax + 0xc]
            jmp L004884b9
    L004889c4:
            mov edx, offset gMatchString_00657ac8
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L004889e5
            or dword ptr [ebp + 0x100], 0x20000
            jmp L004884b9
    L004889e5:
            mov edx, offset gMatchFloat_00657ab4
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488a06
            or dword ptr [ebp + 0x100], 0x40000
            jmp L004884b9
    L00488a06:
            mov edx, offset gMatchFloat_00657aa0
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488a2a
            mov ecx, ebx
            call GetAnInt
            mov byte ptr [ebp + 0xfd], al
            jmp L004884b9
    L00488a2a:
            mov edx, offset gMatchString_00657a94
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488a4b
            mov edx, dword ptr [ebp + 8]
            mov byte ptr [edx + 0x4d4], 1
            jmp L004884b9
    L00488a4b:
            mov edx, offset gMatchString_00657a88
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488a74
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x19c]
            or ch, 8
            mov dword ptr [eax + 0x19c], ecx
            jmp L004884b9
    L00488a74:
            mov edx, offset gMatchFloat_00657a70
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488a9d
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x19c]
            or cl, 0x80
            mov dword ptr [eax + 0x19c], ecx
            jmp L004884b9
    L00488a9d:
            mov edx, offset gMatchString_00657a60
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488abe
            or dword ptr [ebp + 0x100], 0x80000
            jmp L004884b9
    L00488abe:
            mov edx, offset gMatchString_00657a58
            lea ecx, [esp + 0x74]
            call DRStricmp
            test eax, eax
            jne L00488adf
            or dword ptr [ebp + 0x100], 0x200000
            jmp L004884b9
    L00488adf:
            push 0xae
            call FatalError
            add esp, 4
            jmp L004884b9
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
            nop
    }
}
