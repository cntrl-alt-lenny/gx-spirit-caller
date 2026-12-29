#include "../game/ov004_values.h"
#include "ov004_wifi.h"

/* Shows the cursor as two brackets, in one of four heights. */
void Ov004_ShowRowCursor(int height, int left, int right, int y) {
    int i;

    Ov004_HideCursor();
    for (i = 0; i < 2; i++) {
        gOv004_Cursor[i] = Ov004_CreateCellSprite(UI_BOTTOM, gOv004_RowCursorCells[height][i], 1);
        Ov004_SetSpritePriority(gOv004_Cursor[i], UI_WHOLE_SPRITE, 1);
    }
    Ov004_SetSpritePosition(gOv004_Cursor[0], UI_WHOLE_SPRITE, left, y);
    Ov004_SetSpritePosition(gOv004_Cursor[1], UI_WHOLE_SPRITE, right, y);
}
