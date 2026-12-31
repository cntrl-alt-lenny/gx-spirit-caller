#include "../game/ov011_core.h"

/* The same as Ov011_AddPersonSprites for the sign of an event. Ov011_AnimateEvents runs its only
 * animation. */
void Ov011_AddEventSprites(int animation, int frame, int priority, int order, int *position,
        int mode, int affine, void *matrix) {
    CellAnimation *sprite = gOv011_Map.eventSprites[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame);
    }
    SpriteList_AddAnimation(ENGINE_MAIN, sprite, position, (u16)affine, 0, matrix, order, priority, 0xdd80,
        0x160, mode, 0);
    if (frame != FRAME_RUNNING) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    if (animation != 0) {
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}
