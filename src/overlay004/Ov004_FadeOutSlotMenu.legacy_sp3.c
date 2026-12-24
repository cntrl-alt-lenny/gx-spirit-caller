#include "ov004_wifi.h"

extern u8 gOv004_SlotMenuChosen;

void Ov004_FadeOutSlotMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (gOv004_SlotMenuChosen != 0) {
        Ov004_CloseButtonBar();
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_SetScreen(Ov004_LeaveSlotMenu);
}
