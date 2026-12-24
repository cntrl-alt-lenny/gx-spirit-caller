#include "ov004_wifi.h"

extern u8 gOv004_MoveFailedNewTopMessage;

void Ov004_OpenMoveFailed(void) {
    Ov004_LoadMoveFailed();
    Ov004_ShowMessage(MSG_MOVE_FAILED);
    gOv004_MoveFailedNewTopMessage = Ov004_OpenTopMessage(MSG_ABOUT_MOVE, -1, 0);
    Ov004_SetScreen(Ov004_FadeInMoveFailed);
}
