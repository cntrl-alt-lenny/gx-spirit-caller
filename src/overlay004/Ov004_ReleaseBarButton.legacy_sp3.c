#include "ov004_wifi.h"

#define PRESSED_FRAMES 16

static inline void SetCell(UiSprite *sprite, int cell) {
    Ov004_CopyCell(UI_BOTTOM, cell, Ov004_GetSpriteEntry(sprite, 0));
}

/* Task: shows the button plain again some frames after it was pressed, and forgets the answer. */
void Ov004_ReleaseBarButton(UiTask *task, void *arg) {
    int count;
    int i;

    gOv004_ButtonBar->frames++;
    if (gOv004_ButtonBar->frames < PRESSED_FRAMES) {
        return;
    }
    count = gOv004_BarButtonCounts.values[gOv004_ButtonBar->layout];
    for (i = 0; i < count; i++) {
        SetCell(gOv004_ButtonBar->buttons[i], gOv004_BarButtonCells[gOv004_ButtonBar->layout][i]);
        Ov004_SetSpritePriority(gOv004_ButtonBar->buttons[i], UI_WHOLE_SPRITE, 1);
    }
    Ov004_PlaceButtonBar(gOv004_BarCorner.y);
    gOv004_ButtonBar->frames = 0;
    gOv004_ButtonBar->result = UI_BAR_NONE;
    if (gOv004_ButtonBar->task != 0) {
        gOv004_ButtonBar->task = 0;
        Ov004_RemoveTask(UI_TASKS_FRAME, task);
    }
}
