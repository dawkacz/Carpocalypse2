/* Original assembly of LoadPerRaceDroneStuff. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044fda0
void C2_NAKED C2_HOOK_FASTCALL LoadPerRaceDroneStuff(void) {
    __asm {
            mov edx, dword ptr [gCount_drone_forms]
            sub esp, 0x30c
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp edx, ebx
            push edi
            jle L0044fde1
            mov eax, offset gDrone_forms+0x70
            mov ecx, edx
    L0044fdbd:
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax], 0xffffffff
            mov dword ptr [eax + 4], ebx
            mov dword ptr [eax + 8], 0xffffffff
            mov dword ptr [eax + 0xc], ebx
            mov dword ptr [eax + 0x10], ebx
            mov dword ptr [eax + 0x14], ebx
            add eax, 0x88
            dec ecx
            jne L0044fdbd
    L0044fde1:
            mov eax, dword ptr [gCount_drones]
            mov dword ptr [esp + 0x10], ebx
            cmp eax, ebx
            jle L0044ffe9
            xor ecx, ecx
            mov dword ptr [esp + 0x14], ecx
            jmp L0044fdfe
    L0044fdfa:
            mov ecx, dword ptr [esp + 0x14]
    L0044fdfe:
            mov eax, dword ptr [gDrone_specs]
            mov edi, offset gApplication_path
            push 0x594db0
            mov eax, dword ptr [eax + ecx + 4]
            mov edx, dword ptr [eax + 0x6c]
            inc edx
            mov dword ptr [eax + 0x6c], edx
            mov edx, dword ptr [gDrone_specs]
            xor eax, eax
            lea ebx, [edx + ecx]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x120]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x120]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x120]
            call PathCat
            mov ecx, dword ptr [ebx + 4]
            lea edx, [esp + 0x11c]
            push ecx
            lea ecx, [esp + 0x120]
            call PathCat
            lea ecx, [esp + 0x11c]
            call OpenPackFileAndSetTiffLoading
            mov ecx, ebx
            mov dword ptr [esp + 0x18], eax
            call LoadDroneActorsModels
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov ebp, dword ptr [ebx + 4]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 0x594db0
            shr ecx, 2
            rep movsd
            mov ecx, eax
            lea edx, [esp + 0x20]
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x20]
            call PathCat
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x1c]
            push ebp
            call PathCat
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x1c]
            push ebp
            call PathCat
            mov edi, 0x594db8
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x1c]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            mov edx, 0x58f9e0
            rep movsb
            lea ecx, [esp + 0x1c]
            call DRfopen
            mov edi, eax
            test edi, edi
            jne L0044ff31
            lea eax, [esp + 0x1c]
            push eax
            push 0xaf
            call FatalError
            add esp, 8
    L0044ff31:
            mov ecx, edi
            call PFfeof
            test eax, eax
            jne L0044ff92
    L0044ff3c:
            lea edx, [esp + 0x21c]
            mov ecx, edi
            call GetALineAndDontArgue
            mov esi, offset gMatchFloat_00594e58
            lea eax, [esp + 0x21c]
    L0044ff56:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0044ff7a
            test cl, cl
            je L0044ff76
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0044ff7a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L0044ff56
    L0044ff76:
            xor eax, eax
            jmp L0044ff7f
    L0044ff7a:
            sbb eax, eax
            sbb eax, -1
    L0044ff7f:
            test eax, eax
            je L00450108
            mov ecx, edi
            call PFfeof
            test eax, eax
            je L0044ff3c
    L0044ff92:
            mov ecx, dword ptr [ebx + 4]
            push ecx
            push 0xaf
            call FatalError
            add esp, 8
    L0044ffa3:
            mov edx, edi
            mov ecx, ebx
            call LoadFunksAndGrooves
            mov ecx, edi
            call PFfclose
            mov ecx, dword ptr [esp + 0x18]
            call ClosePackFileAndSetTiffLoading
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCount_drones]
            inc eax
            add edx, 0x5d8
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edx
            jl L0044fdfa
            mov edx, dword ptr [gCount_drone_forms]
            xor ebx, ebx
    L0044ffe9:
            cmp edx, ebx
            mov dword ptr [esp + 0x10], ebx
            jle L004500fd
            mov ebp, offset gDrone_forms+0x6c
    L0044fffa:
            mov ecx, dword ptr [ebp]
            cmp ecx, ebx
            je L004500e6
            fld dword ptr [ebp - 0x44]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x40
            jne L00450025
            cmp ecx, 0xa
            jle L00450021
            mov eax, 0xa
            jmp L00450027
    L00450021:
            mov eax, ecx
            jmp L00450027
    L00450025:
            xor eax, eax
    L00450027:
            cmp eax, ebx
            mov dword ptr [ebp + 0x10], eax
            je L004500e6
            push 0xbc
            push 4
            push eax
            call BrMemCalloc
            add esp, 0xc
            mov dword ptr [ebp + 0x18], eax
            mov edx, dword ptr [ebp + 0x10]
            push 0xbc
            push 1
            push edx
            call BrMemCalloc
            mov dword ptr [ebp + 0x14], eax
            mov eax, dword ptr [ebp + 0x10]
            add esp, 0xc
            test eax, eax
            jle L004500de
    L00450062:
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [gDroneStorage+0x2c]
            xor edx, edx
            push 0
            mov esi, dword ptr [ecx + eax*4]
            mov dx, word ptr [esi + 0x10]
            mov eax, dword ptr [esi + 4]
            push edx
            push eax
            call BrModelAllocate
            mov ecx, dword ptr [ebp + 0x18]
            add esp, 0xc
            mov dword ptr [ecx + ebx*4], eax
            mov edx, dword ptr [ebp + 0x18]
            mov eax, dword ptr [edx + ebx*4]
            or byte ptr [eax + 0x20], 0x80
            mov eax, dword ptr [ebp + 0x18]
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [eax + ebx*4]
            mov dword ptr [eax + 0xc], ecx
            mov dx, word ptr [esi + 0x12]
            xor ecx, ecx
            mov edi, dword ptr [eax + 8]
            mov cx, word ptr [eax + 0x10]
            mov word ptr [eax + 0x12], dx
            mov esi, dword ptr [esi + 8]
            lea ecx, [ecx + ecx*4]
            shl ecx, 3
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [ebp + 0x18]
            mov edx, dword ptr [ecx + ebx*4]
            push edx
            call BrModelAdd
            mov eax, dword ptr [ebp + 0x10]
            add esp, 4
            inc ebx
            cmp ebx, eax
            jl L00450062
    L004500de:
            mov edx, dword ptr [gCount_drone_forms]
            xor ebx, ebx
    L004500e6:
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0x88
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L0044fffa
    L004500fd:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30c
            ret
    L00450108:
            push offset gMatchFloat_00594e2c
            call DoNotDprintf
            mov eax, dword ptr [ebx + 4]
            add esp, 4
            push eax
            push offset gMatchFloat_00594df4
            call DoNotDprintf
            lea esi, [ebx + 0x118]
            add esp, 8
            mov edx, edi
            mov ecx, esi
            call ReadMechanicsShapes
            cmp dword ptr [esi], 0
            je L0044ffa3
            mov byte ptr [ebx + 0x46], 1
            jmp L0044ffa3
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
