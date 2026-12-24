#include "ov004_wifi.h"

/* Moves entries 2 to 4 behind entry 1. */
void Ov004_FoldStepsTo1(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[2], 0, &x, &y);
    x -= STEP_BAR_SPEED;
    if (x > gOv004_StepPositions[1].x) {
        for (i = 2; i < STEP_ENTRIES; i++) {
            Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                    gOv004_StepPositions[i].y);
        }
    } else {
        x = gOv004_StepPositions[1].x;
        for (i = 2; i < STEP_ENTRIES; i++) {
            Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                    gOv004_StepPositions[i].y);
        }
        Ov004_SetTaskFunc(task, Ov004_FoldStepsTo0);
    }
}
