#include "ov004_wifi.h"

extern u8 gOv004_MoveFailedNewTopMessage;

void Ov004_FadeInMoveFailed(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_ShowLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_MoveFailedNewTopMessage != 0) {
        Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
        Ov004_ShowLayers(UI_TOP, 1);
    }
    Ov004_SetScreen(Ov004_WaitForMoveFailedFade);
}
