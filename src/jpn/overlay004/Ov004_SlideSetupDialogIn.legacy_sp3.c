#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn gOv004_SetupDialogY[];

void Ov004_SlideSetupDialogIn(UiTask *task, void *arg) {
    int x, y;

    Ov004_GetSpritePosition(gOv004_SetupDialog->panel, 0, &x, &y);
    y -= 0xc;
    if (y > gOv004_SetupDialogY[gOv004_SetupDialog->layout][0]) {
        Ov004_PlaceSetupDialog(y);
        return;
    }
    Ov004_PlaceSetupDialog(gOv004_SetupDialogY[gOv004_SetupDialog->layout][0]);
    if (gOv004_SetupDialog->layout == 5) {
        gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateTimedSetupDialog, 0,
                                                 UI_TASK_PRIORITY);
    } else {
        gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateSetupDialog, 0,
                                                 UI_TASK_PRIORITY);
    }
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}
