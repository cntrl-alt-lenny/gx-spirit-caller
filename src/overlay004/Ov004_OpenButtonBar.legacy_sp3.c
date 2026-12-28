#include "ov004_wifi.h"

void Ov004_OpenButtonBar(int layout) {
    int count = gOv004_BarButtonCounts.values[layout];
    int i;

    gOv004_ButtonBar = Ov004_AllocCleared(sizeof(ButtonBar), 4);
    gOv004_ButtonBar->result = UI_BAR_SLIDING;
    gOv004_ButtonBar->layout = layout;
    for (i = 0; i < count; i++) {
        gOv004_ButtonBar->buttons[i] =
            Ov004_CreateCellSprite(UI_BOTTOM, gOv004_BarButtonCells[layout][i], 1);
        Ov004_SetSpritePriority(gOv004_ButtonBar->buttons[i], UI_WHOLE_SPRITE, 1);
    }
    gOv004_ButtonBar->frame = Ov004_CreateCellSprite(UI_BOTTOM, UI_CELL_BAR, 1);
    Ov004_SetSpritePriority(gOv004_ButtonBar->frame, UI_WHOLE_SPRITE, 1);
    Ov004_PlaceButtonBar(UI_SCREEN_HEIGHT);
    gOv004_ButtonBar->slideTask = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideBarIn, 0,
                                                UI_TASK_PRIORITY);
}
