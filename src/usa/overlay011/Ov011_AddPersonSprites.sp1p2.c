#include "../game/ov011_core.h"

/* mode, affine, matrix: as for SpriteList_AddAnimation. FRAME_RUNNING lets the animation run; those of the
 * duelists and of the shadow run for all of them at once, in Ov011_AnimatePeople. */
void Ov011_AddPersonSprites(int animation, int frame, int priority, int order, int *position,
        int mode, int affine, void *matrix) {
    CellAnimation *sprite = gOv011_Map.personSprites[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame);
    }
    SpriteList_AddAnimation(ENGINE_MAIN, sprite, position, (u16)affine, 0, matrix, order, priority, 0, 0,
        mode, 0);
    if (frame != FRAME_RUNNING) {
        return;
    }
    CellAnimation_SetActive(sprite, 1);
    switch (animation) {
    case FIGURE_DUELIST:
    case FIGURE_SHADOW:
        return;
    }
    NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
}
