#include "ov004_wifi.h"

void Ov004_UnfoldStepsTo2(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[2], 0, &x, &y);
    x += STEP_BAR_SPEED;
    if (x < gOv004_StepPositions[2].x || x > UI_SCREEN_WIDTH) {
        for (i = 2; i < STEP_ENTRIES; i++) {
            Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                    gOv004_StepPositions[i].y);
        }
        return;
    }
    x = gOv004_StepPositions[2].x;
    for (i = 2; i < STEP_ENTRIES; i++) {
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[i].y);
    }
    Ov004_SetTaskFunc(task, Ov004_UnfoldStepsTo3);
}
