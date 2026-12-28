/* The same as Ov000_AddCursorSprite for the buttons of the menu. */
#include <nnsys/g2d.h>

#include "../game/ov000_story.h"

void Ov000_AddButtonSprite(int button, int frame, int priority, int order, Point *position,
    int mode) {
    CellAnimation *sprite = gOv000_WindowButtons[button];

    if (frame != -1) {
        CellAnimation_SetFrame(sprite, (u16)frame);
    }
    SpriteList_AddCell(ENGINE_MAIN, sprite->cell, &position->x, 0, 0, 0, order, priority, 0x1dc00,
        0x1e0, mode, 0);
    if (frame == -1) {
        CellAnimation_SetActive(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, FX(1));
    }
}
