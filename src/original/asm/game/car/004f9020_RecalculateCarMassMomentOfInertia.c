/* Original assembly of RecalculateCarMassMomentOfInertia. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f9020
void C2_NAKED C2_HOOK_FASTCALL RecalculateCarMassMomentOfInertia(tCar_spec* car) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push offset MasterDisableFunkotronic
            mov edi, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esi + 0xe0c]
            mov edx, offset ActorFunks
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x18], edi
            call DRActorEnumRecurse
            mov eax, dword ptr [edi + 0x270]
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L004f90c2
            lea ebp, [edi + 0x274]
    L004f9064:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f90a8
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f90a8
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f90a8
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f90a8
            xor edi, edi
    L004f9086:
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [eax + edi + 0x40]
            test ecx, ecx
            jl L004f9096
            call MasterDisableFunkotronic
    L004f9096:
            xor ecx, ecx
            inc ebx
            mov cx, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, ecx
            jl L004f9086
            mov edi, dword ptr [esp + 0x14]
    L004f90a8:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x270]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f9064
            mov esi, dword ptr [esp + 0x18]
    L004f90c2:
            mov eax, dword ptr [edi + 0x2b0]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004f9138
            lea ebp, [edi + 0x2b4]
    L004f90da:
            mov eax, dword ptr [ebp]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            je L004f911e
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f911e
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            je L004f911e
            xor ebx, ebx
            cmp word ptr [esi + 0x38], bx
            jbe L004f911e
            xor edi, edi
    L004f90fc:
            mov edx, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [edi + edx + 0x40]
            test ecx, ecx
            jl L004f910c
            call MasterDisableFunkotronic
    L004f910c:
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebx, eax
            jl L004f90fc
            mov edi, dword ptr [esp + 0x14]
    L004f911e:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 0x2b0]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004f90da
            mov esi, dword ptr [esp + 0x18]
    L004f9138:
            push 0x6601b0
            call BrMaterialFind
            add esp, 4
            test eax, eax
            je L004f916d
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            je L004f916d
            mov dword ptr [gRecalc_mass_car], esi
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [esi + 0x1960], ecx
            push 1
            mov edx, offset SetPixelmap
            mov ecx, esi
            call ForEveryCarMaterial
    L004f916d:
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
            nop
            nop
            nop
    }
}
