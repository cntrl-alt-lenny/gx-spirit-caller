#include "../game/ov016_core.h"

/* Adds a sprite of the upper screen: one frame of an animation, or the animation as it runs. */
void Ov016_AddCodeSprite(CodeInput *input, int animation, int frame, Button *place) {
    int position[2];
    CellAnimation *sprite = input->sprites[animation];

    position[0] = FX(place->x);
    position[1] = FX(place->y);
    if (frame != -1) {
        CellAnimation_SetFrame(sprite, (u16)frame);
    }
    SpriteList_AddCell(ENGINE_MAIN, sprite->cell, position, 0, 0, 0, place->order, place->priority, 0,
        0, 0, 0);
    if (frame != -1) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, FX(1));
}
