#include "ov004_wifi.h"

/* Opening the bar: all entries come from the left, to the place of the first one. */
void Ov004_SlideStepsIn(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[0], 0, &x, &y);
    x += STEP_BAR_SPEED;
    if (x < gOv004_StepPositions[0].x || x > UI_SCREEN_WIDTH) {
        for (i = 0; i < STEP_ENTRIES; i++) {
            Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                    gOv004_StepPositions[i].y);
        }
        return;
    }
    x = gOv004_StepPositions[0].x;
    for (i = 0; i < STEP_ENTRIES; i++) {
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[i].y);
    }
    Ov004_SetTaskFunc(task, Ov004_UnfoldStepsTo1);
}
