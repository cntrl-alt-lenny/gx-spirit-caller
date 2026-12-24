#include "ov004_wifi.h"

extern u8 gOv004_MoveRefusedFrames;

void Ov004_OpenMoveRefused(void) {
    gOv004_MoveRefusedFrames = 0;
    Ov004_LoadMoveRefused();
    Ov004_ShowMessage(MSG_MOVE_REFUSED);
    Ov004_SetScreen(Ov004_FadeInMoveRefused);
}
