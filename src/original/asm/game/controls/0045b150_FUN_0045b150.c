/* Original assembly of FUN_0045b150. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045b150
void C2_NAKED C2_HOOK_FASTCALL FUN_0045b150(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e4]
            test eax, eax
            je L0045b34c
            push edi
            push esi
            call PDGetTotalTime
            mov ecx, 0x42
            mov esi, eax
            call PDKeyDown
            test eax, eax
            je L0045b1c4
            mov eax, offset gHeadup_text_buffer_0079d880
            test eax, eax
            je L0045b1b1
            mov ecx, dword ptr [gHeadup_text_buffer_0079d880+0x18]
            test ecx, ecx
            je L0045b1b1
            mov eax, dword ptr [gHeadup_text_buffer_0079d880]
            cmp ecx, eax
            je L0045b1b1
            mov ecx, dword ptr [gHeadup_text_buffer_0079d880+0xc]
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], eax
            dec ecx
            test ecx, ecx
            mov dword ptr [gHeadup_text_buffer_0079d880+0xc], ecx
            jle L0045b1b1
    L0045b1a6:
            mov eax, dword ptr [eax + 0x38]
            dec ecx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], eax
            jne L0045b1a6
    L0045b1b1:
            xor cl, cl
            cmp cl, 0x64
            jae L0045b1c4
    L0045b1b8:
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x64
            jb L0045b1b8
    L0045b1c4:
            mov ecx, 0x43
            call PDKeyDown
            test eax, eax
            je L0045b20d
            mov edx, offset gHeadup_text_buffer_0079d880
            test edx, edx
            je L0045b1fb
            mov eax, dword ptr [gHeadup_text_buffer_0079d880+0x18]
            test eax, eax
            je L0045b1fb
            mov eax, dword ptr [eax + 0x38]
            test eax, eax
            je L0045b1fb
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], eax
            mov eax, dword ptr [gHeadup_text_buffer_0079d880+0xc]
            inc eax
            mov dword ptr [gHeadup_text_buffer_0079d880+0xc], eax
    L0045b1fb:
            xor al, al
            cmp al, 0x64
            jae L0045b20d
    L0045b201:
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x64
            jb L0045b201
    L0045b20d:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            je L0045b28a
            mov ecx, dword ptr [gHeadup_text_buffer_0079d880+0x10]
            lea eax, [ecx - 1]
            test eax, eax
            jle L0045b26e
            mov esi, dword ptr [gHeadup_text_buffer_0079d880]
            mov edx, dword ptr [gHeadup_text_buffer_0079d880+0xc]
            mov edi, eax
            mov eax, dword ptr [gHeadup_text_buffer_0079d880+0x18]
    L0045b23b:
            mov ecx, offset gHeadup_text_buffer_0079d880
            test ecx, ecx
            je L0045b26b
            test eax, eax
            je L0045b26b
            cmp eax, esi
            je L0045b26b
            dec edx
            mov eax, esi
            test edx, edx
            mov dword ptr [gHeadup_text_buffer_0079d880+0xc], edx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], eax
            jle L0045b26b
            mov ecx, edx
    L0045b260:
            mov eax, dword ptr [eax + 0x38]
            dec ecx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], eax
            jne L0045b260
    L0045b26b:
            dec edi
            jne L0045b23b
    L0045b26e:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            je L0045b28a
    L0045b27c:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            jne L0045b27c
    L0045b28a:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            je L0045b2f3
            mov edx, dword ptr [gHeadup_text_buffer_0079d880+0x10]
            lea eax, [edx - 1]
            test eax, eax
            jle L0045b2d7
            mov ecx, dword ptr [gHeadup_text_buffer_0079d880+0x18]
            mov edx, eax
    L0045b2ad:
            mov eax, offset gHeadup_text_buffer_0079d880
            test eax, eax
            je L0045b2d4
            test ecx, ecx
            je L0045b2d4
            mov eax, dword ptr [ecx + 0x38]
            test eax, eax
            je L0045b2d4
            mov ecx, eax
            mov eax, dword ptr [gHeadup_text_buffer_0079d880+0xc]
            inc eax
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], ecx
            mov dword ptr [gHeadup_text_buffer_0079d880+0xc], eax
    L0045b2d4:
            dec edx
            jne L0045b2ad
    L0045b2d7:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            je L0045b2f3
    L0045b2e5:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            jne L0045b2e5
    L0045b2f3:
            mov ecx, offset gHeadup_text_buffer_0079d880
            call AdjustHeadupTextBuffer
            mov edi, dword ptr [gHeadup_text_buffer_0079d880+0x4]
            mov esi, offset gRace_head_ups
    L0045b308:
            test edi, edi
            je L0045b333
            cmp edi, dword ptr [gHeadup_text_buffer_0079d880+0x18]
            jne L0045b319
            or edx, 0xffffffff
            jmp L0045b31e
    L0045b319:
            mov edx, 0xfffffffe
    L0045b31e:
            mov ecx, dword ptr [esi]
            call ChangeHeadupFont
            mov ecx, dword ptr [esi]
            mov edx, edi
            call ChangeHeadupText
            mov edi, dword ptr [edi + 0x38]
            jmp L0045b33f
    L0045b333:
            mov ecx, dword ptr [esi]
            mov edx, 0x676920
            call ChangeHeadupText
    L0045b33f:
            add esi, 4
            cmp esi, offset gMatchData_0074d098
            jl L0045b308
            pop esi
            pop edi
    L0045b34c:
            ret
            nop
            nop
            nop
            mov eax, dword ptr [edx*4 + gKey_mapping]
            mov dword ptr [ecx + eax*4], 1
            ret
            nop
    }
}
