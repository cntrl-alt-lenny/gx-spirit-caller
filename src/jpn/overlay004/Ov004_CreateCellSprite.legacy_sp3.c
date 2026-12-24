#include "ov004_wifi.h"

/* Makes a sprite from a cell of the display's cell file. */
UiSprite *Ov004_CreateCellSprite(int display, int cell, int fromStart) {
    void *sprite = Ov004_AllocSprite(display, gOv004_Cells[display][cell].count, fromStart);
    Ov004_CopyCell(display, cell, Ov004_GetSpriteEntry(sprite, 0));
    return sprite;
}
