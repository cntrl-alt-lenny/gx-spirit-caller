#include "ov004_wifi.h"

extern u8 gOv004_MoveWaitResult;
void Ov004_OpenMoveWait(void) {
    Ov004_StartSettingsMove(Ov004_HandleMoveWaitEvent);
    gOv004_MoveWaitResult = 0;
    Ov004_LoadMoveWait();
    Ov004_ShowMessage(MSG_MOVE_WAIT);
    Ov004_ShowWaitIcon(0);
    Ov004_PlaySound(UI_SOUND_WAIT);
    Ov004_SetScreen(Ov004_FadeInMoveWait);
}
