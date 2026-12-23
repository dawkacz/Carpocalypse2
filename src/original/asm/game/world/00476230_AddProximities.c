/* Original assembly of AddProximities. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00476230
br_uint_32 C2_NAKED C2_HOOK_FASTCALL AddProximities(br_actor* pActor, br_material* pMat, void* pData) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [ecx + 0x18]
            push edi
            test eax, eax
            mov dword ptr [esp + 4], ecx
            je L00476425
            mov edi, dword ptr [eax + 0xc]
            cmp word ptr [eax + 0x12], 0
            mov dword ptr [esp + 8], 0
            mov dword ptr [esp + 0xc], edi
            jbe L00476425
            mov edx, dword ptr [esp + 0x14]
            push esi
            push ebp
            push ebx
    L00476264:
            mov eax, dword ptr [edi + 8]
            mov esi, dword ptr [edx + 8]
            cmp eax, esi
            jne L00476401
            xor ebx, ebx
            xor esi, esi
            jmp L0047627c
    L00476278:
            mov ecx, dword ptr [esp + 0x10]
    L0047627c:
            mov ecx, dword ptr [ecx + 0x18]
            xor eax, eax
            mov ax, word ptr [edi]
            add edi, 2
            mov ecx, dword ptr [ecx + 8]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + eax*8]
            mov eax, dword ptr [edx + 0x150]
            lea ebp, [eax + eax*2]
            lea eax, [eax + ebp*4]
            mov ebp, dword ptr [edx + 0x154]
            lea eax, [esi + eax*4]
            add esi, 0xc
            add eax, ebp
            mov ebp, dword ptr [ecx]
            mov dword ptr [eax], ebp
            mov ebp, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], ebp
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], ecx
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [gFunk_temp_vertices]
            mov ecx, dword ptr [eax + 0x18]
            xor eax, eax
            mov ax, word ptr [edi - 2]
            mov ecx, dword ptr [ecx + 8]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + eax*8]
            mov eax, dword ptr [edx + 0x150]
            lea eax, [eax + eax*2]
            lea eax, [ebx + eax*4]
            inc ebx
            cmp esi, 0x24
            mov dword ptr [ebp + eax*4], ecx
            jl L00476278
            mov edi, dword ptr [esp + 0x18]
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gDouble_0058a068+0xf0]
            fnstsw ax
            test ah, 0x41
            jne L0047638b
            fdivr qword ptr [gDouble_0058a068+0xb8]
            mov eax, dword ptr [edx + 0x150]
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edx + 0x154]
            fld dword ptr [edi + 0x18]
            fmul st(0), st(1)
            fstp dword ptr [ecx + eax*4 + 0x24]
            mov eax, dword ptr [edx + 0x150]
            fld dword ptr [edi + 0x1c]
            lea ecx, [eax + eax*2]
            fmul st(0), st(1)
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edx + 0x154]
            fstp dword ptr [ecx + eax*4 + 0x28]
            mov eax, dword ptr [edx + 0x150]
            fld dword ptr [edi + 0x20]
            lea ecx, [eax + eax*2]
            fmul st(0), st(1)
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edx + 0x154]
            fstp dword ptr [ecx + eax*4 + 0x2c]
            fstp st(0)
            jmp L004763d5
    L0047638b:
            mov eax, dword ptr [edx + 0x150]
            fstp st(0)
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edx + 0x154]
            mov dword ptr [ecx + eax*4 + 0x24], 0x3f800000
            mov eax, dword ptr [edx + 0x150]
            mov esi, dword ptr [edx + 0x154]
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            xor ecx, ecx
            mov dword ptr [esi + eax*4 + 0x28], ecx
            mov eax, dword ptr [edx + 0x150]
            lea esi, [eax + eax*2]
            lea eax, [eax + esi*4]
            mov esi, dword ptr [edx + 0x154]
            mov dword ptr [esi + eax*4 + 0x2c], ecx
    L004763d5:
            mov eax, dword ptr [edx + 0x150]
            fld dword ptr [edi + 0x24]
            lea ecx, [eax + eax*2]
            fchs
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edx + 0x154]
            fstp dword ptr [ecx + eax*4 + 0x30]
            mov eax, dword ptr [edx + 0x150]
            mov ecx, dword ptr [esp + 0x10]
            inc eax
            mov dword ptr [edx + 0x150], eax
    L00476401:
            mov esi, dword ptr [ecx + 0x18]
            mov eax, dword ptr [esp + 0x14]
            xor ebx, ebx
            inc eax
            mov bx, word ptr [esi + 0x12]
            add edi, 0x28
            cmp eax, ebx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], edi
            jl L00476264
            pop ebx
            pop ebp
            pop esi
    L00476425:
            xor eax, eax
            pop edi
            add esp, 0xc
            ret 4
            nop
            nop
    }
}
