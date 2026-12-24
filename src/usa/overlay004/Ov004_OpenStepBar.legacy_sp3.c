#include "ov004_wifi.h"

void Ov004_OpenStepBar(int step) {
    int i;

    gOv004_StepBar = Ov004_AllocCleared(sizeof(StepBar), 4);
    for (i = 0; i < STEP_ENTRIES; i++) {
        gOv004_StepBar->sprites[i] = Ov004_CreateCellSprite(UI_TOP, gOv004_StepCells[step][i], 1);
        Ov004_SetSpritePriority(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, 0);
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, -42,
                                gOv004_StepPositions[i].y);
        Ov004_SetSpritePalette(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, 0,
                               gOv004_StepPalettes[step][i]);
    }
    gOv004_StepBar->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideStepsIn, 0, UI_TASK_PRIORITY);
    Ov004_ShowTopPicture(step);
    Ov004_PlaySound(UI_SOUND_STEPS);
}
