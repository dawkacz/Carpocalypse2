/* Original assembly of LastChanceForPedEffects. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d5970
void C2_NAKED C2_HOOK_FASTCALL LastChanceForPedEffects(void) {
    __asm {
            mov ecx, dword ptr [gPed_count]
            mov eax, dword ptr [gPedestrian_array]
            sub esp, 0x10
            push ebp
            xor ebp, ebp
            test ecx, ecx
            jle L004d5b0b
            push edi
            push esi
            push ebx
            lea edi, [eax + 0xc]
            mov ebx, 1
    L004d5994:
            test byte ptr [edi - 4], bl
            je L004d5af7
            mov esi, dword ptr [edi]
            test esi, esi
            je L004d5af7
            mov ecx, dword ptr [esi + 0xc4]
            test cl, 2
            je L004d5aee
            mov al, byte ptr [esi + 0xca]
            cmp al, 2
            jb L004d5aee
            fld dword ptr [esi + 0xe4]
            and eax, 0xff
            xor ecx, ecx
            mov dword ptr [esp + 0x10], eax
            xor eax, eax
            fild dword ptr [esp + 0x10]
            fdivr qword ptr [gPed_kill_min_height]
            fxch st(1)
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [esp + 0x14]
            mov al, byte ptr [esi + 0xca]
            fld dword ptr [esi + 0xe8]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fdivr qword ptr [gPed_kill_min_height]
            fxch st(1)
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [esp + 0x18]
            mov cl, byte ptr [esi + 0xca]
            fld dword ptr [esi + 0xec]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            fdivr qword ptr [gPed_kill_min_height]
            fxch st(1)
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi + 0xc4]
            test al, bl
            jne L004d5a50
            or eax, ebx
            mov word ptr [esi + 0xc8], 0xffff
            mov dword ptr [esi + 0xc4], eax
            jmp L004d5ab2
    L004d5a50:
            fld dword ptr [esi + 0x124]
            fsub dword ptr [esi + 0x128]
            push ecx
            lea edx, [esi + 0x108]
            lea eax, [esi + 0xfc]
            lea ecx, [esi + 0xf0]
            fsub dword ptr [gFLOAT_0058ab84]
            fstp dword ptr [esp]
            push 0
            push edx
            push eax
            mov eax, dword ptr [gPed_smear_material]
            lea edx, [esp + 0x24]
            push ecx
            push edx
            lea ecx, [esi + 0xd8]
            push eax
            push ecx
            lea edx, [esi + 0xcc]
            lea ecx, [esi + 0xc8]
            call SkidSection
            test eax, eax
            je L004d5ab2
            mov eax, dword ptr [esi + 0xc4]
            and al, 0xfe
            mov dword ptr [esi + 0xc4], eax
    L004d5ab2:
            mov eax, dword ptr [esp + 0x14]
            lea edx, [esi + 0xfc]
            mov dword ptr [esi + 0xfc], eax
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [esi + 0xf0]
            add esi, 0x108
            mov dword ptr [edx + 8], eax
            mov edx, dword ptr [ecx]
            mov dword ptr [esi], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [esi + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esi + 8], ecx
            jmp L004d5af7
    L004d5aee:
            and ecx, 0xfffffffe
            mov dword ptr [esi + 0xc4], ecx
    L004d5af7:
            mov eax, dword ptr [gPed_count]
            inc ebp
            add edi, 0x54
            cmp ebp, eax
            jl L004d5994
            pop ebx
            pop esi
            pop edi
    L004d5b0b:
            pop ebp
            add esp, 0x10
            ret
    }
}
