#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveWarpStep3(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (gOv004_WarpStep3Result == 0) {
        if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
            return;
        }
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    if (gOv004_WarpStep3Result == 0) {
        Ov004_CloseTopMessage();
        Ov004_HideLayers(UI_TOP, UI_BG0);
    }
    Ov004_EndWarp();
    if (gOv004_WarpStep3Result == 0) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenSlotMenu);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenWarpDone);
    }
}
