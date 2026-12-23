/* Original assembly of MasterEnableCarFunks. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f8e10
void C2_NAKED C2_HOOK_FASTCALL MasterEnableCarFunks(tCar_spec* pCar) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [ecx + 0x18d4]
            mov ecx, dword ptr [ecx + 0xe0c]
            push offset MasterEnableFunkotronic
            mov edx, offset ActorFunks
            mov dword ptr [esp + 0x18], edi
            call DRActorEnumRecurse
            mov eax, dword ptr [edi + 0x270]
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L004f8ea8
            lea ebp, [edi + 0x274]
    L004f8e4e:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f8e92
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f8e92
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f8e92
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f8e92
            xor edi, edi
    L004f8e70:
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [eax + edi + 0x40]
            test ecx, ecx
            jl L004f8e80
            call MasterEnableFunkotronic
    L004f8e80:
            xor ecx, ecx
            inc ebx
            mov cx, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, ecx
            jl L004f8e70
            mov edi, dword ptr [esp + 0x14]
    L004f8e92:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x270]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f8e4e
    L004f8ea8:
            mov eax, dword ptr [edi + 0x2b0]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004f8f1a
            lea ebp, [edi + 0x2b4]
    L004f8ec0:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f8f04
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f8f04
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f8f04
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f8f04
            xor edi, edi
    L004f8ee2:
            mov edx, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [edi + edx + 0x40]
            test ecx, ecx
            jl L004f8ef2
            call MasterEnableFunkotronic
    L004f8ef2:
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, eax
            jl L004f8ee2
            mov edi, dword ptr [esp + 0x14]
    L004f8f04:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x2b0]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f8ec0
    L004f8f1a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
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
            nop
            nop
            nop
            nop
    }
}
