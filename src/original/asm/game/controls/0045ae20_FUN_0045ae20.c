/* Original assembly of FUN_0045ae20. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045ae20
void C2_NAKED C2_HOOK_FASTCALL FUN_0045ae20(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e4]
            test eax, eax
            je L0045b092
            push edi
            push esi
            call PDGetTotalTime
            mov ecx, 0x42
            mov esi, eax
            call PDKeyDown
            test eax, eax
            je L0045ae94
            mov eax, offset gHeadup_text_buffer_0079d860
            test eax, eax
            je L0045ae81
            mov ecx, dword ptr [gHeadup_text_buffer_0079d860+0x18]
            test ecx, ecx
            je L0045ae81
            mov eax, dword ptr [gHeadup_text_buffer_0079d860]
            cmp ecx, eax
            je L0045ae81
            mov ecx, dword ptr [gHeadup_text_buffer_0079d860+0xc]
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], eax
            dec ecx
            test ecx, ecx
            mov dword ptr [gHeadup_text_buffer_0079d860+0xc], ecx
            jle L0045ae81
    L0045ae76:
            mov eax, dword ptr [eax + 0x38]
            dec ecx
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], eax
            jne L0045ae76
    L0045ae81:
            xor cl, cl
            cmp cl, 0x64
            jae L0045ae94
    L0045ae88:
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x64
            jb L0045ae88
    L0045ae94:
            mov ecx, 0x43
            call PDKeyDown
            test eax, eax
            je L0045aedd
            mov edx, offset gHeadup_text_buffer_0079d860
            test edx, edx
            je L0045aecb
            mov eax, dword ptr [gHeadup_text_buffer_0079d860+0x18]
            test eax, eax
            je L0045aecb
            mov eax, dword ptr [eax + 0x38]
            test eax, eax
            je L0045aecb
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], eax
            mov eax, dword ptr [gHeadup_text_buffer_0079d860+0xc]
            inc eax
            mov dword ptr [gHeadup_text_buffer_0079d860+0xc], eax
    L0045aecb:
            xor al, al
            cmp al, 0x64
            jae L0045aedd
    L0045aed1:
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x64
            jb L0045aed1
    L0045aedd:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            je L0045af5a
            mov ecx, dword ptr [gHeadup_text_buffer_0079d860+0x10]
            lea eax, [ecx - 1]
            test eax, eax
            jle L0045af3e
            mov esi, dword ptr [gHeadup_text_buffer_0079d860]
            mov edx, dword ptr [gHeadup_text_buffer_0079d860+0xc]
            mov edi, eax
            mov eax, dword ptr [gHeadup_text_buffer_0079d860+0x18]
    L0045af0b:
            mov ecx, offset gHeadup_text_buffer_0079d860
            test ecx, ecx
            je L0045af3b
            test eax, eax
            je L0045af3b
            cmp eax, esi
            je L0045af3b
            dec edx
            mov eax, esi
            test edx, edx
            mov dword ptr [gHeadup_text_buffer_0079d860+0xc], edx
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], eax
            jle L0045af3b
            mov ecx, edx
    L0045af30:
            mov eax, dword ptr [eax + 0x38]
            dec ecx
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], eax
            jne L0045af30
    L0045af3b:
            dec edi
            jne L0045af0b
    L0045af3e:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            je L0045af5a
    L0045af4c:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            jne L0045af4c
    L0045af5a:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            je L0045afc3
            mov edx, dword ptr [gHeadup_text_buffer_0079d860+0x10]
            lea eax, [edx - 1]
            test eax, eax
            jle L0045afa7
            mov ecx, dword ptr [gHeadup_text_buffer_0079d860+0x18]
            mov edx, eax
    L0045af7d:
            mov eax, offset gHeadup_text_buffer_0079d860
            test eax, eax
            je L0045afa4
            test ecx, ecx
            je L0045afa4
            mov eax, dword ptr [ecx + 0x38]
            test eax, eax
            je L0045afa4
            mov ecx, eax
            mov eax, dword ptr [gHeadup_text_buffer_0079d860+0xc]
            inc eax
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], ecx
            mov dword ptr [gHeadup_text_buffer_0079d860+0xc], eax
    L0045afa4:
            dec edx
            jne L0045af7d
    L0045afa7:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            je L0045afc3
    L0045afb5:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            jne L0045afb5
    L0045afc3:
            mov ecx, 0x40
            call PDKeyDown
            test eax, eax
            je L0045b00a
            mov eax, dword ptr [gHeadup_text_buffer_0079d860+0x18]
            xor edx, edx
            xor ecx, ecx
            mov dword ptr [gSelected_actor_name], eax
            call DropActor
            mov ecx, 0x40
            mov dword ptr [gSelected_actor_name], 0
            call PDKeyDown
            test eax, eax
            je L0045b00a
    L0045affc:
            mov ecx, 0x40
            call PDKeyDown
            test eax, eax
            jne L0045affc
    L0045b00a:
            mov ecx, 0x41
            call PDKeyDown
            test eax, eax
            je L0045b039
            call MurderLastActor
            mov ecx, 0x41
            call PDKeyDown
            test eax, eax
            je L0045b039
    L0045b02b:
            mov ecx, 0x41
            call PDKeyDown
            test eax, eax
            jne L0045b02b
    L0045b039:
            mov ecx, offset gHeadup_text_buffer_0079d860
            call AdjustHeadupTextBuffer
            mov edi, dword ptr [gHeadup_text_buffer_0079d860+0x4]
            mov esi, offset gRace_head_ups
    L0045b04e:
            test edi, edi
            je L0045b079
            cmp edi, dword ptr [gHeadup_text_buffer_0079d860+0x18]
            jne L0045b05f
            or edx, 0xffffffff
            jmp L0045b064
    L0045b05f:
            mov edx, 0xfffffffe
    L0045b064:
            mov ecx, dword ptr [esi]
            call ChangeHeadupFont
            mov ecx, dword ptr [esi]
            mov edx, edi
            call ChangeHeadupText
            mov edi, dword ptr [edi + 0x38]
            jmp L0045b085
    L0045b079:
            mov ecx, dword ptr [esi]
            mov edx, 0x676920
            call ChangeHeadupText
    L0045b085:
            add esi, 4
            cmp esi, offset gMatchData_0074d098
            jl L0045b04e
            pop esi
            pop edi
    L0045b092:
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
    }
}
