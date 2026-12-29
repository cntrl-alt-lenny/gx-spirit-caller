#include "ov004_wifi.h"

void Ov004_WaitForMoveQuestionFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_OpenSetupDialog(MSG_MOVE_ASK, 4, 0, -1, 0);
    Ov004_SetScreen(Ov004_WaitForMoveQuestionDialog);
}
