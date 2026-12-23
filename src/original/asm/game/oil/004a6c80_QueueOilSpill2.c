/* Original assembly of QueueOilSpill2. oil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a6c80
void C2_NAKED C2_HOOK_FASTCALL QueueOilSpill2(
    tCar_spec* pCar,
    br_actor* pActor,
    br_model* pModel,
    int pSpill_time_offset,
    float pFull_size_min,
    float pFull_size_max,
    float pGrow_size_min,
    float pGrow_size_max,
    float pSize,
    float pField_0x48,
    float pField_0x4c,
    float pField_0x40,
    float pField_0x44,
    br_material* pMaterial,
    br_material* pField_0x50)
{
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], esi
            xor edi, edi
            or ebp, 0xffffffff
            call GetTotalTime
            mov ebx, eax
            call GetTotalTime
            mov ecx, offset gOily_spills+0x10
    L004a6ca7:
            mov edx, dword ptr [esp + 0x10]
            test edx, edx
            je L004a6cc4
            cmp dword ptr [ecx - 0xc], esi
            jne L004a6cc4
            mov edx, dword ptr [ecx]
            add edx, 0x1388
            cmp ebx, edx
            jb L004a6dbb
    L004a6cc4:
            add ecx, 0x54
            cmp ecx, offset gStart_jumped
            jl L004a6ca7
            xor esi, esi
            mov ecx, offset gOily_spills+0x10
    L004a6cd6:
            mov edx, dword ptr [ecx - 0xc]
            test edx, edx
            je L004a6cf5
            mov edx, dword ptr [ecx]
            cmp edx, eax
            jae L004a6ce7
            mov eax, edx
            mov edi, esi
    L004a6ce7:
            add ecx, 0x54
            inc esi
            cmp ecx, offset gStart_jumped
            jl L004a6cd6
            jmp L004a6cf7
    L004a6cf5:
            mov ebp, esi
    L004a6cf7:
            test ebp, ebp
            jge L004a6cfd
            mov ebp, edi
    L004a6cfd:
            mov eax, ebp
            mov ecx, dword ptr [esp + 0x48]
            shl eax, 3
            sub eax, ebp
            mov edx, dword ptr [esp + 0x10]
            lea esi, [eax + eax*2]
            shl esi, 2
            mov eax, dword ptr [esi + gOily_spills]
            mov dword ptr [eax + 0x1c], ecx
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [esi + gOily_spills+0xc], edx
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [esi + gOily_spills+0x4], eax
            mov eax, dword ptr [esp + 0x34]
            mov dword ptr [esi + gOily_spills+0x8], ecx
            mov ecx, dword ptr [esp + 0x28]
            add ebx, edx
            mov edx, dword ptr [esp + 0x24]
            push ecx
            mov dword ptr [esi + gOily_spills+0x10], ebx
            push edx
            mov dword ptr [esi + gOily_spills+0x20], eax
            call SRandomBetween
            fstp dword ptr [esi + gOily_spills+0x18]
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x2c]
            push eax
            push ecx
            call SRandomBetween
            fstp dword ptr [esi + gOily_spills+0x24]
            mov edx, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x40]
            mov dword ptr [esi + gOily_spills+0x1c], edx
            mov eax, dword ptr [esi + gOily_spills]
            mov edx, dword ptr [esp + 0x44]
            mov byte ptr [eax + 0x20], 1
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [esi + gOily_spills+0x40], ecx
            mov ecx, dword ptr [esp + 0x3c]
            mov dword ptr [esi + gOily_spills+0x44], edx
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [esi + gOily_spills+0x48], eax
            mov dword ptr [esi + gOily_spills+0x4c], ecx
            mov dword ptr [esi + gOily_spills+0x50], edx
    L004a6dbb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x34
    }
}
