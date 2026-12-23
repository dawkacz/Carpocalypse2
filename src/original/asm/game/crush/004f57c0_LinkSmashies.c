/* Original assembly of LinkSmashies. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f57c0
void C2_NAKED C2_HOOK_FASTCALL LinkSmashies(br_actor* pActor, tCar_crush_buffer_entry* pCrush_data, tModel_detail_vertex_data* pVertex_data) {
    __asm {
            sub esp, 0x1a0
            push ebx
            mov ebx, dword ptr [edx + 0x3c]
            push ebp
            push esi
            xor esi, esi
            mov dword ptr [esp + 0x18], edx
            cmp word ptr [edx + 0x38], si
            mov ebp, ecx
            mov dword ptr [esp + 0x14], esi
            jbe L004f59f1
            push edi
    L004f57e3:
            push esi
            mov edx, ebp
            mov ecx, ebx
            call FindMaterial
            cmp eax, esi
            mov dword ptr [ebx + 0x44], eax
            jne L004f57ff
            push ebx
            push 0x78
            call FatalError
            add esp, 8
    L004f57ff:
            mov eax, dword ptr [ebx + 0x44]
            lea ecx, [ebx + 0x60]
            push ecx
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x88]
            push edx
            push ecx
            lea edx, [esp + 0x1c]
            push 0x32
            lea ecx, [esp + 0x30]
            push edx
            push ecx
            push 0x32
            push eax
            push eax
            xor edx, edx
            mov ecx, ebp
            call MungeMaterial
            xor ecx, ecx
            mov eax, dword ptr [esp + 0x10]
            cmp eax, esi
            jle L004f58e6
    L004f583a:
            cmp ecx, esi
            je L004f588d
            mov edx, dword ptr [ebp + 0x18]
            xor eax, eax
            mov ax, word ptr [esp + ecx*2 + 0x20]
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [edx + eax*8]
            fadd dword ptr [ebx + 0x54]
            xor eax, eax
            fstp dword ptr [ebx + 0x54]
            mov edx, dword ptr [ebp + 0x18]
            mov ax, word ptr [esp + ecx*2 + 0x20]
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [edx + eax*8 + 4]
            fadd dword ptr [ebx + 0x58]
            xor eax, eax
            fstp dword ptr [ebx + 0x58]
            mov edx, dword ptr [ebp + 0x18]
            mov ax, word ptr [esp + ecx*2 + 0x20]
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            fld dword ptr [edx + eax*8 + 8]
            fadd dword ptr [ebx + 0x5c]
            fstp dword ptr [ebx + 0x5c]
            jmp L004f58d7
    L004f588d:
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [ebp + 0x18]
            and eax, 0xffff
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            mov eax, dword ptr [edx + eax*8]
            mov dword ptr [ebx + 0x54], eax
            mov eax, dword ptr [esp + 0x20]
            and eax, 0xffff
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebp + 0x18]
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [eax + edx*8 + 4]
            mov dword ptr [ebx + 0x58], edx
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [ebp + 0x18]
            and eax, 0xffff
            mov edx, dword ptr [edx + 8]
            lea eax, [eax + eax*4]
            mov eax, dword ptr [edx + eax*8 + 8]
            mov dword ptr [ebx + 0x5c], eax
    L004f58d7:
            mov eax, dword ptr [esp + 0x10]
            inc ecx
            cmp ecx, eax
            jl L004f583a
            cmp eax, esi
    L004f58e6:
            je L004f5914
            fld dword ptr [ebx + 0x54]
            fild dword ptr [esp + 0x10]
            fld dword ptr [ebx + 0x58]
            fxch st(1)
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ebx + 0x54]
            fld dword ptr [ebx + 0x5c]
            fild dword ptr [esp + 0x10]
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ebx + 0x58]
            fidiv dword ptr [esp + 0x10]
            fstp dword ptr [ebx + 0x5c]
            mov eax, dword ptr [esp + 0x10]
    L004f5914:
            mov dword ptr [ebx + 0x6c], eax
            mov eax, dword ptr [esp + 0x10]
            cmp eax, esi
            je L004f5952
            lea ecx, [eax + eax]
            push 0xbe
            push ecx
            call BrMemAllocate
            mov dword ptr [ebx + 0x70], eax
            mov edx, dword ptr [esp + 0x18]
            mov edi, eax
            lea esi, [esp + 0x28]
            lea ecx, [edx + edx]
            add esp, 8
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            xor esi, esi
            jmp L004f5955
    L004f5952:
            mov dword ptr [ebx + 0x70], esi
    L004f5955:
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [ebx + 0x74], ecx
            mov eax, dword ptr [esp + 0x14]
            cmp eax, esi
            je L004f599e
            lea edx, [eax + eax*2]
            push 0xbf
            shl edx, 1
            push edx
            call BrMemAllocate
            mov dword ptr [ebx + 0x78], eax
            mov ecx, dword ptr [esp + 0x1c]
            mov edi, eax
            lea esi, [esp + 0x8c]
            lea ecx, [ecx + ecx*2]
            add esp, 8
            shl ecx, 1
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            xor esi, esi
            jmp L004f59a1
    L004f599e:
            mov dword ptr [ebx + 0x78], esi
    L004f59a1:
            mov ecx, dword ptr [ebx + 0x44]
            mov edx, dword ptr [ecx + 4]
            push edx
            call BrResFree
            mov eax, dword ptr [ebx + 0x44]
            add esp, 4
            mov dword ptr [eax + 4], esi
            mov ecx, dword ptr [ebx + 0x50]
            mov edx, dword ptr [ebx + 0x44]
            mov dword ptr [ebx + 0x4c], esi
            mov eax, dword ptr [ecx]
            push 8
            mov dword ptr [edx + 0x40], eax
            mov ecx, dword ptr [ebx + 0x44]
            push ecx
            call BrMaterialUpdate
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x20]
            xor edx, edx
            add esp, 8
            mov dx, word ptr [ecx + 0x38]
            inc eax
            add ebx, 0x7c
            cmp eax, edx
            mov dword ptr [esp + 0x18], eax
            jl L004f57e3
            pop edi
    L004f59f1:
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1a0
            ret 4
            nop
            nop
            nop
    }
}
