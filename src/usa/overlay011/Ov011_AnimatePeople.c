#include "../game/ov011_core.h"

/* One frame of the animations that all duelists and shadows share. */
void Ov011_AnimatePeople(void) {
    NNS_G2dTickCellAnimation(gOv011_MapScene.work.personSprites[FIGURE_DUELIST], ONE_FRAME);
    NNS_G2dTickCellAnimation(gOv011_MapScene.work.personSprites[FIGURE_SHADOW], ONE_FRAME);
}
