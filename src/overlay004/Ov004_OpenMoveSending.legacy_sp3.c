#include "ov004_wifi.h"

void Ov004_OpenMoveSending(void) {
    Ov004_LoadMoveSending();
    Ov004_ShowMessage(MSG_MOVE_SENDING);
    Ov004_ShowWaitIcon(0);
    Ov004_ShowSignalIcon(1);
    Ov004_PlaySound(UI_SOUND_WAIT);
    Ov004_SetScreen(Ov004_FadeInMoveSending);
}
