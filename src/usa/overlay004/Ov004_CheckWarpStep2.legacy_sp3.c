#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

/* React to the connection state: either schedule the next screen, or show the error message and
 * schedule its handler. */
void Ov004_CheckWarpStep2(void) {
    switch (Ov004_GetWarpState()) {
    case 2:
        gOv004_WarpStep2Result = 1;
        Ov004_SetScreen(Ov004_CloseWarpStep2);
        break;
    case 4:
        gOv004_WarpStep2Result = 0;
        Ov004_StopSound();
        Ov004_PlaySound(UI_SOUND_REFUSED);
        Ov004_OpenSetupDialog(MSG_0D, 1, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleWarpStep2DialogAnswer);
        break;
    }
}
