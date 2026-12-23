/* Original assembly of ReceivedNonCar. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00498c00
void C2_NAKED C2_HOOK_FASTCALL ReceivedNonCar(tNet_message_chunk_non_car* pContents) {
    __asm {
            sub esp, 8
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [gProgram_state+0x1bbc]
            push ebp
            mov eax, dword ptr [ebx + 4]
            push esi
            cmp eax, ecx
            push edi
            jae L00498e68
            mov ecx, dword ptr [gProgram_state+0x1bc0]
            mov esi, dword ptr [ecx + eax*4]
            test esi, esi
            je L00498e68
            mov ebp, dword ptr [esi + 0x5c]
            test ebp, ebp
            je L00498c47
            cmp dword ptr [ebp + 0xc], 4
            jne L00498c45
            xor edx, edx
            mov dx, word ptr [ebp + 0x80]
            cmp edx, eax
            je L00498c47
    L00498c45:
            xor ebp, ebp
    L00498c47:
            test byte ptr [ebx + 0x10], 1
            je L00498c56
            mov eax, dword ptr [esi + 0x14]
            mov byte ptr [eax + 3], 0x21
            jmp L00498c5d
    L00498c56:
            mov ecx, dword ptr [esi + 0x14]
            mov byte ptr [ecx + 3], 0x78
    L00498c5d:
            test ebp, ebp
            jne L00498dc0
            mov ecx, dword ptr [esi + 0x14]
            mov al, byte ptr [ecx + 1]
            cmp al, 0x30
            jl L00498d22
            cmp al, 0x39
            jg L00498d22
            movsx eax, al
            lea edx, [eax + eax*4]
            movsx eax, byte ptr [ecx + 2]
            lea eax, [eax + edx*2 - 0x210]
            mov al, byte ptr [eax + gNon_car_spec_indices]
            test al, al
            je L00498cae
            movsx eax, al
            mov edx, dword ptr [gProgram_state+0x5ec8]
            add eax, 0x27
            mov ecx, eax
            shl ecx, 6
            add ecx, eax
            lea ecx, [edx + ecx*4]
            jmp L00498cb0
    L00498cae:
            xor ecx, ecx
    L00498cb0:
            mov eax, dword ptr [gProgram_state+0xbc]
            test ecx, ecx
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x58]
            fxch st(2)
            fsub dword ptr [esi + 0x50]
            fxch st(1)
            fsub dword ptr [esi + 0x54]
            fxch st(2)
            fsub dword ptr [esi + 0x58]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            je L00498ce3
            test dword ptr [ecx + 0x100], 0x10000
            jne L00498d12
    L00498ce3:
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gNon_car_pull_actor_distance_squared]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            je L00498d22
            jmp L00498d18
    L00498d12:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00498d18:
            mov ecx, esi
            call DoPullActorFromWorld
            mov ebp, dword ptr [esi + 0x5c]
    L00498d22:
            test ebp, ebp
            jne L00498dc0
            lea edx, [esi + 0x2c]
            lea ecx, [ebx + 0x12]
            call GetSingleMatrixFromNetworkData
            mov eax, dword ptr [esi + 0x58]
            mov ecx, dword ptr [esi + 0x50]
            push offset gProgram_state+0x1ba0
            push eax
            push ecx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x20]
            call XZToColumnXZ
            mov ecx, dword ptr [gProgram_state+0x1bb8]
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            and edx, 0xff
            and eax, 0xff
            mov edx, dword ptr [ecx + edx*4]
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [eax + eax*2]
            mov eax, dword ptr [edx + eax*4]
            cmp eax, ecx
            je L00498e68
            test eax, eax
            je L00498e68
            push esi
            call BrActorRemove
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x14]
            and eax, 0xff
            and ecx, 0xff
            add esp, 4
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0x1bb8]
            push esi
            mov ecx, dword ptr [eax + ecx*4]
            mov edx, dword ptr [ecx + edx*4]
            push edx
            call BrActorAdd
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00498dc0:
            test byte ptr [ebx + 0x10], 4
            mov eax, dword ptr [ebp + 0x100]
            je L00498dd6
            test al, al
            jne L00498dde
            and al, 1
            or al, 1
            jmp L00498dd8
    L00498dd6:
            and al, 0
    L00498dd8:
            mov dword ptr [ebp + 0x100], eax
    L00498dde:
            test byte ptr [ebx + 0x10], 8
            mov eax, dword ptr [ebp + 0x100]
            je L00498df7
            test ah, 0xff
            jne L00498e00
            and ah, 1
            or ah, 1
            jmp L00498dfa
    L00498df7:
            and ah, 0
    L00498dfa:
            mov dword ptr [ebp + 0x100], eax
    L00498e00:
            test byte ptr [ebx + 0x10], 2
            je L00498e25
            mov edx, dword ptr [ebp + 8]
            push 2
            lea ecx, [ebx + 0x12]
            call SelectCrushNetwork
            mov eax, dword ptr [ebp + 8]
            mov byte ptr [eax + 0xec], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00498e25:
            lea esi, [ebx + 0x12]
            mov ecx, esi
            call GetNetworkDataSize
            mov edi, dword ptr [ebp + 8]
            mov ecx, eax
            mov edx, ecx
            add edi, 0x294
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [eax + 0x268], ecx
            mov edx, dword ptr [ebp + 8]
            mov byte ptr [edx + 0x261], 0x11
            mov eax, dword ptr [ebp + 8]
            mov byte ptr [eax + 0xec], 0
    L00498e68:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    }
}
