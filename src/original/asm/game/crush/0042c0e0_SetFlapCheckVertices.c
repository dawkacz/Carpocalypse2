/* Original assembly of SetFlapCheckVertices. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042c0e0
void C2_NAKED C2_HOOK_FASTCALL SetFlapCheckVertices(tCar_crush_flap_data* pFlap_data, const br_model* pModel, tModel_detail_vertex_data* pVertex_data) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            mov ebx, edx
            mov ebp, ecx
            xor edx, edx
            xor eax, eax
            mov ax, word ptr [ebp + 0xa]
            xor ecx, ecx
            mov cx, word ptr [ebp + 0x10]
            push esi
            mov esi, dword ptr [ebx + 8]
            push edi
            lea eax, [eax + eax*4]
            lea edi, [ecx + ecx*4]
            mov dx, word ptr [ebp + 0xe]
            fld dword ptr [esi + edi*8]
            fld dword ptr [esi + edi*8 + 4]
            lea ecx, [esi + eax*8]
            lea eax, [esi + edi*8]
            lea edx, [edx + edx*4]
            fld dword ptr [eax + 8]
            fxch st(2)
            fsub dword ptr [ecx]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fsub dword ptr [ecx + 8]
            fld dword ptr [esi + edx*8]
            fld dword ptr [esi + edx*8 + 4]
            fld dword ptr [esi + edx*8 + 8]
            fxch st(2)
            fsub dword ptr [ecx]
            lea eax, [esi + edx*8]
            fstp dword ptr [esp + 0x18]
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fxch st(4)
            fst dword ptr [esp + 0x28]
            fld st(2)
            fld st(3)
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fxch st(4)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp st(1)
            fld st(0)
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x18]
            fld st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(3), st(0)
            fsubp st(1), st(0)
            fld st(0)
            fmul st(0), st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0042c1ea
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L0042c20a
    L0042c1ea:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L0042c20a:
            fld dword ptr [ecx]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            cmp word ptr [ebx + 0x10], 0
            mov dword ptr [esp + 0x10], 0
            fstp dword ptr [esp + 0x30]
            jbe L0042c2f6
    L0042c243:
            mov ecx, dword ptr [ebx + 8]
            xor eax, eax
            mov ax, word ptr [ebp + 0xe]
            mov esi, dword ptr [esp + 0x10]
            and esi, 0xffff
            lea eax, [eax + eax*4]
            lea edi, [esi + esi*4]
            lea edx, [ecx + eax*8]
            xor eax, eax
            mov ax, word ptr [ebp + 0xa]
            push edx
            shl edi, 3
            lea eax, [eax + eax*4]
            lea edx, [ecx + eax*8]
            add ecx, edi
            call PointEdgeDistSq
            mov ecx, dword ptr [ebx + 8]
            fld dword ptr [edi + ecx + 8]
            lea eax, [edi + ecx]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [eax + 4]
            fmul dword ptr [esp + 0x28]
            faddp st(1), st(0)
            fld dword ptr [eax]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsub dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x14]
            fcomp dword ptr [gCrushReattachDistanceSquared]
            fnstsw ax
            test ah, 0x41
            jne L0042c2cf
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_00589a6c]
            fnstsw ax
            test ah, 0x41
            jne L0042c2cf
            mov eax, dword ptr [esp + 0x38]
            lea edx, [esi + esi*4]
            mov cl, byte ptr [eax + edx*2 + 6]
            lea eax, [eax + edx*2 + 6]
            or cl, 2
            jmp L0042c2e1
    L0042c2cf:
            mov edx, dword ptr [esp + 0x38]
            lea ecx, [esi + esi*4]
            lea eax, [edx + ecx*2 + 6]
            mov cl, byte ptr [edx + ecx*2 + 6]
            and cl, 0xfd
    L0042c2e1:
            mov byte ptr [eax], cl
            mov eax, dword ptr [esp + 0x10]
            inc eax
            cmp ax, word ptr [ebx + 0x10]
            mov dword ptr [esp + 0x10], eax
            jb L0042c243
    L0042c2f6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 4
    }
}
