/* Original assembly of CreateSmokeColumn. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fb890
void C2_NAKED C2_HOOK_FASTCALL CreateSmokeColumn(tCar_spec* pCar, int pType, int pRandom, int pLifetime) {
    __asm {
            push ebx
            push esi
            mov esi, ecx
            push edi
            mov ebx, edx
            mov eax, dword ptr [esi + 8]
            mov eax, dword ptr [eax + 0x258]
            test eax, eax
            je L004fb8b7
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058afdc]
            fnstsw ax
            test ah, 1
            jne L004fb902
    L004fb8b7:
            mov edi, dword ptr [esp + 0x10]
            mov ecx, esi
            mov edx, edi
            call SmudgeCar
            mov eax, dword ptr [esi + 0x1d4]
            test eax, eax
            je L004fb8eb
            mov edx, 0xb
            xor ecx, ecx
            call IRandomBetween
            xor edx, edx
            mov ecx, esi
            mov dx, word ptr [esi + eax*2 + 0xac]
            call SmudgeCar
    L004fb8eb:
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 0x10]
            push ecx
            push edi
            push ebx
            push 0
            push esi
            mov ecx, 1
            call CreateSmokeColumn2
    L004fb902:
            pop edi
            pop esi
            pop ebx
            ret 8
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
