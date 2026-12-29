#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CheckWarpStep3(void) {
    switch (Ov004_GetWarpState()) {
    case 3:
        gOv004_WarpStep3Result = 1;
        Ov004_StopSound();
        Ov004_SaveWarpSettings();
        Ov004_SetScreen(Ov004_CloseWarpStep3);
        break;
    case 4:
        gOv004_WarpStep3Result = 0;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_REFUSED);
        Ov004_OpenSetupDialog(MSG_0D, 1, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleWarpStep3DialogAnswer);
        break;
    case 5:
        gOv004_WarpStep3Result = 0;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_FAILURE);
        Ov004_OpenSetupDialog(MSG_SECURITY_NOT_SUPPORTED, 1, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleWarpStep3DialogAnswer);
        break;
    }
}
