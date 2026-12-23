/* Original assembly of InitDepthEffects. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00445620
void C2_NAKED C2_HOOK_FASTCALL InitDepthEffects(void) {
    __asm {
            sub esp, 0xc
            mov edx, offset gDepth_shade_table
            mov ecx, offset gMatchString_0059125c
            push ebx
            push ebp
            push esi
            push edi
            push offset gDepth_shade_table_power
            call LoadDepthTable
            mov edx, offset gFog_shade_table
            mov ecx, offset gMatchString_00591254
            push offset gFog_shade_table_power
            call LoadDepthTable
            mov edx, offset gAcid_shade_table
            mov ecx, offset gMatchString_00591248
            push offset gAcid_shade_table_power
            call LoadDepthTable
            mov edx, offset gWater_shade_table
            mov ecx, offset gMatchString_0059123c
            push offset gWater_shade_table_power
            call LoadDepthTable
            call GenerateSmokeShades
            push offset gMatchString_00591230
            call BrMaterialFind
            add esp, 4
            mov dword ptr [gHorizon_material], eax
            test eax, eax
            jne L004456a1
            push 0x59
            call FatalError
            mov eax, dword ptr [gHorizon_material]
            add esp, 4
    L004456a1:
            mov ecx, dword ptr [gScreen]
            cmp byte ptr [ecx + 0x2c], 3
            jne L00445727
            mov ecx, dword ptr [gNo_fog]
            test ecx, ecx
            jne L00445727
            push 0
            push 0
            push 0x100
            push 0x100
            push 3
            call BrPixelmapAllocate
            mov edx, dword ptr [gHorizon_material]
            add esp, 0x14
            mov dword ptr [edx + 0x4c], eax
            mov eax, dword ptr [gHorizon_material]
            mov ecx, dword ptr [eax + 0x4c]
            push ecx
            call BrTableAdd
            add esp, 4
            xor ecx, ecx
    L004456eb:
            xor eax, eax
    L004456ed:
            mov edx, dword ptr [gHorizon_material]
            mov edx, dword ptr [edx + 0x4c]
            mov edx, dword ptr [edx + 8]
            add edx, eax
            mov byte ptr [edx + ecx], al
            inc eax
            cmp eax, 0x100
            jl L004456ed
            add ecx, 0x100
            cmp ecx, 0x10000
            jl L004456eb
            mov eax, dword ptr [gHorizon_material]
            mov ecx, dword ptr [eax + 0x20]
            or ecx, 0x20
            mov dword ptr [eax + 0x20], ecx
            mov eax, dword ptr [gHorizon_material]
    L00445727:
            mov ebp, dword ptr [eax + 0x20]
            push 0x7e
            or ebp, 0x20000
            push 0x58
            push 0
            mov dword ptr [eax + 0x20], ebp
            call BrModelAllocate
            or byte ptr [eax + 0x20], 2
            add esp, 0xc
            mov byte ptr [esp + 0x13], 0
            xor edi, edi
    L0044574c:
            movzx dx, byte ptr [esp + 0x13]
            xor bl, bl
            lea ecx, [edx*4]
            lea edx, [edx*4 + 4]
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x18], edx
            mov ecx, edi
    L0044576c:
            mov edx, dword ptr [esp + 0x14]
            mov edi, dword ptr [eax + 0xc]
            movzx si, bl
            add edx, esi
            mov word ptr [ecx + edi], dx
            mov ebp, dword ptr [eax + 0xc]
            lea edi, [edx + 1]
            mov word ptr [ecx + ebp + 2], di
            mov ebp, dword ptr [eax + 0xc]
            lea edi, [edx + 5]
            mov word ptr [ecx + ebp + 4], di
            mov ebp, dword ptr [eax + 0xc]
            mov word ptr [ecx + ebp + 0x28], dx
            mov edx, dword ptr [eax + 0xc]
            mov word ptr [ecx + edx + 0x2a], di
            mov edx, dword ptr [esp + 0x18]
            add edx, esi
            mov esi, dword ptr [eax + 0xc]
            mov word ptr [ecx + esi + 0x2c], dx
            mov esi, dword ptr [eax + 0xc]
            mov edx, 1
            mov word ptr [ecx + esi + 6], dx
            mov esi, dword ptr [eax + 0xc]
            mov word ptr [ecx + esi + 0x2e], dx
            mov edx, dword ptr [eax + 0xc]
            xor esi, esi
            inc bl
            mov dword ptr [ecx + edx + 8], esi
            mov edx, dword ptr [eax + 0xc]
            mov dword ptr [ecx + edx + 0x30], esi
            add ecx, 0x50
            cmp bl, 3
            jb L0044576c
            mov dl, byte ptr [esp + 0x13]
            mov edi, ecx
            inc dl
            cmp dl, 0x15
            mov byte ptr [esp + 0x13], dl
            jb L0044574c
            push eax
            mov dword ptr [gForward_sky_model], eax
            call BrModelAdd
            add esp, 4
            push esi
            push 1
            call BrActorAllocate
            mov ecx, dword ptr [gForward_sky_model]
            mov dword ptr [gForward_sky_actor], eax
            mov dword ptr [eax + 0x18], ecx
            mov edx, dword ptr [gForward_sky_actor]
            mov eax, dword ptr [gHorizon_material]
            add esp, 8
            mov dword ptr [edx + 0x1c], eax
            mov ecx, dword ptr [gForward_sky_actor]
            mov byte ptr [ecx + 0x20], 1
            mov edx, dword ptr [gForward_sky_actor]
            mov eax, dword ptr [gUniverse_actor]
            push edx
            push eax
            call BrActorAdd
            add esp, 8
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
            nop
            nop
            nop
            nop
    }
}
