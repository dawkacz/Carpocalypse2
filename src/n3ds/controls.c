/* stub */
#include "sdl3/touch.h"
int SDL3TouchControlsEnabled(void) { return 1; }
void SDL3TouchInit(void) {}
int SDL3TouchHandleEvent(const SDL_Event* event) { (void)event; return 0; }
void SDL3TouchApplyKeys(int* pKeys, int pMark) { (void)pKeys; (void)pMark; }
void SDL3TouchDrawOverlay(br_pixelmap* back_screen) { (void)back_screen; }
