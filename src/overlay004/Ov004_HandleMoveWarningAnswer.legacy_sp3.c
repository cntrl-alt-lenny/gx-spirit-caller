#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleMoveWarningAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case UI_BAR_LEFT:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case UI_BAR_RIGHT:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        gOv004_MoveWarningAnswer = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseMoveWarning);
}
