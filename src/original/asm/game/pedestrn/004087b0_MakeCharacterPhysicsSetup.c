/* Original assembly of MakeCharacterPhysicsSetup. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004087b0
void C2_NAKED C2_HOOK_FASTCALL MakeCharacterPhysicsSetup(tPhysics_object* obj, br_bounds3* frame, int bone_pos_null, br_vector3* bone_vec, br_vector3* bone_ptr) {
    __asm {
            sub esp, 0x40
            push ebx
            mov ebx, edx
            push ebp
            push esi
            test ebx, ebx
            push edi
            mov ebp, ecx
            je L004087fe
            fld dword ptr [ebx + 0xc]
            fld dword ptr [ebx + 0x10]
            fld dword ptr [ebx + 0x14]
            fxch st(2)
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            fxch st(2)
            fsub dword ptr [ebx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x44], eax
            fstp dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x48], ecx
            mov dword ptr [esp + 0x4c], edx
    L004087fe:
            mov edx, dword ptr [ebp + 0x20]
            mov dword ptr [esp + 0x1c], edx
            mov eax, dword ptr [edx]
            sub eax, 0
            je L00408b1b
            sub eax, 2
            je L00408889
            sub eax, 2
            jne L00408b27
            fld dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_00589388]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_00589388]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589384]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_00589388]
            fxch st(1)
            fstp dword ptr [edx + 0x38]
            mov eax, dword ptr [ebp + 0x20]
            fld dword ptr [eax + 0x38]
            fld st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x48]
            mov eax, dword ptr [ebp + 0x20]
            fxch st(3)
            _emit 0xd8
        _emit 0x2b
            fstp dword ptr [eax + 0x3c]
            mov ecx, dword ptr [ebp + 0x20]
            fxch st(1)
            fsubr dword ptr [ebx + 4]
            fstp dword ptr [ecx + 0x40]
            mov edx, dword ptr [ebp + 0x20]
            fsubr dword ptr [ebx + 8]
            fstp dword ptr [edx + 0x44]
            fstp st(0)
            jmp L00408b27
    L00408889:
            mov eax, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x5c]
            test eax, eax
            je L004088e0
            test ecx, ecx
            je L004088e0
            mov edx, dword ptr [edx + 0x40]
            mov esi, dword ptr [eax]
            mov dword ptr [edx], esi
            mov edx, dword ptr [ebp + 0x20]
            mov esi, dword ptr [eax + 4]
            mov edx, dword ptr [edx + 0x40]
            mov dword ptr [edx + 4], esi
            mov edx, dword ptr [ebp + 0x20]
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [edx + 0x40]
            mov dword ptr [edx + 8], eax
            mov edx, dword ptr [ebp + 0x20]
            mov eax, dword ptr [edx + 0x40]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax + 0xc], edx
            mov eax, dword ptr [ebp + 0x20]
            mov edx, dword ptr [eax + 0x40]
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edx + 0x10], eax
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x14], ecx
            jmp L00408b27
    L004088e0:
            fld dword ptr [gMatchFloat_00589364]
            or esi, 0xffffffff
            xor ecx, ecx
            lea edx, [esp + 0x44]
    L004088ef:
            _emit 0xd8
        _emit 0x12
            fnstsw ax
            test ah, 1
            je L004088fe
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            mov esi, ecx
    L004088fe:
            inc ecx
            add edx, 4
            cmp ecx, 3
            jl L004088ef
            lea eax, [esi + 1]
            mov ecx, 3
            cdq
            fstp st(0)
            idiv ecx
            lea eax, [esi + 2]
            mov edi, 3
            mov ecx, edx
            cdq
            fld dword ptr [ebx + ecx*4]
            idiv edi
            fadd dword ptr [ebx + ecx*4 + 0xc]
            mov edi, dword ptr [ebx + esi*4]
            lea eax, [esi*4]
            mov esi, dword ptr [ebx + esi*4 + 0xc]
            mov dword ptr [esp + eax + 0x2c], edi
            mov dword ptr [esp + eax + 0x38], esi
            lea eax, [ecx*4]
            mov ecx, dword ptr [esp + 0x5c]
            fmul dword ptr [gMatchFloat_0058938c]
            fst dword ptr [esp + eax + 0x2c]
            fstp dword ptr [esp + eax + 0x38]
            fld dword ptr [ebx + edx*4]
            fadd dword ptr [ebx + edx*4 + 0xc]
            lea eax, [edx*4]
            fmul dword ptr [gMatchFloat_0058938c]
            fst dword ptr [esp + eax + 0x2c]
            fstp dword ptr [esp + eax + 0x38]
            mov eax, dword ptr [esp + 0x58]
            test eax, eax
            jne L004089d2
            test ecx, ecx
            jne L004089d2
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x30]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x34]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x38]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0xc], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x40]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x14], ecx
            jmp L00408b27
    L004089d2:
            test eax, eax
            je L004089e4
            mov edx, dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x00
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x48], edx
            jmp L004089f0
    L004089e4:
            mov edx, dword ptr [ecx + 4]
            mov eax, dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            mov dword ptr [esp + 0x48], edx
    L004089f0:
            fld st(0)
            fld dword ptr [esp + 0x48]
            fld st(2)
            fld dword ptr [esp + 0x48]
            fxch st(3)
            fsub dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x4c], eax
            fld dword ptr [esp + 0x4c]
            fxch st(3)
            fst dword ptr [esp + 0x5c]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fxch st(3)
            fsub dword ptr [esp + 0x34]
            fst dword ptr [esp + 0x28]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x4c]
            fsub dword ptr [esp + 0x40]
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fld st(3)
            fxch st(5)
            fmul dword ptr [esp + 0x58]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00408acf
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [ecx + 0x40]
            mov dword ptr [edx], eax
            mov ecx, dword ptr [ebp + 0x20]
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [ecx + 0x40]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ebp + 0x20]
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [ecx + 0x40]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp + 0x20]
            mov edx, dword ptr [ecx + 0x40]
            fstp dword ptr [edx + 0xc]
            mov eax, dword ptr [ebp + 0x20]
            mov edx, dword ptr [esp + 0x48]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [ebp + 0x20]
            mov edx, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ecx + 0x14], edx
            jmp L00408b27
    L00408acf:
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x38]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [ebp + 0x20]
            mov edx, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [ebp + 0x20]
            mov edx, dword ptr [esp + 0x40]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [eax + 0x40]
            fstp dword ptr [ecx + 0xc]
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x48]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [esp + 0x4c]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x14], ecx
            jmp L00408b27
    L00408b1b:
            lea edi, [edx + 4]
            mov ecx, 6
            mov esi, ebx
            rep movsd
    L00408b27:
            mov ecx, dword ptr [ebp + 0x20]
            call FillInShape
            mov ecx, ebp
            call UpdateCollisionObject
            test ebx, ebx
            jne L00408b67
            mov ebx, dword ptr [ebp + 0x20]
            add ebx, 4
            fld dword ptr [ebx + 0xc]
            fld dword ptr [ebx + 0x10]
            fld dword ptr [ebx + 0x14]
            fxch st(2)
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            fxch st(2)
            fsub dword ptr [ebx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
    L00408b67:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [ebp + 4]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x5c]
            fld st(1)
            fld st(2)
            fadd dword ptr [esp + 0x5c]
            fxch st(4)
            fstp dword ptr [esp + 0x5c]
            fxch st(1)
            fadd dword ptr [esp + 0x5c]
            fxch st(1)
            fadd dword ptr [esp + 0x5c]
            fld dword ptr [ebp + 4]
            fxch st(5)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589390]
            fxch st(1)
            fmul dword ptr [ebp + 4]
            mov eax, dword ptr [esp + 0x54]
            test eax, eax
            fmul dword ptr [gMatchFloat_00589390]
            fxch st(1)
            fstp dword ptr [ebp + 0x10]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [ebp + 0xc]
            fmul dword ptr [gMatchFloat_00589390]
            fstp dword ptr [ebp + 8]
            fstp st(0)
            je L00408c18
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_00589388]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_00589388]
            fxch st(1)
            _emit 0xd8
        _emit 0x2b
            fld dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_00589388]
            fxch st(1)
            fstp dword ptr [ebp + 0x14]
            fxch st(1)
            fsubr dword ptr [ebx + 4]
            fstp dword ptr [ebp + 0x18]
            fsubr dword ptr [ebx + 8]
            fstp dword ptr [ebp + 0x1c]
    L00408c18:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret 0xc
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
