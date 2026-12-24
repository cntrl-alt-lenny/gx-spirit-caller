#include "ov004_wifi.h"

void Ov004_FadeOutProgram(void) {
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_ALL_PLANES, 20);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_ALL_PLANES, 20);
    Ov004_SetScreen(Ov004_LeaveProgram);
}
