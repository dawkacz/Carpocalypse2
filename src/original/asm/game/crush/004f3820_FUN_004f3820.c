/* Original assembly of FUN_004f3820. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f3820
C2_NAKED br_actor* C2_HOOK_FASTCALL FUN_004f3820(const void* pArg1, const br_vertex* pVertices, br_material* pMaterial, br_uint_16* pFace_indices, br_uint_16* pVertex_indices) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x10], 0
            call GetTotalTime
            mov esi, offset gDecals
            xor edx, edx
            mov ebp, esi
    L004f3845:
            mov ecx, dword ptr [ebp + 4]
            test ecx, ecx
            je L004f385d
            cmp ecx, eax
            jae L004f3854
            mov eax, ecx
            mov esi, ebp
    L004f3854:
            inc edx
            add ebp, 8
            cmp edx, 0x32
            jl L004f3845
    L004f385d:
            cmp edx, 0x32
            jl L004f3864
            mov ebp, esi
    L004f3864:
            mov eax, dword ptr [ebp]
            mov ebx, dword ptr [eax + 0x18]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [ebx + 0xc]
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [ebx + 0xc]
            mov dword ptr [edx + 0x30], eax
            xor eax, eax
    L004f387c:
            mov ecx, dword ptr [esp + 0x14]
            mov edi, dword ptr [ebx + 8]
            add edi, eax
            lea esi, [ecx + eax]
            mov ecx, 0xa
            rep movsd
            mov edx, dword ptr [ebx + 8]
            fld dword ptr [edx + eax + 4]
            fsub dword ptr [gFloat_0058afb4]
            lea ecx, [edx + eax + 4]
            add eax, 0x28
            cmp eax, 0xa0
            _emit 0xd9
        _emit 0x19
            jl L004f387c
            push 0x7fff
            push ebx
            call BrModelUpdate
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [gOther_selfs]
            add esp, 8
            push eax
            push ecx
            call BrActorAdd
            add esp, 8
            xor edx, edx
            mov esi, 1
    L004f38d4:
            mov ecx, dword ptr [ebx + 0xc]
            mov eax, dword ptr [esp + 0x18]
            add ecx, edx
            fld dword ptr [eax + 0x38]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 0x20]
            fxch st(3)
            fmulp st(2), st(0)
            fmul dword ptr [eax + 0x34]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [eax + 0x3c]
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x41
            je L004f391e
            mov di, word ptr [ecx + 2]
            xor eax, eax
            mov ax, word ptr [ecx]
            mov word ptr [ecx], di
            mov ecx, dword ptr [ebx + 0xc]
            mov dword ptr [esp + 0x10], esi
            mov word ptr [ecx + edx + 2], ax
    L004f391e:
            add edx, 0x28
            cmp edx, 0x50
            jl L004f38d4
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004f393c
            push 0x7fff
            push ebx
            call BrModelUpdate
            add esp, 8
    L004f393c:
            call GetTotalTime
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [ebp + 4], eax
            xor eax, eax
    L004f394a:
            mov word ptr [ecx], ax
            inc eax
            add ecx, 2
            cmp eax, 4
            jl L004f394a
            mov eax, dword ptr [esp + 0x24]
            mov ecx, 3
            mov word ptr [eax + 4], cx
            mov word ptr [eax + 0xa], cx
            mov ecx, 2
            mov word ptr [eax], 0
            mov word ptr [eax + 2], si
            mov word ptr [eax + 6], 0
            mov word ptr [eax + 8], 2
            call FUN_004c89f0
            mov eax, dword ptr [ebp]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0xc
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
