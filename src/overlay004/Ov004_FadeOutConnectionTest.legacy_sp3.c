#include "ov004_wifi.h"

void Ov004_FadeOutConnectionTest(void) {
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_SetScreen(Ov004_WaitForConnectionTestFadeOut);
}
