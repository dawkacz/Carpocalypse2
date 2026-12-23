/* Original assembly of FUN_00423ed0. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00423ed0
int C2_NAKED C2_HOOK_FASTCALL FUN_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch) {
    __asm {
            sub esp, 0x58
            mov eax, dword ptr [esp + 0x64]
            push esi
            cmp eax, 4
            mov dword ptr [esp + 4], ecx
            lea esi, [ecx + 0x8c]
            jge L00423ef0
            xor eax, eax
            pop esi
            add esp, 0x58
            ret 0x14
    L00423ef0:
            mov eax, dword ptr [esp + 0x6c]
            xor edx, edx
            push edi
            mov dword ptr [gINT_00679434], edx
            cmp word ptr [eax + 0x700], dx
            push ebp
            push ebx
            mov dword ptr [esp + 0x14], edx
            jbe L0042411e
            lea edi, [eax + 0x304]
            add eax, 0x600
            mov dword ptr [esp + 0x74], eax
    L00423f1f:
            mov eax, dword ptr [esp + 0x74]
            cmp dword ptr [eax], 0
            jne L004240f2
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi - 4]
            fsub dword ptr [edi - 0x304]
            fxch st(1)
            fsub dword ptr [edi - 0x300]
            lea ebp, [edi - 0x304]
            fld dword ptr [edi + 4]
            fsub dword ptr [edi - 0x2fc]
            fxch st(1)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00423fab
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            jmp L00423fc3
    L00423fab:
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            mov dword ptr [esp + 0x30], 0
            mov dword ptr [esp + 0x34], 0
    L00423fc3:
            fmul dword ptr [gFLOAT_005899c0]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [ecx + 0x174]
            mov dx, word ptr [ecx + 0x176]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gFLOAT_005899c0]
            sub edx, eax
            lea eax, [eax + eax*4]
            shl eax, 4
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFLOAT_005899c0]
            add eax, offset gFace_list__car
            push edx
            lea ecx, [esp + 0x60]
            push eax
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x34]
            fadd st(0), st(1)
            lea edx, [esp + 0x24]
            push ecx
            lea eax, [esp + 0x44]
            push edx
            push eax
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            mov ecx, ebp
            fstp st(0)
            fld dword ptr [esp + 0x44]
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            call RayCastThruFaceList
            mov ebx, eax
            test ebx, ebx
            je L004240ee
            lea ecx, [esp + 0x38]
            push esi
            lea edx, [esp + 0x30]
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x48]
            fmul dword ptr [esp + 0x30]
            add esp, 0xc
            lea eax, [esp + 0x44]
            lea ecx, [esp + 0x50]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x28]
            push esi
            push eax
            push ecx
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fsub dword ptr [esi + 0x24]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [edi - 0x300]
            fsub dword ptr [esi + 0x28]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [edi - 0x2fc]
            fsub dword ptr [esi + 0x2c]
            fstp dword ptr [esp + 0x58]
            call BrMatrix34TApplyV
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x7c]
            mov ecx, dword ptr [esp + 0x24]
            add esp, 0xc
            push 0
            push ebx
            push 1
            push edx
            push eax
            mov eax, dword ptr [esp + 0x30]
            lea edx, [esp + 0x40]
            push ecx
            mov ecx, dword ptr [esp + 0x84]
            push edx
            lea edx, [esp + 0x6c]
            push eax
            call FUN_00422fe0
            mov dword ptr [esp + 0x70], eax
    L004240ee:
            mov ecx, dword ptr [esp + 0x10]
    L004240f2:
            mov edx, dword ptr [esp + 0x74]
            mov ebx, dword ptr [esp + 0x78]
            mov eax, dword ptr [esp + 0x14]
            add edx, 4
            mov dword ptr [esp + 0x74], edx
            xor edx, edx
            mov dx, word ptr [ebx + 0x700]
            inc eax
            add edi, 0xc
            cmp eax, edx
            mov dword ptr [esp + 0x14], eax
            jl L00423f1f
    L0042411e:
            mov eax, dword ptr [esp + 0x70]
            cmp eax, 4
            jl L0042412c
            mov eax, 4
    L0042412c:
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x58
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
    }
}
