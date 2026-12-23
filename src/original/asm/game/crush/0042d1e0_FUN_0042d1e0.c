/* Original assembly of FUN_0042d1e0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042d1e0
void C2_NAKED C2_HOOK_FASTCALL FUN_0042d1e0(tPhysics_object* pObject, int pCount, br_vector3* pArg3, br_vector3* pArg4) {
    __asm {
            sub esp, 0x14
            mov eax, dword ptr [esp + 0x1c]
            push ebx
            mov ebx, dword ptr [gCount_queued_drone_crushes]
            push ebp
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [eax]
            fxch st(3)
            fsqrt
            push esi
            push edi
            test ebx, ebx
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], ecx
            mov ebp, 0
            fst dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fdiv dword ptr [esp + 0x2c]
            fxch st(2)
            fdiv dword ptr [esp + 0x2c]
            fxch st(1)
            fdiv dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            jle L0042d316
            xor esi, esi
    L0042d26a:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + gQueued_drone_crushes]
            lea edi, [esi + gQueued_drone_crushes+0x44]
            cmp ecx, eax
            jne L0042d307
            mov ecx, dword ptr [esi + gQueued_drone_crushes+0x4]
            xor edx, edx
            test ecx, ecx
            jle L0042d2c9
    L0042d28e:
            fld dword ptr [edi + 4]
            fld dword ptr [edi - 4]
            fld dword ptr [edi]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            je L0042d363
            inc edx
            add edi, 0x44
            cmp edx, ecx
            jl L0042d28e
    L0042d2c9:
            cmp ecx, 2
            jge L0042d307
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x14]
            push edx
            mov edx, dword ptr [esp + 0x30]
            push eax
            mov eax, ecx
            shl eax, 4
            add eax, ecx
            push edx
            lea edx, [esp + 0x24]
            lea ecx, [esi + eax*4 + gQueued_drone_crushes+0x8]
            call AddDroneCrush
            mov eax, dword ptr [esi + gQueued_drone_crushes+0x4]
            mov ebx, dword ptr [gCount_queued_drone_crushes]
            inc eax
            mov dword ptr [esi + gQueued_drone_crushes+0x4], eax
    L0042d307:
            inc ebp
            add esi, 0x90
            cmp ebp, ebx
            jl L0042d26a
    L0042d316:
            cmp ebx, 4
            jge L0042d359
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x28]
            lea eax, [ebx + ebx*8]
            push edx
            mov edx, dword ptr [esp + 0x30]
            shl eax, 4
            mov dword ptr [eax + gQueued_drone_crushes], ecx
            mov ecx, dword ptr [esp + 0x18]
            push ecx
            push edx
            lea edx, [esp + 0x24]
            lea ecx, [eax + gQueued_drone_crushes+0x8]
            mov dword ptr [eax + gQueued_drone_crushes+0x4], 0
            call AddDroneCrush
            inc dword ptr [gCount_queued_drone_crushes]
    L0042d359:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 8
    L0042d363:
            mov eax, edx
            lea ecx, [ebp + ebp*8]
            fld dword ptr [esp + 0x2c]
            shl eax, 4
            shl ecx, 4
            add eax, edx
            pop edi
            pop esi
            pop ebp
            fadd dword ptr [ecx + eax*4 + gQueued_drone_crushes+0x3c]
            lea eax, [ecx + eax*4 + gQueued_drone_crushes+0x3c]
            pop ebx
            fstp dword ptr [eax]
            add esp, 0x14
            ret 8
            nop
    }
}
