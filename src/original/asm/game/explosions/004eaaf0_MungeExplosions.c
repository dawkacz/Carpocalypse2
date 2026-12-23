/* Original assembly of MungeExplosions. explosions.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eaaf0
void C2_NAKED C2_HOOK_FASTCALL MungeExplosions(void) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov edi, eax
            mov ebp, offset gExplosions+0x10
            mov dword ptr [esp + 0x18], edi
            mov dword ptr [esp + 0x10], 0x32
    L004eab0f:
            mov ecx, dword ptr [ebp - 0x10]
            test ecx, ecx
            je L004eacb9
            mov eax, edi
            sub eax, ecx
            cdq
            idiv dword ptr [ebp - 0xc]
            movsx esi, byte ptr [ebp - 8]
            cmp edi, ecx
            mov ebx, eax
            jge L004eab3f
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004eacb9
            jmp L004eacb0
    L004eab3f:
            movsx eax, byte ptr [ebp - 7]
            cmp ebx, eax
            jl L004eab63
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004eab5a
            push eax
            call BrActorRemove
            add esp, 4
    L004eab5a:
            mov byte ptr [ebp - 6], 1
            jmp L004eacb9
    L004eab63:
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [gPed_676914]
            add ecx, 0x50
            test eax, eax
            jne L004eab81
            push 0
            call PointOutOfSight
            test eax, eax
            jne L004eaca6
    L004eab81:
            mov ecx, dword ptr [ebp]
            mov byte ptr [ebp - 8], bl
            mov eax, dword ptr [ecx + 0xc]
            test eax, eax
            jne L004eab9f
            mov eax, dword ptr [gNon_track_actor]
            mov edx, ecx
            push edx
            push eax
            call BrActorAdd
            add esp, 8
    L004eab9f:
            cmp ebx, esi
            je L004eabc4
            mov ecx, dword ptr [ebp]
            mov eax, dword ptr [ebp + ebx*8 + 0x1c]
            push 0x7fff
            mov edx, dword ptr [ecx + 0x1c]
            mov dword ptr [edx + 0x40], eax
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [ecx + 0x1c]
            push edx
            call BrMaterialUpdate
            add esp, 8
    L004eabc4:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [eax + 0x1c]
            mov edx, dword ptr [ecx + 0x40]
            test edx, edx
            jne L004eabe1
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004eacb9
            jmp L004eacb0
    L004eabe1:
            mov edx, dword ptr [gCamera]
            lea edi, [eax + 0x2c]
            mov ecx, 0xc
            lea esi, [edx + 0x2c]
            lea edx, [esp + 0x1c]
            rep movsd
            mov eax, dword ptr [ebp - 4]
            lea ecx, [ebp + 0xc]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp]
            add esp, 0xc
            fld dword ptr [eax + 0x50]
            fadd dword ptr [esp + 0x1c]
            push 0x3f800000
            fstp dword ptr [ecx + 0x50]
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [ebp]
            fld dword ptr [edx + 0x54]
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ebp]
            fld dword ptr [ecx + 0x58]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [edx + 0x58]
            mov eax, dword ptr [ebp]
            xor edx, edx
            mov ecx, dword ptr [eax + 0x1c]
            add eax, 0x2c
            mov ecx, dword ptr [ecx + 0x40]
            push ecx
            mov dx, word ptr [ecx + 0x36]
            mov dword ptr [esp + 0x1c], edx
            xor edx, edx
            fild dword ptr [esp + 0x1c]
            mov dx, word ptr [ecx + 0x34]
            mov dword ptr [esp + 0x1c], edx
            fmul dword ptr [ebp + 4]
            fmul dword ptr [gMatchFloat_0058aeb0]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fild dword ptr [esp + 0x1c]
            push ecx
            fmul dword ptr [ebp + 4]
            fmul dword ptr [gMatchFloat_0058aeb0]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call BrMatrix34PreScale
            mov ecx, dword ptr [ebp]
            mov ax, word ptr [ebp + 8]
            add esp, 0x10
            add ecx, 0x2c
            push eax
            push ecx
            call BrMatrix34PreRotateZ
            mov edi, dword ptr [esp + 0x20]
            add esp, 8
            jmp L004eacb9
    L004eaca6:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004eacb9
    L004eacb0:
            push eax
            call BrActorRemove
            add esp, 4
    L004eacb9:
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0x78
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004eab0f
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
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
