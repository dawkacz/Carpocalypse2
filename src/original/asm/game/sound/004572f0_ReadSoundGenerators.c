/* Original assembly of ReadSoundGenerators. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004572f0
void C2_NAKED C2_HOOK_FASTCALL ReadSoundGenerators(tTrack_spec* pTrack_spec, FILE* pF) {
    __asm {
            sub esp, 0x34
            push ebx
            push esi
            mov esi, edx
            push edi
            mov ecx, esi
            call GetAnInt
            test eax, eax
            mov dword ptr [gProgram_state+0x1c04], eax
            je L00457449
            mov ecx, eax
            push 0xc8
            shl ecx, 5
            sub ecx, eax
            shl ecx, 2
            push ecx
            call BrMemAllocate
            mov dword ptr [gProgram_state+0x1c08], eax
            mov edi, eax
            mov eax, dword ptr [gProgram_state+0x1c04]
            add esp, 8
            xor ebx, ebx
            test eax, eax
            jle L00457449
    L0045733a:
            push 3
            mov edx, offset gSound_generator_type_names
            mov ecx, esi
            call GetALineAndInterpretCommand
            mov dword ptr [edi], eax
            sub eax, 0
            je L004573c8
            dec eax
            je L00457388
            dec eax
            jne L00457415
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x10]
            push edx
            push eax
            lea edx, [esp + 0x14]
            mov ecx, esi
            call GetThreeFloats
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [edi + 0x70], ecx
            mov dword ptr [edi + 0x74], edx
            mov dword ptr [edi + 0x78], eax
            jmp L00457415
    L00457388:
            lea edx, [esp + 0x20]
            mov ecx, esi
            call GetAString
            lea ecx, [esp + 0x18]
            push ebx
            push 0x29
            push offset gMatchString_00595ea0
            push ecx
            call sprintf
            add esp, 0x10
            lea edx, [esp + 0x20]
            push edx
            call BrModelFind
            add esp, 4
            test eax, eax
            je L00457408
            mov eax, dword ptr [eax + 4]
            test eax, eax
            je L00457408
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [eax], ecx
            jmp L00457415
    L004573c8:
            lea edx, [esp + 0x20]
            mov ecx, esi
            call GetAString
            lea edx, [esp + 0x1c]
            push ebx
            push 0x29
            push offset gMatchString_00595ea0
            push edx
            call sprintf
            add esp, 0x10
            lea eax, [esp + 0x20]
            push eax
            call BrModelFind
            add esp, 4
            test eax, eax
            je L00457408
            mov eax, dword ptr [eax + 4]
            test eax, eax
            je L00457408
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [eax], ecx
            jmp L00457415
    L00457408:
            push 0x84
            call FatalError
            add esp, 4
    L00457415:
            lea edx, [edi + 4]
            mov ecx, esi
            call ReadSoundSpec
            cmp dword ptr [edi], 0
            jne L00457438
            lea edx, [edi + 0x28]
            mov ecx, esi
            call ReadSoundSpec
            lea edx, [edi + 0x4c]
            mov ecx, esi
            call ReadSoundSpec
    L00457438:
            mov eax, dword ptr [gProgram_state+0x1c04]
            inc ebx
            add edi, 0x7c
            cmp ebx, eax
            jl L0045733a
    L00457449:
            pop edi
            pop esi
            pop ebx
            add esp, 0x34
            ret
    }
}
