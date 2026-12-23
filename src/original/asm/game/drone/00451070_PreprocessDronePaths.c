/* Original assembly of PreprocessDronePaths. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00451070
void C2_NAKED C2_HOOK_FASTCALL PreprocessDronePaths(void) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [gCount_drone_path_nodes]
            push ebx
            xor ebx, ebx
            cmp eax, ebx
            mov dword ptr [esp + 8], ebx
            jle L0045120b
            mov edx, dword ptr [gDrone_path_nodes]
            push edi
            push esi
            push ebp
            xor esi, esi
    L00451092:
            xor edi, edi
            cmp word ptr [edx + esi + 0x12c], bx
            jbe L004511eb
            mov ecx, esi
    L004510a4:
            movsx eax, word ptr [edx + ecx + 0xc]
            lea ebp, [eax + eax*8]
            lea ebp, [eax + ebp*2]
            lea eax, [eax + ebp*4]
            fld dword ptr [edx + eax*4]
            fsub dword ptr [edx + esi]
            fstp dword ptr [edx + ecx + 0x10]
            mov edx, dword ptr [gDrone_path_nodes]
            movsx eax, word ptr [edx + ecx + 0xc]
            lea ebp, [eax + eax*8]
            lea ebp, [eax + ebp*2]
            lea eax, [eax + ebp*4]
            fld dword ptr [edx + eax*4 + 4]
            fsub dword ptr [edx + esi + 4]
            fstp dword ptr [edx + ecx + 0x14]
            mov edx, dword ptr [gDrone_path_nodes]
            movsx eax, word ptr [edx + ecx + 0xc]
            lea ebp, [eax + eax*8]
            lea ebp, [eax + ebp*2]
            lea eax, [eax + ebp*4]
            fld dword ptr [edx + eax*4 + 8]
            fsub dword ptr [edx + esi + 8]
            fstp dword ptr [edx + ecx + 0x18]
            mov eax, dword ptr [gDrone_path_nodes]
            fld dword ptr [eax + ecx + 0x10]
            fld dword ptr [eax + ecx + 0x14]
            fld dword ptr [eax + ecx + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fstp dword ptr [eax + ecx + 0x28]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + ecx + 0x14]
            fld dword ptr [edx + ecx + 0x18]
            fld dword ptr [edx + ecx + 0x10]
            fst dword ptr [esp + 0x10]
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589de4]
            fnstsw ax
            test ah, 0x41
            jne L004511b2
            fdivr qword ptr [gMatchDouble_00589de8]
            fld dword ptr [edx + ecx + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [edx + ecx + 0x1c]
            mov eax, dword ptr [gDrone_path_nodes]
            fld dword ptr [eax + ecx + 0x14]
            fmul st(0), st(1)
            fstp dword ptr [eax + ecx + 0x20]
            mov eax, dword ptr [gDrone_path_nodes]
            fld dword ptr [eax + ecx + 0x18]
            fmul st(0), st(1)
            fstp dword ptr [eax + ecx + 0x24]
            fstp st(0)
            jmp L004511cf
    L004511b2:
            mov dword ptr [edx + ecx + 0x1c], 0x3f800000
            mov edx, dword ptr [gDrone_path_nodes]
            fstp st(0)
            mov dword ptr [edx + ecx + 0x20], ebx
            mov eax, dword ptr [gDrone_path_nodes]
            mov dword ptr [eax + ecx + 0x24], ebx
    L004511cf:
            mov edx, dword ptr [gDrone_path_nodes]
            xor eax, eax
            inc edi
            add ecx, 0x24
            mov ax, word ptr [edx + esi + 0x12c]
            cmp edi, eax
            jl L004510a4
    L004511eb:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCount_drone_path_nodes]
            inc eax
            add esi, 0x134
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00451092
            pop ebp
            pop esi
            pop edi
    L0045120b:
            pop ebx
            add esp, 8
            ret
    }
}
