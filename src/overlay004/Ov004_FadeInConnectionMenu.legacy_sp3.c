#include "ov004_wifi.h"

void Ov004_FadeInConnectionMenu(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_ShowLayers(UI_TOP, UI_BG0);
    Ov004_ShowLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    Ov004_SetScreen(Ov004_WaitForConnectionMenuFade);
}
