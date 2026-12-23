#include "../game/ov019_core.h"

/* Adds a sprite of the lower screen: one frame of an animation, or the animation as it runs. */
void Ov019_AddSprite(DuelistList *list, int animation, int frame, Button *place) {
    CellAnimation *sprite;
    int position[2];

    if (list->sprites.files[0] == 0) {
        return;
    }
    sprite = list->sprites.sprites[animation];
    position[0] = FX(place->x);
    position[1] = FX(place->y);
    if (frame != -1) {
        func_0201e7ac(sprite, (u16)frame);
    }
    func_0201e910(ENGINE_SUB, sprite->cell, position, 0, 0, 0, place->order, place->priority, 0, 0,
        0, 0);
    if (frame != -1) {
        return;
    }
    func_0201e798(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, FX(1));
}
