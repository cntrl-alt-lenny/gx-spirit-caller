#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_HandleAccessPointsAnswer(void) {
    int index;

    if (gOv004_AccessPoints->scrollTask != 0) {
        return;
    }
    if (gOv004_AccessPoints->disabled != 0) {
        return;
    }
    switch (Ov004_GetBarResult()) {
    case UI_BAR_LEFT:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case UI_BAR_RIGHT:
        if (gOv004_AccessPointCursor == 4) {
            gOv004_AccessPoints->confirmed = 1;
            Ov004_PlaySound(UI_SOUND_DECIDE);
            Ov004_LightSearchAgainButton();
        } else {
            index = gOv004_AccessPointCursor +
                    FX_DivS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT);
            if (gOv004_AccessPoints->networks[index].security == 2) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                Ov004_LockScrollBar();
                Ov004_LockButtonBar();
                Ov004_OpenSetupDialog(MSG_SECURITY_NOT_SUPPORTED, 1, 1, -1, 0);
                Ov004_SetScreen(Ov004_HandleAccessPointDialogAnswer);
                return;
            }
            gOv004_AccessPoints->confirmed = 1;
            gOv004_AccessPoints->selected = index;
            Ov004_PlaySound(UI_SOUND_DECIDE);
        }
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseAccessPoints);
}
