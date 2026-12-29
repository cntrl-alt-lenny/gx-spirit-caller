#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_OpenMoveWarning(void) {
    gOv004_MoveWarningAnswer = 0;
    Ov004_LoadMoveWarning();
    Ov004_ShowTitle(UI_TITLE_MOVE);
    Ov004_OpenTopMessage(MSG_ABOUT_MOVE, -1, 0);
    Ov004_ShowMessage(MSG_MOVE_WARNING);
    Ov004_SetScreen(Ov004_FadeInMoveWarning);
}
