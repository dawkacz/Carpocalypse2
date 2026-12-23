/* Original assembly of ActorToBounds. actsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051ebc0
void C2_NAKED C2_HOOK_STDCALL ActorToBounds(br_bounds* dest, br_actor* ap, br_model* model) {
    __asm {
    L0051ebc0:
            sub esp, 0x48
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x58]
            push esi
            push edi
            mov eax, dword ptr [ebp + 0x18]
            test eax, eax
            je L0051ebda
            mov ebx, eax
            mov dword ptr [esp + 0x64], ebx
            jmp L0051ebde
    L0051ebda:
            mov ebx, dword ptr [esp + 0x64]
    L0051ebde:
            lea eax, [ebp + 0x28]
            mov ecx, 0xc
            mov esi, offset v1db+0x60
            lea edi, [esp + 0x28]
            push eax
            push offset v1db+0x60
            rep movsd
            call BrMatrix34PreTransform
            mov al, byte ptr [ebp + 0x12]
            mov ebp, dword ptr [esp + 0x64]
            add esp, 8
            cmp al, 1
            jne L0051ecc6
            fld dword ptr [v1db+0x84]
            add ebx, 0x34
            xor ecx, ecx
            fst dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [v1db+0x88]
            fst dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [v1db+0x8c]
            fst dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x18]
    L0051ec3d:
            mov edx, ebx
            lea esi, [ecx + v1db+0x60]
            mov edi, 3
    L0051ec4a:
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 0xc]
            fxch st(1)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x0e
            fld st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0051ec64
            fxch st(1)
    L0051ec64:
            fadd dword ptr [esp + ecx + 0x10]
            add edx, 4
            add esi, 0xc
            dec edi
            fstp dword ptr [esp + ecx + 0x10]
            fadd dword ptr [esp + ecx + 0x1c]
            fstp dword ptr [esp + ecx + 0x1c]
            jne L0051ec4a
            add ecx, 4
            cmp ecx, 0xc
            jl L0051ec3d
            lea edx, [esp + 0x10]
            lea esi, [esp + 0x1c]
            sub edx, ebp
            mov ecx, ebp
            sub esi, ebp
            mov edi, 3
    L0051ec98:
            fld dword ptr [edx + ecx]
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 1
            je L0051eca9
            mov eax, dword ptr [edx + ecx]
            mov dword ptr [ecx], eax
    L0051eca9:
            fld dword ptr [esi + ecx]
            fcomp dword ptr [ecx + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L0051ecbc
            mov eax, dword ptr [esi + ecx]
            mov dword ptr [ecx + 0xc], eax
    L0051ecbc:
            add ecx, 4
            dec edi
            jne L0051ec98
            mov ebx, dword ptr [esp + 0x64]
    L0051ecc6:
            mov ecx, dword ptr [esp + 0x60]
            mov esi, dword ptr [ecx + 8]
            test esi, esi
            je L0051ecdf
    L0051ecd1:
            push ebx
            push esi
            push ebp
            call L0051ebc0
            mov esi, dword ptr [esi]
            test esi, esi
            jne L0051ecd1
    L0051ecdf:
            mov ecx, 0xc
            lea esi, [esp + 0x28]
            mov edi, offset v1db+0x60
            rep movsd
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret 0xc
    }
}
