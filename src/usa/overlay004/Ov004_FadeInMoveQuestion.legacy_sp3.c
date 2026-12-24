#include "ov004_wifi.h"

/* Shows the bottom display and fades it in from white. */
void Ov004_FadeInMoveQuestion(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_ShowLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_SetScreen(Ov004_WaitForMoveQuestionFade);
}
