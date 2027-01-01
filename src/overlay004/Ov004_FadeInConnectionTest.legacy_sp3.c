#include "ov004_wifi.h"

void Ov004_FadeInConnectionTest(void) {
    int value;

    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_ShowLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_GetScreenArgs(0, &value);
    if (value == 0) {
        Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
        Ov004_ShowLayers(UI_TOP, UI_BG0);
    }
    Ov004_SetScreen(Ov004_WaitForConnectionTestFade);
}
