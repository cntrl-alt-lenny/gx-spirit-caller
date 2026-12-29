#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenMoveFailed(void) {
    Ov004_LoadMoveFailed();
    Ov004_ShowMessage(MSG_MOVE_FAILED);
    gOv004_MoveFailedNewTopMessage = Ov004_OpenTopMessage(MSG_ABOUT_MOVE, -1, 0);
    Ov004_SetScreen(Ov004_FadeInMoveFailed);
}
