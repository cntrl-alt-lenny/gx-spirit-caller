#include "ov004_wifi.h"

extern const u8 gOv004_ScrollThumbCells[];

void Ov004_CreateScrollBar(int size, int length, u16 x, u16 y, int position) {
    gOv004_ScrollBar = Ov004_AllocCleared(sizeof(ScrollBar), 4);
    gOv004_ScrollBar->size = size;
    gOv004_ScrollBar->length = length;
    gOv004_ScrollBar->position = position;
    Ov004_SetPoint(x, y, &gOv004_ScrollBar->corner);
    gOv004_ScrollBar->thumb = Ov004_CreateCellSprite(UI_BOTTOM, gOv004_ScrollThumbCells[size], 1);
    Ov004_SetSpritePosition(gOv004_ScrollBar->thumb, UI_WHOLE_SPRITE, x, y + position);
    Ov004_SetSpritePriority(gOv004_ScrollBar->thumb, UI_WHOLE_SPRITE, 1);
    gOv004_ScrollBar->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateScrollBar, 0, 128);
}
