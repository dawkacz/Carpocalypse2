/* Original assembly of RestoreCarPixelmaps. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f9620
void C2_NAKED C2_HOOK_FASTCALL RestoreCarPixelmaps(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push offset MasterEnableFunkotronic
            mov edi, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esi + 0xe0c]
            mov edx, offset ActorFunks
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x18], edi
            call DRActorEnumRecurse
            mov eax, dword ptr [edi + 0x270]
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L004f96c2
            lea ebp, [edi + 0x274]
    L004f9664:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f96a8
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f96a8
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f96a8
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f96a8
            xor edi, edi
    L004f9686:
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [eax + edi + 0x40]
            test ecx, ecx
            jl L004f9696
            call MasterEnableFunkotronic
    L004f9696:
            xor ecx, ecx
            inc ebx
            mov cx, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, ecx
            jl L004f9686
            mov edi, dword ptr [esp + 0x14]
    L004f96a8:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x270]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f9664
            mov esi, dword ptr [esp + 0x18]
    L004f96c2:
            mov eax, dword ptr [edi + 0x2b0]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004f9738
            lea ebp, [edi + 0x2b4]
    L004f96da:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f971e
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f971e
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f971e
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f971e
            xor edi, edi
    L004f96fc:
            mov edx, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [edi + edx + 0x40]
            test ecx, ecx
            jl L004f970c
            call MasterEnableFunkotronic
    L004f970c:
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, eax
            jl L004f96fc
            mov edi, dword ptr [esp + 0x14]
    L004f971e:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x2b0]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f96da
            mov esi, dword ptr [esp + 0x18]
    L004f9738:
            push 1
            mov edx, offset RestorePixelmap
            mov ecx, esi
            call ForEveryCarMaterial
            mov dword ptr [esi + 0x1960], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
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
