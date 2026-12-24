#include "ov004_wifi.h"

extern u8 gOv004_SlotMenuChosen;

void Ov004_HandleSlotMenuAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightSlotMenuChoice();
        gOv004_SlotMenuChosen = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseSlotMenu);
}
