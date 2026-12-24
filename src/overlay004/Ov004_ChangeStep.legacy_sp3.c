#include "ov004_wifi.h"

/* Lights another of the three steps. */
void Ov004_ChangeStep(int step) {
    int i;

    for (i = 0; i < STEP_ENTRIES; i += 2) {
        Ov004_CopyCell(UI_TOP, gOv004_StepCells[step][i],
                       Ov004_GetSpriteEntry(gOv004_StepBar->sprites[i], 0));
        Ov004_SetSpritePriority(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, 0);
        Ov004_SetSpritePosition(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE,
                                gOv004_StepPositions[i].x, gOv004_StepPositions[i].y);
        Ov004_SetSpritePalette(gOv004_StepBar->sprites[i], UI_WHOLE_SPRITE, 0,
                               gOv004_StepPalettes[step][i]);
    }
    Ov004_ShowTopPicture(step);
}
