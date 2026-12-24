#include "ov004_wifi.h"

/* Shows the cursor as four corners. */
void Ov004_ShowCursor(int left, int right, int top, int bottom) {
    int cell = UI_CELL_CURSOR_CORNERS;
    int i;

    Ov004_HideCursor();
    for (i = 0; i < CURSOR_PARTS; i++, cell++) {
        gOv004_Cursor[i] = Ov004_CreateCellSprite(UI_BOTTOM, cell, 1);
        Ov004_SetSpritePriority(gOv004_Cursor[i], UI_WHOLE_SPRITE, 1);
    }
    Ov004_SetSpritePosition(gOv004_Cursor[0], UI_WHOLE_SPRITE, left, top);
    Ov004_SetSpritePosition(gOv004_Cursor[1], UI_WHOLE_SPRITE, right, top);
    Ov004_SetSpritePosition(gOv004_Cursor[2], UI_WHOLE_SPRITE, left, bottom);
    Ov004_SetSpritePosition(gOv004_Cursor[3], UI_WHOLE_SPRITE, right, bottom);
}
