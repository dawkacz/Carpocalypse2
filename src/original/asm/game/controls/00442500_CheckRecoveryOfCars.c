/* Original assembly of CheckRecoveryOfCars. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00442500
void C2_NAKED C2_HOOK_FASTCALL CheckRecoveryOfCars(tU32 pEndFrameTime) {
    __asm {
            sub esp, 0x128
            push ebx
            push ebp
            mov ebp, ecx
            xor ebx, ebx
            mov ecx, dword ptr [gProgram_state+0x194c]
            push esi
            cmp ecx, ebx
            push edi
            je L004425c1
            cmp dword ptr [gProgram_state+0x280], ebx
            jne L004425bb
            sub ecx, ebp
            mov eax, 0x10624dd3
            add ecx, 0x3e8
            mul ecx
            mov esi, edx
            mov ecx, 0x63
            shr esi, 6
            cmp esi, 1
            jg L0044254b
            mov ecx, 0x62
    L0044254b:
            call GetMiscString
            mov ecx, 0x61
            push eax
            push esi
            call GetMiscString
            push eax
            lea eax, [esp + 0x44]
            push 0x591010
            push eax
            call sprintf
            mov eax, dword ptr [gToo_late]
            add esp, 0x14
            cmp eax, ebx
            jne L00442599
            cmp dword ptr [gCancel_recover], ebx
            je L00442599
            lea ecx, [esp + 0x38]
            push ebx
            push ecx
            push -4
            push 0x7d0
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot2
    L00442599:
            cmp dword ptr [gProgram_state+0x194c], ebp
            ja L004425c1
            cmp dword ptr [gNet_mode], ebx
            je L004425b1
            cmp dword ptr [gPalette_fade_time], ebx
            jne L004425bb
    L004425b1:
            mov dword ptr [gRecover_car], 1
    L004425bb:
            mov dword ptr [gProgram_state+0x194c], ebx
    L004425c1:
            cmp dword ptr [gNet_mode], ebx
            je L00442742
            mov eax, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            cmp eax, ebx
            mov dword ptr [esp + 0x10], ecx
            jle L00442742
            mov edi, offset gNet_players+0xc8
    L004425e5:
            cmp ecx, dword ptr [gThis_net_player_index]
            je L0044272a
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edx + 0x18a0]
            cmp eax, ebx
            je L0044272a
            cmp eax, ebp
            ja L0044272a
            mov dword ptr [edi - 0x80], 8
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 8]
            mov byte ptr [ecx + 0x261], 0xff
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x268], ebp
            mov esi, dword ptr [edi]
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x49c], ebx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x14]
            mov dword ptr [esp + 0x14], edx
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0x18], ecx
            mov edx, dword ptr [eax + 0x1c]
            mov dword ptr [esp + 0x1c], edx
            lea ecx, [esp + 0x14]
            fld dword ptr [eax + 0x68]
            fmul qword ptr [gMatchDouble_00589c60]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x6c]
            fmul qword ptr [gMatchDouble_00589c60]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x70]
            fmul qword ptr [gMatchDouble_00589c60]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x44]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [eax + 0x44]
            mov eax, dword ptr [esi + 0x10]
            lea edx, [esp + 0x2c]
            add eax, 0x2c
            fmul qword ptr [gMatchDouble_00589c68]
            push eax
            push ecx
            push edx
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x28]
            call BrMatrix34ApplyP
            add esp, 0xc
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x2c]
            push 7
            push 0x3f800000
            push 0x3f800000
            call CreatePuffOfSmoke
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x2c]
            fld dword ptr [eax + 0x44]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [eax + 0x44]
            mov eax, dword ptr [esi + 0x10]
            add eax, 0x2c
            fmul qword ptr [gMatchDouble_00589c70]
            push eax
            push ecx
            push edx
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x28]
            call BrMatrix34ApplyP
            add esp, 0xc
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x2c]
            push 7
            push 0x3f800000
            push 0x3f800000
            call CreatePuffOfSmoke
            mov eax, dword ptr [esi + 0x18d4]
            cmp byte ptr [eax + 0x4b8], bl
            je L00442717
            mov ecx, esi
            call WeldCar
    L00442717:
            mov ecx, esi
            call DisableCar
            mov ecx, dword ptr [edi]
            mov dword ptr [ecx + 0x18a0], ebx
            mov ecx, dword ptr [esp + 0x10]
    L0044272a:
            mov eax, dword ptr [gNumber_of_net_players]
            inc ecx
            add edi, 0xd4
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            jl L004425e5
    L00442742:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x128
            ret
            nop
            nop
            nop
    }
}
