/* Original assembly of ExpandCrush. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004369c0
void C2_NAKED C2_HOOK_FASTCALL ExpandCrush(tCar_crush* pDest, const tCompressed_car_crush* pSrc) {
    __asm {
            sub esp, 8
            push ebx
            push esi
            push edi
            mov esi, ecx
            mov edi, edx
            xor eax, eax
            lea ebx, [esi + 4]
            push 0x40200000
            mov al, byte ptr [edi]
            push 0xc0200000
            lea edx, [edi + 2]
            mov ecx, ebx
            mov dword ptr [esp + 0x18], edi
            mov dword ptr [esi], eax
            call ExpandVector3
            mov ecx, dword ptr [ebx]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [esi + 0x34], ecx
            mov dword ptr [esi + 0x38], edx
            mov dword ptr [esi + 0x3c], eax
            mov al, byte ptr [edi]
            mov byte ptr [esp + 0xc], 1
            cmp al, 1
            jbe L00436a6a
            push ebp
    L00436a08:
            mov edi, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            and edi, 0xff
            push 0x40200000
            push 0xc0200000
            lea ecx, [edi + edi*2]
            lea edx, [edi + edi*2]
            lea ebp, [esi + ecx*4]
            lea edx, [eax + edx*2 + 2]
            lea ebx, [ebp + 4]
            mov ecx, ebx
            call ExpandVector3
            fld dword ptr [ebx]
            fadd dword ptr [esi + 0x34]
            inc edi
            mov edx, dword ptr [esp + 0x14]
            mov al, byte ptr [esp + 0x10]
            lea ecx, [edi + edi*2]
            inc al
            fstp dword ptr [esi + 0x34]
            fld dword ptr [ebp + 8]
            fadd dword ptr [esi + 0x38]
            mov byte ptr [esp + 0x10], al
            fstp dword ptr [esi + 0x38]
            fld dword ptr [esi + ecx*4]
            fadd dword ptr [esi + 0x3c]
            fstp dword ptr [esi + 0x3c]
            cmp al, byte ptr [edx]
            jb L00436a08
            mov edi, edx
            pop ebp
    L00436a6a:
            fild dword ptr [esi]
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x3c]
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            push 0x41200000
            push 0
            fdiv st(0), st(3)
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x34]
            fxch st(1)
            fstp dword ptr [esi + 0x38]
            fstp dword ptr [esi + 0x3c]
            mov cx, word ptr [edi + 0x1a]
            fstp st(0)
            call DRU16ToScalar
            fstp dword ptr [esi + 0x40]
            push 0x3f800000
            lea edx, [edi + 0x1c]
            lea ecx, [esi + 0x44]
            push 0xbf800000
            call ExpandVector3
            mov eax, dword ptr [edi + 0x24]
            mov dword ptr [esi + 0x50], eax
            pop edi
            pop esi
            pop ebx
            add esp, 8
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
    }
}
