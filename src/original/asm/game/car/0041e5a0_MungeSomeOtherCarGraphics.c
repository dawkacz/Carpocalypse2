/* Original assembly of MungeSomeOtherCarGraphics. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041e5a0
void C2_NAKED C2_HOOK_FASTCALL MungeSomeOtherCarGraphics(void) {
    __asm {
            mov eax, dword ptr [gNum_active_cars]
            push ebp
            push esi
            xor ebp, ebp
            xor esi, esi
            cmp eax, ebp
            jle L0041e65a
            push edi
            push ebx
            mov edx, offset gActive_car_list
            mov ebx, 4
            mov edi, 8
    L0041e5c4:
            mov ecx, dword ptr [edx]
            mov eax, dword ptr [ecx + 0x10]
            cmp byte ptr [eax + 0x20], 1
            je L0041e648
            cmp dword ptr [gPed_676914], ebp
            jne L0041e648
            mov eax, dword ptr [ecx + 0x12d0]
            mov dword ptr [ecx + 0x18cc], ebp
            test eax, 0x100000
            jne L0041e615
            fld dword ptr [ecx + 0x12c0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041e61b
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1b0]
            fabs
            fcomp qword ptr [gMatchDouble_00589890]
            fnstsw ax
            test ah, 0x41
            jne L0041e61b
    L0041e615:
            mov dword ptr [ecx + 0x18cc], ebx
    L0041e61b:
            cmp dword ptr [ecx + 0x135c], ebp
            jl L0041e642
            cmp ecx, ebp
            je L0041e62c
            cmp dword ptr [ecx + 0xc], edi
            je L0041e648
    L0041e62c:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1b0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L0041e648
    L0041e642:
            or dword ptr [ecx + 0x18cc], edi
    L0041e648:
            mov eax, dword ptr [gNum_active_cars]
            inc esi
            add edx, ebx
            cmp esi, eax
            jl L0041e5c4
            pop ebx
            pop edi
    L0041e65a:
            pop esi
            pop ebp
            ret
            nop
            nop
            nop
    }
}
