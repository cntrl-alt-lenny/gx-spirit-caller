#include "../game/ov011_core.h"

/* The same as Ov011_AddPersonSprites for the buildings of the area. */
void Ov011_AddPlaceSprites(int animation, int frame, int priority, int order, int *position,
        int mode, int affine, void *matrix) {
    CellAnimation *sprite = gOv011_Map.placeSprites[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame);
    }
    SpriteList_AddAnimation(ENGINE_MAIN, sprite, position, (u16)affine, 0, matrix, order, priority, 0x6800,
        0xe0, mode, 0);
    if (frame != FRAME_RUNNING) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
}
