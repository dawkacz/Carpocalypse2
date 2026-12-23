/* Original assembly of FUN_00435110. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435110
void C2_NAKED C2_HOOK_FASTCALL FUN_00435110(tCar_crush_shape_info* shape_info, tCrush_bend_context* context) {
    __asm {
            sub esp, 0x78
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x24], edx
            mov ecx, dword ptr [esi + 0x10]
            mov eax, dword ptr [esi + 0xc]
            cmp eax, ecx
            mov dword ptr [esp + 0x20], ecx
            je L00435303
            mov edx, dword ptr [edx + 0x34]
            mov eax, dword ptr [esi]
            add eax, 0x38
            xor ebp, ebp
            mov edx, dword ptr [edx + 0x20]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [eax + 4]
            cmp edx, ebp
            mov dword ptr [esp + 0x1c], edx
            jle L00435252
            mov edx, dword ptr [eax + 0xc]
            mov ebx, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x18], edx
            lea edi, [esp + 0x2c]
            jmp L00435167
    L00435163:
            mov edx, dword ptr [esp + 0x18]
    L00435167:
            xor eax, eax
            mov al, byte ptr [ebx]
            lea eax, [eax + eax*2]
            lea ecx, [edx + eax*4]
            xor eax, eax
            mov al, byte ptr [ebx + 1]
            lea eax, [eax + eax*2]
            fld dword ptr [edx + eax*4 + 8]
            fcomp dword ptr [esp + 0x10]
            lea edx, [edx + eax*4]
            fld dword ptr [ecx + 8]
            fnstsw ax
            fcomp dword ptr [esp + 0x10]
            test ah, 1
            fnstsw ax
            je L004351a0
            test ah, 0x41
            jne L004351ac
            mov eax, 1
            jmp L004351ae
    L004351a0:
            test ah, 1
            je L004351ac
            mov eax, 1
            jmp L004351ae
    L004351ac:
            xor eax, eax
    L004351ae:
            test eax, eax
            je L00435236
            fld dword ptr [ecx + 8]
            fsub dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gUNK_00589a44]
            fnstsw ax
            test ah, 1
            jne L00435236
            fld dword ptr [edx + 8]
            fsub dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gUNK_00589a44]
            fnstsw ax
            test ah, 1
            jne L00435236
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 8]
            fsub dword ptr [edx + 8]
            fxch st(1)
            fsubr dword ptr [esp + 0x10]
            fld dword ptr [ecx]
            fxch st(2)
            fdivp st(1), st(0)
            inc ebp
            add edi, 0xc
            cmp ebp, 8
            fld dword ptr [ecx + 4]
            fxch st(2)
            fsub dword ptr [edx]
            fxch st(2)
            fsub dword ptr [edx + 4]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [ecx]
            fxch st(3)
            fmul st(0), st(2)
            fld dword ptr [ecx + 4]
            fxch st(4)
            faddp st(2), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [edi - 0x10]
            fxch st(2)
            fstp dword ptr [edi - 0xc]
            fxch st(1)
            fstp dword ptr [edi - 8]
            fstp st(0)
            je L0043524e
    L00435236:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x1c]
            inc eax
            add ebx, 2
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00435163
    L0043524e:
            mov ecx, dword ptr [esp + 0x20]
    L00435252:
            mov eax, dword ptr [esi + 0xc]
            lea edx, [eax + ebp]
            cmp edx, ecx
            jle L00435260
            sub ecx, eax
            mov ebp, ecx
    L00435260:
            mov ecx, dword ptr [esi + 0xc]
            test ebp, ebp
            jle L0043529e
            mov eax, ecx
            mov edx, ebp
            shl eax, 3
            sub eax, ecx
            lea ecx, [esp + 0x2c]
            shl eax, 3
    L00435277:
            mov edi, dword ptr [esi + 0x18]
            mov ebx, dword ptr [ecx - 4]
            add ecx, 0xc
            mov dword ptr [eax + edi + 0x18], ebx
            mov edi, dword ptr [esi + 0x18]
            mov ebx, dword ptr [ecx - 0xc]
            mov dword ptr [eax + edi + 0x1c], ebx
            mov edi, dword ptr [esi + 0x18]
            mov ebx, dword ptr [ecx - 8]
            mov dword ptr [eax + edi + 0x20], ebx
            add eax, 0x38
            dec edx
            jne L00435277
    L0043529e:
            mov eax, dword ptr [esi + 0xc]
            xor edx, edx
            mov dword ptr [esi + 0x14], eax
            add eax, ebp
            test eax, eax
            mov dword ptr [esi + 0xc], eax
            jle L004352dd
            xor eax, eax
    L004352b1:
            mov ecx, dword ptr [esi + 0x18]
            add ecx, eax
            mov edi, dword ptr [ecx + 0x18]
            mov dword ptr [ecx + 0x2c], edi
            mov ecx, dword ptr [esi + 0x18]
            add ecx, eax
            mov edi, dword ptr [ecx + 0x1c]
            mov dword ptr [ecx + 0x30], edi
            mov ecx, dword ptr [esi + 0x18]
            add ecx, eax
            inc edx
            add eax, 0x38
            mov edi, dword ptr [ecx + 0x20]
            mov dword ptr [ecx + 0x34], edi
            mov ecx, dword ptr [esi + 0xc]
            cmp edx, ecx
            jl L004352b1
    L004352dd:
            mov eax, dword ptr [esi + 0xc]
            xor edi, edi
            test eax, eax
            jle L00435303
            xor ebx, ebx
    L004352e8:
            mov eax, dword ptr [esi + 0x18]
            mov edx, dword ptr [esp + 0x24]
            lea ecx, [ebx + eax + 0x18]
            call FUN_00434f60
            mov eax, dword ptr [esi + 0xc]
            inc edi
            add ebx, 0x38
            cmp edi, eax
            jl L004352e8
    L00435303:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x78
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
