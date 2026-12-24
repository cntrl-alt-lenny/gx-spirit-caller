#include "ov004_wifi.h"

/* Entries 3 and 4 go on to the place of entry 3. */
void Ov004_UnfoldStepsTo3(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[3], 0, &x, &y);
    x += STEP_BAR_SPEED;
    if (x < gOv004_StepPositions[3].x || x > UI_SCREEN_WIDTH) {
        for (i = 3; i < STEP_ENTRIES; i++) {
            Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                    gOv004_StepPositions[i].y);
        }
        return;
    }
    x = gOv004_StepPositions[3].x;
    for (i = 3; i < STEP_ENTRIES; i++) {
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[i].y);
    }
    Ov004_SetTaskFunc(task, Ov004_UnfoldStepsTo4);
}
