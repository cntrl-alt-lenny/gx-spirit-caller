#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleMoveFailedAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case UI_BAR_RIGHT:
        gOv004_MoveFailedAnswer = 1;
        Ov004_PlaySound(UI_SOUND_DECIDE);
        break;
    case UI_BAR_LEFT:
        gOv004_MoveFailedAnswer = 0;
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseMoveFailed);
}
