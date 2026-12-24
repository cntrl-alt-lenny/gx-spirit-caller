#include "ov004_wifi.h"

void Ov004_UnfoldStepsTo4(UiTask *task, void *arg) {
    int x;
    int y;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[4], 0, &x, &y);
    x += STEP_BAR_SPEED;
    if (x < gOv004_StepPositions[4].x || x > UI_SCREEN_WIDTH) {
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[4], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[4].y);
    } else {
        x = gOv004_StepPositions[4].x;
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[4], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[4].y);
        Ov004_SetTaskFunc(task, Ov004_StopStepBar);
    }
}
