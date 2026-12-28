#include "ov004_wifi.h"

/* Darkens the screen behind the window, then slides the window in. */
void Ov004_DimBehindSetupDialog(UiTask *task, void *arg) {
    gOv004_SetupDialog->brightness--;
    Blend_UpdateBrightness(&REG_BLDCNT, gOv004_SetupDialog->brightness);
    if (gOv004_SetupDialog->brightness <= DIALOG_DIMMED) {
        Ov004_SetTaskFunc(task, Ov004_SlideSetupDialogIn);
    }
}
