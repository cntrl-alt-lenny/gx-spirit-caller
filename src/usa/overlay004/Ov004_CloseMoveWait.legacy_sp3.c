#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CloseMoveWait(void) {
    if (gOv004_MoveWaitResult == 0) {
        Ov004_EndSettingsMove();
    }
    Ov004_LockButtonBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutMoveWait);
}
