#include "ov004_wifi.h"

#define STEP_BAR_GONE 470       /* -42 in the 9 bits of the position */

/* The rest of the bar goes to the left and is gone. */
void Ov004_SlideStepsOut(UiTask *task, void *arg) {
    int x;
    int y;
    int i;
    int j;

    Ov004_GetSpritePosition(gOv004_StepBar->sprites[0], 0, &x, &y);
    x -= STEP_BAR_SPEED;
    for (i = 0; i < STEP_ENTRIES; i++) {
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, x,
                                gOv004_StepPositions[i].y);
    }
    if (x > STEP_BAR_GONE || x < UI_SCREEN_WIDTH) {
        return;
    }
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    for (j = 0; j < STEP_ENTRIES; j++) {
        Ov004_FreeSprite(gOv004_StepBar->sprites[j]);
    }
    Ov004_FreeAndClear(&gOv004_StepBar);
}
