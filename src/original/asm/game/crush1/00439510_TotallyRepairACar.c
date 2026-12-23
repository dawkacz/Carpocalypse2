/* Original assembly of TotallyRepairACar. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00439510
void C2_NAKED C2_HOOK_FASTCALL TotallyRepairACar(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            call StopCarSmokingInstantly
            call ARIsActionReplayAvailable
            test eax, eax
            je L0043952e
            mov ecx, esi
            call PipeInstantUnSmudge
    L0043952e:
            mov eax, dword ptr [esi + 0x18a4]
            mov ecx, 0xc
            add eax, 0x186a0
            mov dword ptr [esi + 0x18a4], eax
            lea eax, [esi + 0x4e4]
    L0043954a:
            xor edx, edx
            mov dword ptr [eax - 4], edx
            mov dword ptr [eax], edx
            mov dword ptr [eax + 4], edx
            add eax, 0x2c
            dec ecx
            jne L0043954a
            mov eax, dword ptr [esi + 0xe24]
            test eax, eax
            jne L004398aa
            mov ebp, dword ptr [esi + 0x18d4]
            test ebp, ebp
            je L004398aa
            mov al, byte ptr [ebp + 0x4b8]
            test al, al
            je L00439587
            mov ecx, esi
            call WeldCar
    L00439587:
            mov eax, dword ptr [ebp + 0x2b0]
            xor ebx, ebx
            test eax, eax
            jle L004395b6
            lea edi, [ebp + 0x2b8]
    L00439599:
            mov eax, dword ptr [edi - 4]
            mov edx, dword ptr [edi]
            push 0
            push eax
            mov ecx, esi
            call ReAttachBit
            mov eax, dword ptr [ebp + 0x2b0]
            inc ebx
            add edi, 0x14
            cmp ebx, eax
            jl L00439599
    L004395b6:
            mov eax, dword ptr [ebp + 0x270]
            xor ebx, ebx
            cmp eax, ebx
            mov dword ptr [ebp + 0x2b0], ebx
            jle L004395ed
            lea edi, [ebp + 0x274]
    L004395ce:
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [edi]
            push ecx
            push edx
            mov edx, dword ptr [edi + 4]
            mov ecx, esi
            call ReAttachBit
            mov eax, dword ptr [ebp + 0x270]
            inc ebx
            add edi, 0x14
            cmp ebx, eax
            jl L004395ce
    L004395ed:
            xor ebx, ebx
            push esi
            mov dword ptr [ebp + 0x270], ebx
            mov ecx, dword ptr [esi + 0xe0c]
            mov edx, offset MakeCarModelsMaterialsSingleSided
            call DRActorEnumRecurse
            mov edx, esi
            xor ecx, ecx
            call PipeSingleDSModel
            mov al, byte ptr [ebp + 0x144]
            test al, al
            je L00439808
            mov eax, dword ptr [esi + 0x18d4]
            mov dword ptr [esp + 0x10], ebx
            mov byte ptr [eax + 0x144], bl
            mov eax, dword ptr [esi + 0x18d4]
            cmp dword ptr [eax], ebx
            jle L0043968e
    L00439637:
            mov eax, dword ptr [eax + 4]
            xor edi, edi
            add eax, ebx
            mov ecx, dword ptr [eax + 0x14]
            test ecx, ecx
            mov dword ptr [eax + 0xc], ecx
            jle L00439676
            xor ecx, ecx
    L0043964a:
            mov edx, dword ptr [eax + 0x18]
            add edx, ecx
            mov ebp, dword ptr [edx + 0x2c]
            mov dword ptr [edx + 0x18], ebp
            mov edx, dword ptr [eax + 0x18]
            add edx, ecx
            mov ebp, dword ptr [edx + 0x30]
            mov dword ptr [edx + 0x1c], ebp
            mov edx, dword ptr [eax + 0x18]
            add edx, ecx
            inc edi
            add ecx, 0x38
            mov ebp, dword ptr [edx + 0x34]
            mov dword ptr [edx + 0x20], ebp
            mov edx, dword ptr [eax + 0xc]
            cmp edi, edx
            jl L0043964a
    L00439676:
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esp + 0x10]
            inc ecx
            add ebx, 0x1c
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x10], ecx
            cmp ecx, edx
            jl L00439637
    L0043968e:
            mov eax, dword ptr [esi + 0x18d4]
            xor edi, edi
            lea ebx, [esi + 0x12ec]
            mov dword ptr [eax + 8], 3
    L004396a3:
            mov ecx, dword ptr [ebx + 0x18]
            test ecx, ecx
            jne L004396b4
            mov ecx, dword ptr [ebx]
            test ecx, ecx
            je L0043973c
    L004396b4:
            call ActorsGroove
            test eax, eax
            je L0043973c
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            jne L0043973c
            fld dword ptr [eax + 0x38]
            lea ecx, [eax + 0x38]
            mov eax, dword ptr [esi + 0x18d4]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [esp + 0x1c]
            mov eax, dword ptr [edi + eax + 0x1ec]
            lea edx, [esp + 0x14]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [esi + 0x18d4]
            _emit 0xd9
        _emit 0x01
            mov eax, dword ptr [edi + eax + 0x1f0]
            mov dword ptr [ecx + 4], eax
            mov eax, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [edi + eax + 0x1f4]
            mov dword ptr [ecx + 8], eax
            fadd dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fadd dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x18]
            fadd dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x1c]
            call PipeSingleVector3
    L0043973c:
            add edi, 0xc
            add ebx, 4
            cmp edi, 0x48
            jl L004396a3
            mov edx, 0xfffff00c
            mov edi, 0xffffedd8
            sub edx, esi
            lea eax, [esi + 0x1228]
            sub edi, esi
            mov ebx, 4
    L00439764:
            mov ebp, dword ptr [esi + 0x18d4]
            lea ecx, [edx + eax]
            mov ecx, dword ptr [ecx + ebp]
            mov dword ptr [eax - 4], ecx
            mov ebp, dword ptr [esi + 0x18d4]
            lea ecx, [edi + eax]
            add eax, 0xc
            dec ebx
            mov ebp, dword ptr [ecx + ebp + 0x238]
            mov dword ptr [eax - 0xc], ebp
            mov ebp, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [ecx + ebp + 0x23c]
            mov dword ptr [eax - 8], ecx
            jne L00439764
            push 0
            push 0
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            mov ecx, esi
            call SetCarSuspGiveAndHeight
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esi + 0x1260], 0
            push 0
            mov ecx, dword ptr [edx + 0x264]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 0x268]
            mov dword ptr [eax + 0x18], ecx
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 0x26c]
            mov edx, offset EnableGroovers
            mov dword ptr [eax + 0x1c], ecx
            mov ecx, dword ptr [esi + 0xe0c]
            call DRActorEnumRecurse
    L00439808:
            mov ecx, 0x18
            call ARStartPipingSession
            mov ecx, dword ptr [esi + 8]
            mov edx, offset TotallyRepairObject
            push esi
            call PhysicsObjectRecurse
            call AREndPipingSession
            push offset gMatchFloat_0058fca0
            call dr_dprintf
            add esp, 4
            mov ecx, esi
            call TotallyRepairCarCollisionShapes
            push offset gMatchFloat_0058fc80
            call dr_dprintf
            mov ecx, dword ptr [esi + 8]
            add esp, 4
            mov edx, offset BattenDownTheObjects
            push esi
            call PhysicsObjectRecurse
            push offset gMatchFloat_0058fc60
            call dr_dprintf
            mov eax, dword ptr [gProgram_state+0xa4]
            add esp, 4
            cmp eax, 2
            je L0043987f
            push offset gMatchFloat_0058fc40
            call dr_dprintf
            add esp, 4
            mov ecx, esi
            call SwapShapesIfPossible
    L0043987f:
            push offset gMatchFloat_0058fc20
            call dr_dprintf
            add esp, 4
            mov ecx, esi
            mov dword ptr [esi + 0xe24], 1
            call RemoveCarFromCrushLists
            push offset gMatchFloat_0058fc00
            call dr_dprintf
            add esp, 4
    L004398aa:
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
