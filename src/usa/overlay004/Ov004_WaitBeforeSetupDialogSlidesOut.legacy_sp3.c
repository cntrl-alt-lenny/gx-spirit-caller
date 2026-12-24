#include "ov004_wifi.h"

void Ov004_WaitBeforeSetupDialogSlidesOut(UiTask *obj, void *arg) {
    gOv004_SetupDialog->step++;
    if (gOv004_SetupDialog->step < 8) {
        return;
    }
    Ov004_SetTaskFunc(obj, Ov004_SlideSetupDialogOut);
}
