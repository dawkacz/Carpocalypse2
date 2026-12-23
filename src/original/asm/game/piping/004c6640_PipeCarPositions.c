/* Original assembly of PipeCarPositions. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c6640
void C2_NAKED C2_HOOK_FASTCALL PipeCarPositions(void) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            push edi
            mov ecx, 5
            call ARStartPipingSession
            xor esi, esi
            mov dword ptr [esp + 0x10], esi
    L004c6657:
            test esi, esi
            jne L004c6662
            mov ebp, 1
            jmp L004c666b
    L004c6662:
            mov ecx, esi
            call GetCarCount
            mov ebp, eax
    L004c666b:
            xor edi, edi
            test ebp, ebp
            jle L004c6726
            mov ebx, esi
            shl ebx, 8
    L004c667a:
            test esi, esi
            jne L004c6685
            mov esi, offset gProgram_state+0xac
            jmp L004c6690
    L004c6685:
            mov edx, edi
            mov ecx, esi
            call GetCarSpec
            mov esi, eax
    L004c6690:
            mov eax, dword ptr [esi + 0x18cc]
            fld dword ptr [esi + 0x1340]
            push eax
            push 0x40
            push 4
            call _ftol
            mov ecx, eax
            mov eax, 0x66666667
            imul ecx
            fld dword ptr [esi + 0x4a4]
            mov eax, dword ptr [esi + 0x135c]
            sar edx, 2
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, dword ptr [esi + 0x64]
            and edx, 0x7ff
            inc eax
            shl eax, 0xc
            add edx, eax
            neg ecx
            sbb ecx, ecx
            and ecx, 0x800
            add edx, ecx
            fmul qword ptr [gDouble_0058a908]
            push edx
            push 0x3e
            push 2
            call _ftol
            mov edx, dword ptr [esi + 8]
            push eax
            mov eax, dword ptr [esi + 0x10]
            push 0x3c
            add edx, 0x68
            push 2
            push edx
            push 0x30
            add eax, 0x2c
            push 0xc
            push eax
            push 0
            push 0x30
            push 5
            push ebx
            push 5
            call ARAddVariedDataToSession
            mov esi, dword ptr [esp + 0x58]
            add esp, 0x48
            inc edi
            inc ebx
            cmp edi, ebp
            jl L004c667a
    L004c6726:
            inc esi
            cmp esi, 4
            mov dword ptr [esp + 0x10], esi
            jle L004c6657
            call AREndPipingSession
            xor esi, esi
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x10], esi
            test esi, esi
    L004c6749:
            jne L004c6755
            mov dword ptr [esp + 0x14], 1
            jmp L004c6760
    L004c6755:
            mov ecx, esi
            call GetCarCount
            mov dword ptr [esp + 0x14], eax
    L004c6760:
            mov eax, dword ptr [esp + 0x14]
            xor ebp, ebp
            test eax, eax
            jle L004c681f
    L004c676e:
            test esi, esi
            jne L004c6779
            mov eax, offset gProgram_state+0xac
            jmp L004c6782
    L004c6779:
            mov edx, ebp
            mov ecx, esi
            call GetCarSpec
    L004c6782:
            mov ecx, dword ptr [eax + 0x1d0]
            test ecx, ecx
            je L004c6812
            xor edi, edi
            xor ecx, ecx
            lea esi, [eax + 0x4e0]
    L004c679a:
            mov bl, byte ptr [esi]
            add esi, 0x2c
            mov dl, bl
            sub dl, byte ptr [ecx + eax + 0x6e8]
            mov byte ptr [ecx + eax + 0x6e8], bl
            mov byte ptr [esp + ecx + 0x1c], dl
            movsx edx, dl
            or edi, edx
            inc ecx
            cmp ecx, 0xc
            jl L004c679a
            test edi, edi
            je L004c680e
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            jne L004c67dc
            mov ecx, 7
            call ARStartPipingSession
            mov dword ptr [esp + 0x18], 1
    L004c67dc:
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x30], edx
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x28], eax
            lea eax, [esp + 0x28]
            mov dword ptr [esp + 0x2c], ecx
            shl edx, 8
            push 0xc
            push eax
            add edx, ebp
            mov ecx, 7
            call ARAddDataToSession
    L004c680e:
            mov esi, dword ptr [esp + 0x10]
    L004c6812:
            mov eax, dword ptr [esp + 0x14]
            inc ebp
            cmp ebp, eax
            jl L004c676e
    L004c681f:
            inc esi
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            jle L004c6749
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L004c6839
            call AREndPipingSession
    L004c6839:
            mov ecx, 0xe
            call ARStartPipingSession
            xor ebx, ebx
    L004c6845:
            test ebx, ebx
            jne L004c6850
            mov edi, 1
            jmp L004c6859
    L004c6850:
            mov ecx, ebx
            call GetCarCount
            mov edi, eax
    L004c6859:
            xor esi, esi
            test edi, edi
            jle L004c6887
    L004c685f:
            test ebx, ebx
            jne L004c686a
            mov eax, offset gProgram_state+0xac
            jmp L004c6873
    L004c686a:
            mov edx, esi
            mov ecx, ebx
            call GetCarSpec
    L004c6873:
            mov ecx, dword ptr [eax + 8]
            push 0
            mov edx, offset PipeObjectPosition
            call PhysicsObjectRecurseChildren
            inc esi
            cmp esi, edi
            jl L004c685f
    L004c6887:
            inc ebx
            cmp ebx, 4
            jle L004c6845
            call AREndPipingSession
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
