/* Original assembly of MungeGlassFragments2. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f0150
void C2_NAKED C2_HOOK_FASTCALL MungeGlassFragments2(int pEnd_race) {
    __asm {
            sub esp, 0x14
            mov dword ptr [esp + 8], ecx
            call GetTotalTime
            mov ecx, eax
            _emit 0xa1
        _emit 0xc0
        _emit 0x7f
        _emit 0x6a
        _emit 0x00
            test eax, eax
            mov dword ptr [esp], ecx
            je L004f02a0
            mov dword ptr [esp + 0xc], ecx
            mov dword ptr [esp + 0x10], 0
            fild qword ptr [esp + 0xc]
            push edi
            push esi
            push ebp
            push ebx
            _emit 0xda
        _emit 0x25
        _emit 0xc0
        _emit 0x7f
        _emit 0x6a
        _emit 0x00
            mov edi, offset gSmash_glass_fragments+0x34
            mov dword ptr [esp + 0x14], 0xc8
            fstp dword ptr [esp + 0x1c]
    L004f019a:
            mov eax, dword ptr [edi - 0x2c]
            test eax, eax
            je L004f0286
            mov edx, dword ptr [esp + 0x18]
            test edx, edx
            jne L004f01f8
            cmp ecx, eax
            jb L004f01cc
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004f01f8
            call ARGetReplayRate
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x41
            je L004f01f8
    L004f01cc:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edi - 0x28]
            cmp edx, eax
            jb L004f01f8
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [edi - 0x34]
            push eax
            call FUN_004eff30
            cmp byte ptr [edi], 0
            je L004f01ec
            mov byte ptr [edi], 0
    L004f01ec:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [edi - 0x20], ecx
            jmp L004f0286
    L004f01f8:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edi - 0x2c]
            mov ebx, dword ptr [edi - 0x1c]
            cmp edx, eax
            jb L004f025a
            test ebx, ebx
            jl L004f0230
            push 0
            push 0
            push 0
            push 0
            push 0
            mov edx, dword ptr [edi - 0x20]
            push 0
            push 0
            push 0
            push 0
            push 0
            push 0
            push 0
            push 0
            mov ecx, ebx
            call PipeSingleShrapnelShower
            jmp L004f025a
    L004f0230:
            push 0
            push 0
            test ebx, 0x40000000
            push 0
            push 0
            je L004f0250
            mov edx, dword ptr [edi - 0x20]
            push 0
            push 0
            mov ecx, ebx
            call PipeSingleGibShower
            jmp L004f025a
    L004f0250:
            mov edx, dword ptr [edi - 0x20]
            mov ecx, ebx
            call PipeSingleBloodSpurt
    L004f025a:
            mov esi, offset gSmash_glass_fragments+0x8
            mov ebp, 0xc8
    L004f0264:
            cmp dword ptr [esi], 0
            je L004f0280
            cmp dword ptr [esi + 0x10], ebx
            jne L004f0280
            mov eax, dword ptr [esi - 8]
            push eax
            call BrActorRemove
            add esp, 4
            mov dword ptr [esi], 0
    L004f0280:
            add esi, 0x38
            dec ebp
            jne L004f0264
    L004f0286:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x10]
            add edi, 0x38
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L004f019a
            pop ebx
            pop ebp
            pop esi
            pop edi
    L004f02a0:
            _emit 0x89
        _emit 0x0d
        _emit 0xc0
        _emit 0x7f
        _emit 0x6a
        _emit 0x00
            add esp, 0x14
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
