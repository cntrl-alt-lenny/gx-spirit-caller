#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleMoveFailedAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 1:
        gOv004_MoveFailedAnswer = 1;
        Ov004_PlaySound(UI_SOUND_DECIDE);
        break;
    case 0:
        gOv004_MoveFailedAnswer = 0;
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseMoveFailed);
}
