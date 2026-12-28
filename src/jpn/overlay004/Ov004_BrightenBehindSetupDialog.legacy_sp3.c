#include "ov004_wifi.h"

/* Brightens the screen behind the window again, then removes the window. */
void Ov004_BrightenBehindSetupDialog(UiTask *task, void *arg) {
    gOv004_SetupDialog->brightness++;
    Blend_UpdateBrightness(&REG_BLDCNT, gOv004_SetupDialog->brightness);
    if (gOv004_SetupDialog->brightness >= 0) {
        Ov004_SetTaskFunc(task, Ov004_FreeSetupDialog);
    }
}
