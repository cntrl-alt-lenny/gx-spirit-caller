#include "ov004_wifi.h"

void Ov004_UnfoldStepsTo1(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[1], 0, &x, &y);
    x += STEP_BAR_SPEED;
    if (x < gOv004_StepPositions[1].x || x > UI_SCREEN_WIDTH) {
        for (i = 1; i < STEP_ENTRIES; i++) {
            Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                    gOv004_StepPositions[i].y);
        }
        return;
    }
    x = gOv004_StepPositions[1].x;
    for (i = 1; i < STEP_ENTRIES; i++) {
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[i].y);
    }
    Ov004_SetTaskFunc(task, Ov004_UnfoldStepsTo2);
}
