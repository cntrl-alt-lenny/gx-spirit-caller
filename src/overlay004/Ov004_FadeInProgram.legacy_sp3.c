#include "ov004_wifi.h"

void Ov004_FadeInProgram(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG1, 20);
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_BG1, 20);
    Ov004_SetScreen(Ov004_OpenFirstScreen);
}
