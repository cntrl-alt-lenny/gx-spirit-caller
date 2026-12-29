#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CheckWarpStep1(void) {
    switch (Ov004_GetWarpState()) {
    case 1:
        gOv004_WarpStep1Result = 1;
        Ov004_SetScreen(Ov004_CloseWarpStep1);
        break;
    case 4:
        gOv004_WarpStep1Result = 0;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_REFUSED);
        Ov004_OpenSetupDialog(MSG_0D, 1, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleWarpStep1DialogAnswer);
        break;
    }
}
