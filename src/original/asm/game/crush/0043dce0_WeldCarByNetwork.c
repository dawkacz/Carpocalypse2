/* Original assembly of WeldCarByNetwork. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043dce0
void C2_NAKED C2_HOOK_FASTCALL WeldCarByNetwork(tCar_spec* pCar) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov esi, dword ptr [ebx + 0x18d4]
            push edi
            mov al, byte ptr [esi + 0x144]
            test al, al
            je L0043dda6
            mov edi, dword ptr [ebx + 8]
            mov dl, byte ptr [edi + 0x481]
            mov cl, dl
            and cl, 1
            je L0043dd20
            fld dword ptr [esi + 0x174]
            fcomp dword ptr [esi + 0x14c]
            fnstsw ax
            test ah, 0x40
            jne L0043dd37
    L0043dd20:
            test cl, cl
            jne L0043dd3e
            fld dword ptr [esi + 0x174]
            fcomp dword ptr [esi + 0x150]
            fnstsw ax
            test ah, 0x40
            je L0043dd3e
    L0043dd37:
            mov eax, 1
            jmp L0043dd40
    L0043dd3e:
            xor eax, eax
    L0043dd40:
            and eax, 1
            test dl, 2
            je L0043dd58
            mov cx, word ptr [esi + 0x190]
            cmp cx, word ptr [edi + 0x482]
            je L0043dd82
    L0043dd58:
            test dl, 4
            je L0043dd6d
            mov cx, word ptr [esi + 0x192]
            cmp cx, word ptr [edi + 0x482]
            je L0043dd82
    L0043dd6d:
            test dl, 8
            je L0043dd89
            mov dx, word ptr [esi + 0x194]
            cmp dx, word ptr [edi + 0x482]
            jne L0043dd89
    L0043dd82:
            mov ecx, 1
            jmp L0043dd8b
    L0043dd89:
            xor ecx, ecx
    L0043dd8b:
            test eax, ecx
            jne L0043dea4
            lea eax, [esp + 0x10]
            mov edx, 0x7d0
            push eax
            mov ecx, ebx
            call DoCrushNetwork
            fstp st(0)
    L0043dda6:
            mov eax, dword ptr [ebx + 8]
            xor edx, edx
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x1c], edx
            mov cl, byte ptr [eax + 0x481]
            xor ebp, ebp
            xor edi, edi
            test cl, 1
            je L0043ddde
            mov ecx, dword ptr [esi + 0x14c]
            mov esi, 1
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x10], ecx
            jmp L0043ddf1
    L0043ddde:
            mov ecx, dword ptr [esi + 0x150]
            xor esi, esi
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [eax + 0x2c]
            mov dword ptr [esp + 0x10], ecx
    L0043ddf1:
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x481]
            shr ecx, 1
            dec ecx
            je L0043de62
            dec ecx
            je L0043de33
            sub ecx, 2
            jne L0043de8f
            fld dword ptr [eax + 0x30]
            fadd dword ptr [eax + 0x24]
            mov bp, word ptr [eax + 0x482]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x28]
            fadd dword ptr [eax + 0x34]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x18]
            jmp L0043de8f
    L0043de33:
            mov di, word ptr [eax + 0x482]
            cmp di, 0x7ff8
            jbe L0043de4a
            test esi, esi
            jne L0043de50
            cmp di, 0x7ff8
    L0043de4a:
            jae L0043de59
            test esi, esi
            jne L0043de59
    L0043de50:
            mov eax, dword ptr [eax + 0x24]
            mov dword ptr [esp + 0x14], eax
            jmp L0043de8f
    L0043de59:
            mov ecx, dword ptr [eax + 0x30]
            mov dword ptr [esp + 0x14], ecx
            jmp L0043de8f
    L0043de62:
            mov dx, word ptr [eax + 0x482]
            cmp dx, 0x7ff8
            jae L0043de79
            test esi, esi
            jne L0043de7f
            cmp dx, 0x7ff8
    L0043de79:
            jbe L0043de88
            test esi, esi
            jne L0043de88
    L0043de7f:
            mov eax, dword ptr [eax + 0x28]
            mov dword ptr [esp + 0x18], eax
            jmp L0043de8f
    L0043de88:
            mov ecx, dword ptr [eax + 0x34]
            mov dword ptr [esp + 0x18], ecx
    L0043de8f:
            mov eax, dword ptr [esp + 0x10]
            push 0
            lea ecx, [esp + 0x18]
            push eax
            push ecx
            push ebp
            push edi
            mov ecx, ebx
            call BendCar
    L0043dea4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
    }
}
