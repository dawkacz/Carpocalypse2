#ifndef C2_DINPUT_H
#define C2_DINPUT_H

/* What the game itself uses of the code for joysticks and their force feedback in win32/win32_dinput.c, which talks to
 * DirectInput: the table of joysticks, whether the current one has force feedback, and playing its effects.
 *
 * With the original platform this is that file's own header. Elsewhere it has just the names that the game uses, with
 * the fields that it reads, and src/port/sdl3/joysticks.c and force_feedback.c have what they stand for. */
#ifdef CARPOCALYPSE2_PLATFORM_WIN32
#include "win32/win32_dinput.h"
#else

#include "c2_hooks.h"

#include <stdint.h>

/* A joystick by its place in the table: whether there is one (its device, otherwise NULL), and its name. */
typedef struct {
    char productName[80];
} tDirectInputJoystickInfo;

extern void* gDirectInputJoystickDevices[16];
extern tDirectInputJoystickInfo gDirectInputJoystickInfos[16];

/* A bit for each joystick that has force feedback. */
extern int gJoystickFFB;

/* Whether force feedback works at all. While it is 0, the game asks for no effect. */
extern int gForceFeedbackAvailable;

/* An effect: how long it lasts, in microseconds, or -1 for one that goes on until it is stopped. */
typedef struct {
    struct {
        uint32_t dwDuration;
    } di_effect;
} tJoystick_force_effect;

/* The effect with a number, or NULL. */
extern tJoystick_force_effect* C2_HOOK_FASTCALL GetJoystickEffect(int pIndex);
/* The number of an effect, or -1. */
extern int C2_HOOK_FASTCALL PDFindJoystickEffect(const char* effectName);
extern void C2_HOOK_FASTCALL StartDinputEffect(int pIndex);
extern void C2_HOOK_FASTCALL StopDinputEffect(int pIndex);
/* Take an effect out of the joystick's own memory. */
extern void C2_HOOK_FASTCALL UnloadDinputFFBEffectAtIndex(int index);

#endif

#endif
