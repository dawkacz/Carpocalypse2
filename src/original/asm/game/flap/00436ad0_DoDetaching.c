/* Original assembly of DoDetaching. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00436ad0
void C2_NAKED C2_HOOK_FASTCALL DoDetaching(void) {
    __asm {
            sub esp, 0x50
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [gNet_mode]
            push edi
            xor edi, edi
            cmp esi, edi
            je L00436aec
            cmp esi, 2
            jne L00436d4e
    L00436aec:
            mov eax, dword ptr [gCount_crush_detach_list]
            mov dword ptr [esp + 0x20], edi
            cmp eax, edi
            mov dword ptr [esp + 0x10], edi
            jle L00436d45
            mov dword ptr [esp + 0x1c], 0x679558
            mov ebx, offset gCrush_detach_list+0x4
            jmp L00436b18
    L00436b10:
            mov esi, dword ptr [gNet_mode]
            xor edi, edi
    L00436b18:
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            cmp eax, ecx
            mov dword ptr [esp + 0x18], 1
            ja L00436cf5
            mov ebp, dword ptr [ebx]
            mov dword ptr [esp + 0x18], edi
            mov ecx, dword ptr [ebp + 0x18d4]
            mov al, byte ptr [ecx + 0x144]
            test al, al
            je L00436bb2
            mov eax, dword ptr [ebx - 4]
            mov edx, dword ptr [ecx + 0x180]
            mov dword ptr [esp + 0x14], edx
            mov eax, dword ptr [eax + 0x60]
            cmp eax, edi
            je L00436d2b
            mov edx, dword ptr [eax]
            cmp edx, edi
            je L00436d2b
            fld dword ptr [ecx + 0x174]
            fsub dword ptr [esp + 0x14]
            fmul dword ptr [gFloat_00589ae4]
            fcom dword ptr [gCrushZero]
            fld dword ptr [esp + 0x14]
            fadd st(0), st(1)
            fnstsw ax
            test ah, 1
            je L00436ba0
            fld dword ptr [edx + 0x3c]
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L00436d2b
            jmp L00436bb2
    L00436ba0:
            fld dword ptr [edx + 0x48]
            fcompp
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L00436d2b
    L00436bb2:
            mov al, byte ptr [ecx + 0x4b8]
            test al, al
            jne L00436d2b
            mov eax, dword ptr [ebx + 0xc]
            cmp esi, edi
            je L00436cce
            cmp eax, edi
            je L00436c92
            mov edx, dword ptr [gCount_net_crush_detach_list]
            xor eax, eax
            test edx, edx
            jle L00436bfa
            mov esi, dword ptr [ebx - 4]
            mov ecx, offset gNet_crush_detach_list
    L00436be7:
            cmp dword ptr [ecx], esi
            je L00436bf5
            inc eax
            add ecx, 0x24
            cmp eax, edx
            jl L00436be7
            jmp L00436bfa
    L00436bf5:
            mov edi, 1
    L00436bfa:
            test edi, edi
            jne L00436cf5
            mov edi, dword ptr [ebx - 4]
            xor edx, edx
            mov cl, 0x33
            call NetBuildGuaranteedMessage
            mov ecx, ebp
            mov esi, eax
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x24]
            mov dword ptr [esi + 0x1c], ecx
            mov edx, dword ptr [edi + 0x60]
            push edi
            mov eax, dword ptr [edx + 8]
            mov cl, byte ptr [eax + 0x20]
            lea eax, [esp + 0x4c]
            mov byte ptr [esi + 0x20], cl
            mov edx, dword ptr [gPHIL_last_physics_tick]
            add edx, 0x78
            lea ecx, [esp + 0x28]
            push eax
            mov dword ptr [esi + 0x24], edx
            push ecx
            lea edx, [esp + 0x3c]
            lea ecx, [esp + 0x48]
            call GetSDBJointPosAndBounds
            test eax, eax
            jne L00436cf5
            push 0x41200000
            push 0xc1200000
            lea edx, [esp + 0x50]
            lea ecx, [esi + 0x28]
            call CompressVector3
            lea edx, [esp + 0x54]
            lea ecx, [esi + 0x2e]
            push 0x41200000
            push 0xc1200000
            call CompressVector3
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, esi
            push 0
            call NetGuaranteedSendMessageToEverybody
            jmp L00436cf5
    L00436c92:
            mov edx, dword ptr [gCount_net_crush_semi_detach_bit_list]
            xor eax, eax
            test edx, edx
            jle L00436cb9
            mov esi, dword ptr [ebx - 4]
            mov ecx, offset gNet_crush_semi_detach_bit_list
    L00436ca6:
            cmp dword ptr [ecx], esi
            je L00436cb4
            inc eax
            add ecx, 0x4c
            cmp eax, edx
            jl L00436ca6
            jmp L00436cb9
    L00436cb4:
            mov edi, 1
    L00436cb9:
            test edi, edi
            jne L00436cf5
            mov edx, dword ptr [ebx + 4]
            push edi
            push edx
            mov edx, dword ptr [ebx - 4]
            mov ecx, ebp
            call SendSemiDetachBit
            jmp L00436cf5
    L00436cce:
            cmp eax, edi
            push edi
            je L00436cdf
            mov edx, dword ptr [ebx - 4]
            mov ecx, ebp
            call DetachBit
            jmp L00436cf5
    L00436cdf:
            mov ecx, dword ptr [ebx + 4]
            mov edx, dword ptr [ebx - 4]
            push edi
            push edi
            lea eax, [esp + 0x24]
            push edi
            push eax
            push ecx
            mov ecx, ebp
            call SemiDetachBit
    L00436cf5:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00436d2b
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x10]
            cmp eax, edx
            je L00436d17
            mov edi, dword ptr [esp + 0x1c]
            lea esi, [ebx - 4]
            mov ecx, 5
            rep movsd
    L00436d17:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x1c]
            inc ecx
            add eax, 0x14
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x1c], eax
    L00436d2b:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [gCount_crush_detach_list]
            inc eax
            add ebx, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            jl L00436b10
    L00436d45:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [gCount_crush_detach_list], eax
    L00436d4e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x50
            ret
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
