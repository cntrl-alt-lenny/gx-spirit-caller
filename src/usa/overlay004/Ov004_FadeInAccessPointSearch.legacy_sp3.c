#include "ov004_wifi.h"

/* Shows both displays and fades them in from white. */
void Ov004_FadeInAccessPointSearch(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_ShowLayers(UI_TOP, UI_BG0);
    Ov004_ShowLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_SetScreen(Ov004_WaitForAccessPointSearchFade);
}
