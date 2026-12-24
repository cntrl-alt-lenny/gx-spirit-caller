#include "../game/ov004_core.h"

/* Draws one frame of the first animation. */
void Ov004_DrawSprite(SpriteSheet *sheet, int engine, int x, int y, int priority, int frame) {
    int position[2];

    position[0] = FX(x);
    position[1] = FX(y);
    CellAnimation_SetFrame(sheet->sprites[0], (u16)frame);
    SpriteList_AddCell(engine, sheet->sprites[0]->cell, position, 0, 0, 0, 0, priority,
                  sheet->pictureOffset, sheet->paletteSlot * EXTENDED_PALETTE_SIZE, 0, 0);
}
