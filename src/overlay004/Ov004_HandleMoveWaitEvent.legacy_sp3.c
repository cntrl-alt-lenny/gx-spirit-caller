#include "ov004_wifi.h"

extern u8 gOv004_MoveWaitResult;

void Ov004_HandleMoveWaitEvent(int which) {
    Ov004_StopSound();
    if (which == 0) {
        gOv004_MoveWaitResult = 1;
        Ov004_PlaySound(UI_SOUND_SUCCESS);
    } else {
        gOv004_MoveWaitResult = 2;
        Ov004_PlaySound(UI_SOUND_FAILURE);
    }
    Ov004_SetMoveCallback(0);
    Ov004_SetScreen(Ov004_CloseMoveWait);
}
