/* Original assembly of LollipopizeActor. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e4650
void C2_NAKED C2_HOOK_FASTCALL LollipopizeActor(br_actor* pSubject_actor, br_matrix34* ref_to_world, tLollipop_mode pWhich_axis) {
    __asm {
            sub esp, 0x84
            mov eax, dword ptr [gNon_track_actor]
            push esi
            push edi
            mov edi, ecx
            push eax
            lea ecx, [esp + 0x60]
            push edi
            mov esi, edx
            push ecx
            call BrActorToActorMatrix34
            fld dword ptr [esi + 0x24]
            fsub dword ptr [esp + 0x8c]
            add esp, 0xc
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [esp + 0x84]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [esp + 0x88]
            mov esi, dword ptr [esp + 0x90]
            mov eax, esi
            sub eax, 0
            fstp dword ptr [esp + 0x1c]
            je L004e46ce
            dec eax
            je L004e46be
            dec eax
            jne L004e46e4
            push 0x3f800000
            push 0
            lea edx, [esp + 0x10]
            push 0
            push edx
            jmp L004e46dc
    L004e46be:
            push 0
            push 0x3f800000
            lea eax, [esp + 0x10]
            push 0
            push eax
            jmp L004e46dc
    L004e46ce:
            push 0
            push 0
            lea ecx, [esp + 0x10]
            push 0x3f800000
            push ecx
    L004e46dc:
            call BrVector3SetFloat
            add esp, 0x10
    L004e46e4:
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0xc]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 8]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld st(1)
            fmul st(0), st(2)
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fsubp st(1), st(0)
            fld st(0)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(5), st(0)
            faddp st(4), st(0)
            fxch st(3)
            fsqrt
            fcom dword ptr [gConst_kangeroo_force_factor+0xd0]
            fnstsw ax
            test ah, 0x41
            jne L004e4775
            fdivr qword ptr [gConst_kangeroo_force_factor+0xd8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            fstp st(0)
            jmp L004e4793
    L004e4775:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gConst_kangeroo_force_factor+0xe0]
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L004e4793:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fld st(2)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fld st(5)
            fxch st(5)
            fmul dword ptr [esp + 0xc]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            mov eax, esi
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fsubp st(2), st(0)
            sub eax, 0
            fsubp st(2), st(0)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            je L004e4883
            dec eax
            je L004e483d
            dec eax
            jne L004e48e1
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x38], edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x44], eax
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x30], ecx
            mov ecx, dword ptr [esp + 8]
            mov dword ptr [esp + 0x3c], edx
            mov edx, dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x34], ecx
            fstp dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x40], edx
            mov dword ptr [esp + 0x4c], eax
            jmp L004e48c7
    L004e483d:
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 8]
            mov dword ptr [esp + 0x38], ecx
            mov ecx, dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x44], edx
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x3c], ecx
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x48], edx
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x34], eax
            fstp dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x4c], edx
            jmp L004e48c7
    L004e4883:
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x38], ecx
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x44], edx
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x3c], eax
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x48], ecx
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x34], edx
            fstp dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x4c], ecx
    L004e48c7:
            mov dword ptr [esp + 0x50], 0
            mov dword ptr [esp + 0x54], 0
            mov dword ptr [esp + 0x58], 0
            jmp L004e48e3
    L004e48e1:
            fstp st(0)
    L004e48e3:
            lea edx, [esp + 0x2c]
            add edi, 0x2c
            push edx
            push edi
            call BrMatrix34Pre
            add esp, 8
            pop edi
            pop esi
            add esp, 0x84
            ret 4
            nop
    }
}
