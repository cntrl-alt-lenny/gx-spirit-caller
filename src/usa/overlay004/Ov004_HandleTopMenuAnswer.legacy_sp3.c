#include "ov004_wifi.h"

void Ov004_HandleTopMenuAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        Ov004_SetScreen(Ov004_FadeOutProgram);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightTopMenuChoice();
        Ov004_SetScreen(Ov004_CloseTopMenu);
        break;
    }
}
