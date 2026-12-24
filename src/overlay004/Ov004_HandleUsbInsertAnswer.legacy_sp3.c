#include "ov004_wifi.h"

extern u8 gOv004_UsbInsertAnswer;

void Ov004_HandleUsbInsertAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        gOv004_UsbInsertAnswer = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseUsbInsert);
}
