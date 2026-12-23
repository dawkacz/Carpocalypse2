/* Original assembly of RemoveCarsOilSlicks. oil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a7940
void C2_NAKED C2_HOOK_FASTCALL RemoveCarsOilSlicks(tCar_spec* pCar) {
    __asm {
            mov eax, offset gOily_spills+0x4
            xor edx, edx
    L004a7947:
            cmp dword ptr [eax], edx
            je L004a7955
            cmp dword ptr [eax + 8], ecx
            jne L004a7955
            mov dword ptr [eax + 8], edx
            mov dword ptr [eax], edx
    L004a7955:
            add eax, 0x54
            cmp eax, offset gBig_bang
            jl L004a7947
            ret
    }
}
