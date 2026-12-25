/* No force feedback: what the original's code for it (win32/win32_dinput.c) says when the joystick has none. The game
 * asks for effects as it always did, and stops where it stopped in 1998 without such a joystick. */
#include "c2_dinput.h"
#include "platform.h"

/* No joystick has it, so it is not available. The game never starts an effect then, and gCurrent_ffb_effect_index stays
 * -1, which means that there is none to stop or to unload either. */
int gJoystickFFB = 0;
int gForceFeedbackAvailable = 0;

int C2_HOOK_FASTCALL PDFindJoystickEffect(const char* effectName) {
    (void)effectName;
    return -1;
}

tJoystick_force_effect* C2_HOOK_FASTCALL GetJoystickEffect(int pIndex) {
    (void)pIndex;
    return NULL;
}

void C2_HOOK_FASTCALL StartDinputEffect(int pIndex) {
    (void)pIndex;
}

void C2_HOOK_FASTCALL StopDinputEffect(int pIndex) {
    (void)pIndex;
}

void C2_HOOK_FASTCALL UnloadDinputFFBEffectAtIndex(int index) {
    (void)index;
}

void C2_HOOK_FASTCALL PDPlayFFBEffect(const char* effectName) {
    (void)effectName;
}

/* The forces on the wheel and the strength of all effects. The return value is what became of them: nothing. */

int C2_HOOK_FASTCALL SetJoystickFFBCollisionForce(long pMagnitude, long pDirection) {
    (void)pMagnitude;
    (void)pDirection;
    return 0;
}

int C2_HOOK_FASTCALL SetJoystickFFBForce(int pMagnitude) {
    (void)pMagnitude;
    return 0;
}

int C2_HOOK_FASTCALL SetJoystickFFBSteeringForce(int pMagnitude) {
    (void)pMagnitude;
    return 0;
}

void C2_HOOK_FASTCALL SetAllFFBEffectsGain(int pGain) {
    (void)pGain;
}

int C2_HOOK_FASTCALL IncreaseJoystickFFBGain(void) {
    return 0;
}
