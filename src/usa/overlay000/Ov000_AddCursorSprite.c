/* Adds one of the cursors of the menu to the sprites. With frame -1 its animation runs. */
#include <nnsys/g2d.h>

#include "../game/ov000_story.h"

void Ov000_AddCursorSprite(int cursor, int frame, int priority, int order, Point *position,
    int mode) {
    CellAnimation *sprite = gOv000_Story_Cursors[cursor];

    if (frame != -1) {
        CellAnimation_SetFrame(sprite, (u16)frame);
    }
    SpriteList_AddCell(ENGINE_MAIN, sprite->cell, &position->x, 0, 0, 0, order, priority, 0x1c400,
        0x1a0, mode, 0);
    if (frame == -1) {
        CellAnimation_SetActive(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, FX(1));
    }
}
