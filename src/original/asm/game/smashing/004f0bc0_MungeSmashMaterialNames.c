/* Original assembly of MungeSmashMaterialNames. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f0bc0
void C2_NAKED C2_HOOK_FASTCALL MungeSmashMaterialNames(void) {
    __asm {
            mov eax, dword ptr [gCount_track_smashable_environment_specs]
            sub esp, 0x88
            push ebx
            xor ebx, ebx
            test eax, eax
            jle L004f0d45
            mov eax, dword ptr [gTrack_smashable_environment_specs]
            push edi
            add eax, 4
            push esi
            push ebp
            mov dword ptr [esp + 0x14], eax
    L004f0be5:
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jne L004f0d26
            mov ebp, dword ptr [eax]
            or ecx, 0xffffffff
            xor eax, eax
            lea esi, [esp + 0x18]
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [esp + 0x10], esi
            mov edi, edx
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov esi, ecx
            cmp esi, 4
            jge L004f0c4f
            push edx
            lea ecx, [esp + 0x1c]
            push 0x6600c4
            push ecx
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x18]
            call PDFatalError
    L004f0c4f:
            lea edx, [esp + esi + 0x14]
            or ecx, 0xffffffff
            mov edi, edx
            xor eax, eax
            repne scasb
            not ecx
            lea esi, [esp + 0x58]
            sub edi, ecx
            mov eax, ecx
            mov dword ptr [esp + 0x10], esi
            mov esi, edi
            mov edi, dword ptr [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            push 0x6600b8
            and ecx, 3
            push edx
            rep movsb
            call sprintf
            add esp, 8
            lea ecx, [esp + 0x1d]
            push 0x7c
            push 0x6600b4
            push ecx
            call sprintf
            mov dl, bl
            add esp, 0xc
            lea edi, [esp + 0x58]
            or ecx, 0xffffffff
            xor eax, eax
            inc dl
            repne scasb
            not ecx
            mov byte ptr [esp + 0x1e], dl
            sub edi, ecx
            lea edx, [esp + 0x18]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov edx, dword ptr [ebp + 4]
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            mov byte ptr [esp + 0x23], al
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xc
            jae L004f0d05
            push edx
            call BrResFree
            add esp, 4
            lea eax, [esp + 0x18]
            push eax
            push ebp
            call BrResStrDup
            add esp, 8
            mov dword ptr [ebp + 4], eax
            jmp L004f0d26
    L004f0d05:
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
    L004f0d26:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCount_track_smashable_environment_specs]
            inc ebx
            add eax, 0x2e0
            cmp ebx, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004f0be5
            pop ebp
            pop esi
            pop edi
    L004f0d45:
            pop ebx
            add esp, 0x88
            ret
            nop
            nop
            nop
    }
}
